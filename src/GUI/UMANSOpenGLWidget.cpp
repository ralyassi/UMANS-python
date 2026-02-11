/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettr�
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#include "UMANSOpenGLWidget.h"
#include "UMANSQtGuiApplication.h"
#include "ConfigurationDialog.h"
#include "VisualizationData.h"

#include <QMouseEvent>
#include <QTimer>
#include <QOpenGLShaderProgram>
#include <QGuiApplication>
#include <QCoreApplication>
#include <QFileDialog>
#include <QMessageBox>
#include <QMenu>
#include <QAction>
#include <QDir>
#include <QFileInfo>
#include <QSettings>
#include <QPushButton>
#include <QStandardPaths>
#include <filesystem>

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <iostream>

#include <tools/Color.h>
#include <tools/HelperFunctions.h>

#include <Engine/core/worldToric.h>
#include <Engine/core/policy.h>
#include <core/costFunctionFactory.h>

// Vertex shader: calculates the position of a vertex in the OpenGL view, and passes a color onto the fragment shader.

// Forward declaration (defined further below)
std::string getScenarioNameFromFullPath(const std::string& scenarioPath);
static const char *vertexShaderSource =
"attribute vec3 vertex;\n"
"attribute vec3 color;\n"
"varying vec3 f_color;\n"
"uniform mat4 projectionMatrix;\n"
"void main() {\n"
"   f_color = color;\n"
"   gl_Position = projectionMatrix * vec4(vertex.x, vertex.y, vertex.z, 1.0);\n"
"}\n";

// Fragment shader: sets the color.
static const char *fragmentShaderSource =
"varying vec3 f_color;\n"
"void main(void) {\n"
"	gl_FragColor = vec4(f_color.r, f_color.g, f_color.b, 1.0);\n"
"}\n";

static const std::string Target_Grid = "grid";
static const std::string Target_Environment_Solid = "env1";
static const std::string Target_Environment_Contours = "env2";
static const std::string Target_Agents_Solid = "ag1";
static const std::string Target_Agents_Contours = "ag2";

static const Qt::Key Key_SelectAgent = Qt::Key::Key_Shift;
static const Qt::Key Key_PauseResume = Qt::Key::Key_Space;
static const Qt::Key Key_DeleteAgent = Qt::Key::Key_Delete;
static const Qt::Key Key_DeleteAgent_Alt = Qt::Key::Key_Backspace; // Alternative for macOS
static const Qt::Key Key_DeleteRoute = Qt::Key::Key_R;

static const int nrThreadsForSimulation = 4;

static const std::string DefaultScenarioFile = "examples/Circle15-RVO.xml";

const double Depth_Grid = 0.1;
const double Depth_GridBoundary = 0.15;
const double Depth_Obstacles = 0.2;
const double Depth_TargetAreas = 0.25;
const double Depth_Agents = 0.5;

UMANSOpenGLWidget::UMANSOpenGLWidget(QWidget *parent) : QOpenGLWidget(parent), simulationTimer(nullptr), simulator(nullptr), activeAgent(nullptr)
{
	// Ensure all cost functions are registered early, before any simulation is created
	// This is necessary in case the default scenario file doesn't exist at startup
	CostFunctionFactory::RegisterAllCostFunctions();

	panning = false;
	simulationRunning = false;
	inAgentSelectMode = false;

	writeCSVOutput = false;
	makeScreenshotsPerFrame = false;

	showCostFunction = false;

	setFocusPolicy(Qt::FocusPolicy::StrongFocus);

	mainApplication = qobject_cast<UMANSQtGuiApplication*>(parent);
	
	// Force focus to this widget so it can receive keyboard events
	QTimer::singleShot(100, this, [this]() { 
		setFocus(Qt::OtherFocusReason);
		raise();
		activateWindow();
	});
}

void UMANSOpenGLWidget::SetMainApplication(UMANSQtGuiApplication* application)
{
	mainApplication = application;
}

void UMANSOpenGLWidget::resetVisualization(bool deleteCurrentVisualization)
{
	if (deleteCurrentVisualization)
	{
		// delete all visualization
		for (auto& vis : visualizationData)
			vis.second->ClearData();
	}

	// Always zoom to fit when resetting visualization
	ZoomToFit();

	// Only redraw if simulator is available
	if (simulator != nullptr && simulator->GetWorld() != nullptr)
	{
		drawEnvironment();
		drawSimulation();
	}

	// visualize the new simulation time
	updateSimulationTimerText();

	update();
}

void UMANSOpenGLWidget::showErrorMessage(const std::string& title, const std::string& details) const
{
	QMessageBox messageBox(mainApplication);
	messageBox.critical(0, QString::fromStdString(title), QString::fromStdString(details));
}

void UMANSOpenGLWidget::startNewSimulation(const std::string& scenarioFilename)
{
	bool firstTime = simulator == nullptr;

	// try to load a new simulation
	CrowdSimulator* newSimulator = CrowdSimulator::FromConfigFile(scenarioFilename);
	if (newSimulator != nullptr)
	{
		// delete the current simulation, if applicable
		if (simulator != nullptr)
		{
			// Ensure any pending CSV data is flushed before switching scenarios.
			if (writeCSVOutput)
				simulator->StopCSVOutput();
			delete simulator;
		}

		setActiveAgent(nullptr);

		simulator = newSimulator;
		policyCache_.clear();
		moveAgentMode = false;
		moveAgentID = std::numeric_limits<size_t>::max();
		
		// Initialize spatial structures by running one step (with 0 iterations if possible)
		// This ensures ComputeNeighbors works before the user presses Play
		if (simulator != nullptr)
		{
			simulator->GetWorld()->DoStep();
		}

		// Prepare a timer for update events, using the current value of playbackMultiplier.
		// This works for the very first simulation, because playbackMultiplier=1 by default.
		// In other cases, the new simulation may use a different framerate than the previous one, so we need to re-initialize the timer.
		SetPlaybackMultiplier(playbackMultiplier);

		if (mainApplication != nullptr)
		{
			mainApplication->GetUI().Button_Play->setEnabled(true);
			mainApplication->GetUI().Button_Pause->setEnabled(false);
		}
		
		// Apply the default policy from configuration to all agents
		applyDefaultPolicy();

		// If CSV output was enabled, restart it for the newly loaded scenario (path depends on scenario name).
		if (writeCSVOutput)
		{
			if (!startCSVOutputForCurrentScenario(true))
				writeCSVOutput = false;
		}
	}
	else
	{
		if (mainApplication != nullptr)
		{
			mainApplication->GetUI().Button_Play->setEnabled(false);
			mainApplication->GetUI().Button_Pause->setEnabled(false);
		}

		showErrorMessage("Error",
			"Failed to start a new simulation based on the file \"" + scenarioFilename + "\". Please see the console for more information.");
		
		// Propose to the user to open a scenario file
		QMessageBox::StandardButton reply = QMessageBox::question(this,
			"Open Scenario",
			"Would you like to open a scenario file?",
			QMessageBox::Yes | QMessageBox::No);
		
		if (reply == QMessageBox::Yes)
		{
			OpenScenarioFileDialog();
		}
	}

	// reset the UI
	resetVisualization(!firstTime);
	
	// Ensure the widget has focus to capture keyboard/mouse events
	setFocus(Qt::OtherFocusReason);
}

bool UMANSOpenGLWidget::startCSVOutputForCurrentScenario(bool promptOnExistingFiles)
{
	if (simulator == nullptr)
		return false;

	const auto& scenarioName = getScenarioNameFromFullPath(simulator->GetScenarioFilename());

	QSettings settings("UMANS", "GUI");
	QString configuredOutputRoot = settings.value("outputFolder", "").toString().trimmed();
	const bool hasConfiguredOutputRoot = !configuredOutputRoot.isEmpty();
	const bool createScenarioSubfolder = settings.value("outputSubfolderPerScenario", true).toBool();

	QString baseOutputRootQt;
	if (hasConfiguredOutputRoot)
	{
		if (QDir::isRelativePath(configuredOutputRoot))
			baseOutputRootQt = QDir(QCoreApplication::applicationDirPath()).absoluteFilePath(configuredOutputRoot);
		else
			baseOutputRootQt = QDir(configuredOutputRoot).absolutePath();
		baseOutputRootQt = QDir::cleanPath(baseOutputRootQt);
	}
	else
	{
		QString appDataDir = QStandardPaths::writableLocation(QStandardPaths::AppLocalDataLocation);
		if (appDataDir.isEmpty())
			appDataDir = QStandardPaths::writableLocation(QStandardPaths::DocumentsLocation);
		baseOutputRootQt = QDir(appDataDir).filePath("output");
	}

	std::filesystem::path outputDir;
	if (hasConfiguredOutputRoot)
	{
		if (createScenarioSubfolder)
			outputDir = std::filesystem::path(baseOutputRootQt.toStdString()) / scenarioName;
		else
			outputDir = std::filesystem::path(baseOutputRootQt.toStdString());
	}
	else
	{
		outputDir = std::filesystem::path(baseOutputRootQt.toStdString()) / scenarioName;
	}

	const QString outputDirQt = QString::fromStdString(outputDir.string());
	QDir outDir(outputDirQt);

	if (promptOnExistingFiles && outDir.exists())
	{
		const QStringList existingCsv = outDir.entryList(QStringList() << "output_*.csv", QDir::Files);
		if (!existingCsv.isEmpty())
		{
			QMessageBox msgBox(this);
			msgBox.setIcon(QMessageBox::Warning);
			msgBox.setWindowTitle("CSV déjà existants");
			msgBox.setText(QString("Le dossier de sortie contient déjà %1 fichier(s) CSV.").arg(existingCsv.size()));
			msgBox.setInformativeText(QString("Dossier : %1\n\nVoulez-vous ajouter à la suite (risque de mélanger des runs), écraser (supprimer les CSV existants), ou annuler ?")
				.arg(outputDirQt));
			QPushButton* appendBtn = msgBox.addButton("Ajouter", QMessageBox::AcceptRole);
			QPushButton* overwriteBtn = msgBox.addButton("Écraser", QMessageBox::DestructiveRole);
			QPushButton* cancelBtn = msgBox.addButton("Annuler", QMessageBox::RejectRole);
			msgBox.setDefaultButton(cancelBtn);
			msgBox.exec();

			if (msgBox.clickedButton() == cancelBtn)
				return false;
			if (msgBox.clickedButton() == overwriteBtn)
			{
				bool ok = true;
				for (const QString& f : existingCsv)
					ok = ok && outDir.remove(f);
				if (!ok)
				{
					QMessageBox::critical(this, "Erreur", "Impossible de supprimer tous les CSV existants dans le dossier de sortie.");
					return false;
				}
			}
			(void)appendBtn;
		}
	}

	std::error_code ec;
	std::filesystem::create_directories(outputDir, ec);
	if (ec)
	{
		QMessageBox::critical(this, "Erreur",
			QString("Impossible de créer le dossier de sortie CSV : %1\n%2")
				.arg(outputDirQt)
				.arg(QString::fromStdString(ec.message())));
		return false;
	}

	fprintf(stderr, "CSV Output enabled. Path: %s\n", outputDir.string().c_str());
	fflush(stderr);

	simulator->StartCSVOutput(outputDir.string(), true);
	simulator->WriteCurrentStateToCSV();
	return true;
}

void UMANSOpenGLWidget::applyDefaultPolicy()
{
	// Get the default policy from configuration settings
	QSettings settings("UMANS", "GUI");
	QString defaultPolicyName = settings.value("defaultPolicy", "").toString();
	
	// If no default policy is set, don't do anything
	if (defaultPolicyName.isEmpty() || simulator == nullptr)
		return;
	
	// Construct the path to the policy file
	std::string policyFilename = defaultPolicyName.toStdString() + ".xml";
	
	// Search in common policy directories
	QStringList searchPaths = {
		"./policies",
		"examples/policies",
		"../examples/policies",
		"../../examples/policies"
	};
	
	std::string fullPath;
	for (const QString& searchPath : searchPaths)
	{
		QString candidate = searchPath + "/" + defaultPolicyName + ".xml";
		if (QFileInfo::exists(candidate))
		{
			fullPath = candidate.toStdString();
			break;
		}
	}
	
	// If policy file not found, return silently
	if (fullPath.empty())
		return;
	
	// Load the policy from file
	Policy* defaultPolicy = simulator->LoadPolicyFromFile(fullPath);
	if (defaultPolicy == nullptr)
		return;
	
	// Apply the policy to all agents
	const std::vector<Agent*>& agents = simulator->GetWorld()->GetAgents();
	for (Agent* agent : agents)
	{
		if (agent != nullptr)
		{
			agent->setPolicy(defaultPolicy);
		}
	}
}

void UMANSOpenGLWidget::ApplyPolicyToAgents()
{
	// Get the current default policy from configuration settings
	QSettings settings("UMANS", "GUI");
	QString policyName = settings.value("defaultPolicy", "").toString();
	
	// If no policy is set or no agents are loaded, don't do anything
	if (policyName.isEmpty() || simulator == nullptr || simulator->GetWorld() == nullptr)
		return;
	
	// Search for the policy file in common directories
	QStringList searchPaths = {
		"./policies",
		"examples/policies",
		"../examples/policies",
		"../../examples/policies"
	};
	
	std::string fullPath;
	for (const QString& searchPath : searchPaths)
	{
		QString candidate = searchPath + "/" + policyName + ".xml";
		if (QFileInfo::exists(candidate))
		{
			fullPath = candidate.toStdString();
			break;
		}
	}
	
	// If policy file not found, return silently
	if (fullPath.empty())
		return;
	
	// Load the policy from file
	Policy* policy = simulator->LoadPolicyFromFile(fullPath);
	if (policy == nullptr)
		return;
	
	// Apply the policy to all agents
	const std::vector<Agent*>& agents = simulator->GetWorld()->GetAgents();
	for (Agent* agent : agents)
	{
		if (agent != nullptr)
		{
			agent->setPolicy(policy);
		}
	}
}

UMANSOpenGLWidget::~UMANSOpenGLWidget()
{
	for (auto vis : visualizationData)
		delete vis.second;
	visualizationData.clear();
	delete simulationTimer;

	delete simulator;
}

#pragma region [Slots]

void UMANSOpenGLWidget::PlaySimulation()
{
	simulationRunning = true;
	simulationTimer->start();

	mainApplication->GetUI().Button_Play->setEnabled(false);
	mainApplication->GetUI().Button_Pause->setEnabled(true);
}

void UMANSOpenGLWidget::PauseSimulation()
{
	simulationRunning = false;
	if (simulationTimer != nullptr)
		simulationTimer->stop();

	mainApplication->GetUI().Button_Play->setEnabled(true);
	mainApplication->GetUI().Button_Pause->setEnabled(false);
}

void UMANSOpenGLWidget::ResetSimulation()
{
	startNewSimulation(simulator->GetScenarioFilename());
	PauseSimulation();
}

void UMANSOpenGLWidget::LoadScenario(const QString& scenarioFilename)
{
	if (scenarioFilename.isEmpty())
		return;
	if (!glInitialized)
	{
		pendingScenario = scenarioFilename;
		return;
	}

	startNewSimulation(scenarioFilename.toStdString());
}

void UMANSOpenGLWidget::ToggleScreenshots()
{
	makeScreenshotsPerFrame = !makeScreenshotsPerFrame;
}

void UMANSOpenGLWidget::ToggleGrid()
{
	// show or hide the grid
	visualizationData[Target_Grid]->ToggleEnabled();
	update();
}

void UMANSOpenGLWidget::ToggleShowCostFunction()
{
	// show or hide the cost function of the selected agent
	showCostFunction = !showCostFunction;
	update();
}

void UMANSOpenGLWidget::RefreshVisualization()
{
	// refresh the OpenGL widget to update the visualization with current settings
	// this is useful when configuration changes (e.g., policy change) need to be reflected
	// only refresh if the simulator and world are valid
	if (simulator != nullptr && simulator->GetWorld() != nullptr && showCostFunction)
	{
		update();
	}
}

void UMANSOpenGLWidget::SetPlaybackMultiplier(int value)
{
	playbackMultiplier = value;

	// prepare a timer for automatically running the simulation
	if (simulationTimer == nullptr)
		simulationTimer = new QTimer(this);
	else
	{
		disconnect(simulationTimer, SIGNAL(timeout()), this, SLOT(updateSimulation()));
		if (simulationTimer->isActive())
			simulationTimer->stop();
	}

	// determine how many milliseconds should be between two simulation updates
	int desiredRefreshTime = (int)(1000 * simulator->GetWorld()->GetDeltaTime() / playbackMultiplier);

	// schedule a Qt timer for periodically updating the simulation
	simulationTimer->setInterval(desiredRefreshTime);
	connect(simulationTimer, SIGNAL(timeout()), this, SLOT(updateSimulation()));

	// if the simulation was running before we changed this multiplier, make sure it continues running
	if (simulationRunning)
		simulationTimer->start();
}

void UMANSOpenGLWidget::OpenScenarioFileDialog()
{
	PauseSimulation();
	
	// determine the starting folder for the dialog
	std::string currentEnvFolder = "./";
	
	// if a simulator is loaded, use its folder
	if (simulator != nullptr)
	{
		const std::string& currentEnvFilename = simulator->GetScenarioFilename();
		const size_t lastSlash = currentEnvFilename.find_last_of('/');
		if (lastSlash != std::string::npos)
		{
			currentEnvFolder = currentEnvFilename.substr(0, lastSlash);
		}
	}

	// open a dialog that starts at that folder
	const QString& fileName = QFileDialog::getOpenFileName(this,
		tr("Open Scenario File..."), QString::fromStdString(currentEnvFolder),
		tr("Scenarios (*.xml);;All Files (*)"));

	if (fileName.isEmpty())
		return;

	// reset the simulation
	startNewSimulation(fileName.toStdString());
}

void UMANSOpenGLWidget::ZoomToFit()
{
	// Safety check: return if simulator is not available
	if (simulator == nullptr || simulator->GetWorld() == nullptr)
		return;
	
	// Safety check: if window size is not valid yet, use the widget's actual size
	double width_window = windowSize.width();
	double height_window = windowSize.height();
	
	if (width_window <= 0 || height_window <= 0)
	{
		width_window = width();
		height_window = height();
	}
	if (width_window <= 0 || height_window <= 0)
		return;
	
	// find the bbox and aspect ratio of the environment
	std::pair<Vector2D, Vector2D> bbox;
	if (simulator->GetWorld()->GetType() == WorldBase::Type::TORIC_WORLD)
		bbox = dynamic_cast<const WorldToric*>(simulator->GetWorld())->GetBoundingBox();
	else
	{
		// For WorldInfinite, calculate bbox from all elements (agents, areas, obstacles)
		bbox = { {1e6, 1e6}, {-1e6, -1e6} };
		bool hasElements = false;
		
		// Include agents
		const auto& agents = simulator->GetWorld()->GetAgents();
		for (const auto& agent : agents)
		{
			const auto& pos = agent->getPosition();
			float radius = agent->getRadius();
			bbox.first.x = std::min(bbox.first.x, pos.x - radius);
			bbox.first.y = std::min(bbox.first.y, pos.y - radius);
			bbox.second.x = std::max(bbox.second.x, pos.x + radius);
			bbox.second.y = std::max(bbox.second.y, pos.y + radius);
			hasElements = true;
		}
		
		// Include areas (target areas)
		const auto& areas = simulator->GetWorld()->GetAreas();
		for (const auto& area : areas)
		{
			// Get bounds of each vertex in the polygon
			for (const auto& vertex : area.GetVertices())
			{
				float vx = static_cast<float>(vertex.x);
				float vy = static_cast<float>(vertex.y);
				bbox.first.x = std::min(bbox.first.x, vx);
				bbox.first.y = std::min(bbox.first.y, vy);
				bbox.second.x = std::max(bbox.second.x, vx);
				bbox.second.y = std::max(bbox.second.y, vy);
				hasElements = true;
			}
		}
		
		// Include obstacles
		const auto& obstacles = simulator->GetWorld()->GetObstacles();
		for (const auto& obstacle : obstacles)
		{
			// Get bounds of each vertex in the polygon
			for (const auto& vertex : obstacle.GetVertices())
			{
				float vx = static_cast<float>(vertex.x);
				float vy = static_cast<float>(vertex.y);
				bbox.first.x = std::min(bbox.first.x, vx);
				bbox.first.y = std::min(bbox.first.y, vy);
				bbox.second.x = std::max(bbox.second.x, vx);
				bbox.second.y = std::max(bbox.second.y, vy);
				hasElements = true;
			}
		}
		
		if (!hasElements)
		{
			// No elements found, use default bbox
			bbox = { {-10, -10}, {10, 10} };
		}
		else
		{
			// Add some padding
			float padding = 2.0f;
			bbox.first.x -= padding;
			bbox.first.y -= padding;
			bbox.second.x += padding;
			bbox.second.y += padding;
		}
	}

	double width_environment = bbox.second.x - bbox.first.x;
	double height_environment = bbox.second.y - bbox.first.y;
	double aspect_environment = width_environment / height_environment;

	// compare it with the aspect ratio of the window
	double aspect_window = width_window / height_window;

	double xmin = bbox.first.x, ymin = bbox.first.y, xmax = bbox.second.x, ymax = bbox.second.y;

	// if the environment is relatively wide, show extra world space vertically
	if (aspect_environment > aspect_window)
	{
		double viewportHeight = width_environment / aspect_window;
		double extraY = (viewportHeight - height_environment) / 2.0;
		ymin -= extraY;
		ymax += extraY;
	}

	// if the environment is relatively high, show extra world space horizontally
	else
	{
		double viewportWidth = height_environment * aspect_window;
		double extraX = (viewportWidth - width_environment) / 2.0;
		xmin -= extraX;
		xmax += extraX;
	}

	// store the new view bounds, and refresh the screen
	viewBounds = QRectF(QPointF(xmin, ymax), QPointF(xmax, ymin));
	update();
}

std::string getScenarioNameFromFullPath(const std::string& scenarioPath)
{
	// remove the path path
	auto lastSlash = scenarioPath.find_last_of("/");
	std::string scenarioName = (lastSlash == std::string::npos ? scenarioPath : scenarioPath.substr(lastSlash + 1));

	// remove the file extension
	auto lastPoint = scenarioName.find_last_of(".");
	scenarioName = (lastPoint == std::string::npos ? scenarioName : scenarioName.substr(0, lastPoint));

	return scenarioName;
}

void UMANSOpenGLWidget::ToggleCSVOutput()
{
	writeCSVOutput = !writeCSVOutput;
	if (writeCSVOutput)
	{
		if (!startCSVOutputForCurrentScenario(true))
			writeCSVOutput = false;
	}
	else
	{
		fprintf(stderr, "CSV Output disabled.\n");
		fflush(stderr);
		simulator->StopCSVOutput();
	}
}

void UMANSOpenGLWidget::MakeScreenshot()
{
	const QRect rect(0, 0, width(), height());
	QPixmap pixmap = grab(rect);

	const std::string& scenarioName = getScenarioNameFromFullPath(simulator->GetScenarioFilename());
	const std::string& dirName = "../screenshots/" + scenarioName + "/";
	bool dirExists = HelperFunctions::CreateDirectoryIfNonExistent(dirName);

	if (dirExists)
	{
		std::string filename = dirName + HelperFunctions::ToStringWithLeadingZeros((int)(simulator->GetWorld()->GetCurrentTime() * 10), 4) + ".png";
		pixmap.save(filename.c_str());
	}
}

#pragma endregion

#pragma region [Visualization helpers]

QVector3D pointToQVector3D(const Vector2D& pt, const double depth)
{
	return QVector3D(pt.x, pt.y, depth);
}

QSizeF UMANSOpenGLWidget::getScreenToWorldScale() const
{
	return QSizeF(
		viewBounds.size().width() / windowSize.width(),
		viewBounds.size().height() / windowSize.height()
	);
}

Vector2D UMANSOpenGLWidget::screenToWorld(const QPoint& screenPoint) const
{
	float xx = (float)screenPoint.x() / (float)windowSize.width() * viewBounds.size().width() + viewBounds.left();
	float yy = (float)screenPoint.y() / (float)windowSize.height()* viewBounds.size().height() + viewBounds.top();

	return Vector2D(xx, yy);
}

void UMANSOpenGLWidget::addSegmentsToBuffer(const std::vector<LineSegment2D>& segments, const QColor& color, const std::string& target, const double depth)
{
	auto vis = visualizationData[target];

	for (const auto& segment : segments)
	{
		vis->AddData(pointToQVector3D(segment.first, depth), color);
		vis->AddData(pointToQVector3D(segment.second, depth), color);
	}
}

void UMANSOpenGLWidget::addContourToBuffer(const std::vector<Vector2D>& points, const QColor& color, const std::string& target, const double depth)
{
	auto vis = visualizationData[target];

	for (size_t i = 0; i < points.size(); ++i)
	{
		vis->AddData(pointToQVector3D(points[i], depth), color);
		vis->AddData(pointToQVector3D(points[(i + 1) % points.size()], depth), color);
	}
}

void UMANSOpenGLWidget::addPointsToBuffer(const std::vector<Vector2D>& points, const QColor& color, const std::string& target, const double depth)
{
	auto vis = visualizationData[target];

	for (const auto& pt : points)
		vis->AddData(pointToQVector3D(pt, depth), color);
}

#pragma endregion

#pragma region [Drawing the simulation components]

void UMANSOpenGLWidget::drawSimulation()
{
	// Safety check: return if simulator is not available
	if (simulator == nullptr || simulator->GetWorld() == nullptr)
		return;
	
	visualizationData[Target_Agents_Solid]->ClearData();
	visualizationData[Target_Agents_Contours]->ClearData();

	for (const auto& agent : simulator->GetWorld()->GetAgents())
		drawAgent(*agent);
}

void UMANSOpenGLWidget::drawAgent(Agent& agent)
{
	const bool isActiveAgent = activeAgent != nullptr && agent.getID() == activeAgent->getID();

	// draw an arrow on top of the disk
	const float radius = agent.getRadius();
	const auto& dir = agent.getViewingDirection() * (0.65*radius);
	const auto& trans = Vector2D(-dir.y, dir.x);

	const auto& triangleBase = agent.getPosition();

	addPointsToBuffer({
		triangleBase - trans,
		triangleBase + trans,
		triangleBase + dir
		},
		QColor(0, 0, 0),
		Target_Agents_Solid,
		Depth_Agents);

	// draw the disk
	const Color& agentColor = agent.getColor();
	QColor agentQColor(agentColor.r, agentColor.g, agentColor.b);
	addPointsToBuffer(approximateDisk_Triangles(agent.getPosition(), radius), agentQColor, Target_Agents_Solid, Depth_Agents);

	if (isActiveAgent)
	{
		// highlight the agent
		addPointsToBuffer(approximateDisk_Triangles(agent.getPosition(), radius*1.25), QColor(0, 0, 0), Target_Agents_Solid, Depth_Agents);

		// draw the goal
		addPointsToBuffer(approximateDisk_Triangles(agent.getGoal(), radius, 8), QColor(0, 255, 128), Target_Agents_Solid, Depth_Agents);

		// draw the values of the agent's cost function
		if (showCostFunction)
			drawAgentCostCircle(agent);
	}

	/*// draw the trajectory that the agent has traversed so far
	QColor agentQColorLight(255 - (255 - agentColor.r) / 3, 255 - (255 - agentColor.g) / 3, 255 - (255 - agentColor.b) / 3);

	for (const auto& pt : agent.GetTrajectory())
		addPointsToBuffer(approximateDisk_Triangles(pt, radius / 3.0), agentQColorLight, Target_DynamicData_Solid, Depth_Obstacles);*/
}

QColor colorFromCost(float cost, float minCost, float maxCost)
{
	// convert the cost to a fraction in [0,1] between min and max
	const float minCost2 = std::max(minCost, -100.f); //0
	const float maxCost2 = std::min(maxCost, 100.f); //50
	const float cost2 = std::min(std::max(cost, minCost2), maxCost2);
	float frac = (cost2 - minCost2) / (maxCost2 - minCost2);
	frac = HelperFunctions::Clamp(frac, 0.f, 1.f);
	if (isnan(cost) || minCost2 >= maxCost2)
		frac = 1;

	// convert this to a HSV representation: from blue to purple
	const int minH = 360 + 250; const int maxH = 300;
	int H = (int)(minH + frac * (maxH - minH)) % 360;

	return QColor::fromHsv(H, 255, 255);
}

void UMANSOpenGLWidget::drawAgentCostCircle_AddPoint(const Vector2D& basePos, const std::pair<Vector2D, float>& data, const float minCost, const float maxCost)
{
	Vector2D v(basePos + data.first);
	QVector3D vec3D(v.x, v.y, (float)(Depth_Agents - 0.01));
	visualizationData[Target_Agents_Solid]->AddData(vec3D, colorFromCost(data.second, minCost, maxCost));
}

void UMANSOpenGLWidget::drawAgentCostCircle(Agent& agent)
{
	// - collect cost values for a set of sample velocities

	WorldBase* world = simulator->GetWorld();
	const float maxSpeed = agent.getMaximumSpeed();
	const float ds = 0.025f;
	const int dA = 1;
	std::vector<std::vector<std::pair<Vector2D, float>>> costs;

	Vector2D zeroVector(0, 0);
	const float zeroVectorCost = agent.getPolicy()->ComputeCostForVelocity(zeroVector, &agent, world);
	float minCost = zeroVectorCost;
	Vector2D minCostVelocity(0, 0);
	float maxCost = zeroVectorCost;
	costs.push_back({ {zeroVector, zeroVectorCost } });

	for (float s = ds; s < maxSpeed; s += ds)
	{
		Vector2D base(s, 0);
		std::vector<std::pair<Vector2D, float>> costsForSpeed;
		for (int A = 0; A < 360; A += dA)
		{
			float angleRadians = (float)(A / 180.0 * PI);
			const Vector2D& v = rotateCounterClockwise(base, angleRadians);
			float cost = agent.getPolicy()->ComputeCostForVelocity(v, &agent, world);
			minCost = std::min(cost, minCost);
			if (cost == minCost)
				minCostVelocity = v;
			maxCost = std::max(cost, maxCost);
			costsForSpeed.push_back({ v, cost });
		}
		costs.push_back(costsForSpeed);
	}

	// If the agent uses ORCA, then the code above has caused its internal ORCA data to be overwritten. 
	// To prevent changes in behavior, we now "invalidate" this internal data, so that it will be recomputed in the next frame as usual.
	agent.GetOrcaSolution().currentSimulationTime = -1;

	// - draw these values in a circle

	const Vector2D& agentPos = agent.getPosition();

	for (size_t i = 1; i < costs.size(); ++i)
	{
		const auto& currentList = costs[i];
		const auto& prevList = costs[i - 1];

		for (size_t j = 0; j < currentList.size(); ++j)
		{
			const auto& data1 = currentList[j];
			const auto& data2 = currentList[(j + 1) % currentList.size()];

			if (i == 1)
			{
				// 1 triangle
				const auto& data3 = prevList[0];

				drawAgentCostCircle_AddPoint(agentPos, data1, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data2, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data3, minCost, maxCost);
			}
			else
			{
				// 2 triangles
				const auto& data3 = prevList[(j + 1) % prevList.size()];
				const auto& data4 = prevList[j];

				drawAgentCostCircle_AddPoint(agentPos, data1, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data2, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data3, minCost, maxCost);

				drawAgentCostCircle_AddPoint(agentPos, data1, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data3, minCost, maxCost);
				drawAgentCostCircle_AddPoint(agentPos, data4, minCost, maxCost);
			}

		}
	}

	// - highlight certain velocities

	addContourToBuffer(
		approximateDisk_Outline(agentPos + agent.getPreferredVelocity(), 0.1f),
		QColor(128, 128, 128), Target_Agents_Contours, Depth_Agents + 0.2);

	addContourToBuffer(
		approximateDisk_Outline(agentPos + minCostVelocity, 0.1f),
		QColor(255, 255, 255), Target_Agents_Contours, Depth_Agents + 0.2);

	// - draw ORCA lines, if they exist

	const auto& orcaSolution = agent.GetOrcaSolution();
	const QColor& orcaColor = orcaSolution.isFeasible ? QColor(0, 0, 0) : QColor(255, 0, 0);
	for (const auto& line : orcaSolution.orcaLines)
	{
		Vector2D dir = line.direction.getnormalized();
		Vector2D drawLinePoint = agentPos + line.point;
		addSegmentsToBuffer({ LineSegment2D(drawLinePoint - 2 * dir, drawLinePoint + 2 * dir) }, orcaColor, Target_Agents_Contours, Depth_Agents + 0.2);
	}
}

void UMANSOpenGLWidget::drawEnvironment(const bool refresh)
{
	// Safety check: return if simulator is not available
	if (simulator == nullptr || simulator->GetWorld() == nullptr)
		return;
	
	const WorldBase* world = simulator->GetWorld();

	// clear the old visualization?
	if (refresh)
	{
		visualizationData[Target_Environment_Solid]->ClearData();
		visualizationData[Target_Environment_Contours]->ClearData();
	}

	// - draw the interior of all obstacles
	for (const auto& ob : world->GetObstacles())
		for (const auto& t : ob.GetTriangles())
			addPointsToBuffer(t, QColor(195, 195, 195), Target_Environment_Solid, Depth_Obstacles);

	// - draw the interior of all target-areas
	const auto& targetAreas = world->GetAreas();
	for (size_t i = 0; i < targetAreas.size(); ++i)
	{
		// Draw with a semi-transparent green color
		for (const auto& t : targetAreas[i].GetTriangles())
			addPointsToBuffer(t, QColor(100, 200, 100, 128), Target_Environment_Solid, Depth_TargetAreas);
	}

	// - draw a grid
	drawGrid(refresh);
}

void UMANSOpenGLWidget::drawGrid(bool refresh)
{
	const WorldBase* world = simulator->GetWorld();

	// clear the old visualization?
	if (refresh)
	{
		visualizationData[Target_Grid]->ClearData();
	}
	
	// Determine the bounds of the grid
	std::pair<Vector2D, Vector2D> bbox;
	// - in toric worlds, use the actual width and height of the world
	if (simulator->GetWorld()->GetType() == WorldBase::TORIC_WORLD)
	{
		bbox = dynamic_cast<const WorldToric*>(world)->GetBoundingBox();

		// draw the bounding box in a different color
		std::vector<Vector2D> grid_boundary = {
			{bbox.first.x,  bbox.first.y },
			{bbox.first.x,  bbox.second.y},
			{bbox.second.x, bbox.second.y},
			{bbox.second.x, bbox.first.y }
		};

		addContourToBuffer(grid_boundary, QColor(255, 0, 0), Target_Grid, Depth_GridBoundary);
	}
	// - otherwise, use a default range of -100 to +100
	else
		bbox = { {-100,-100}, {100, 100} };

	std::vector<LineSegment2D> grid, grid_major;
	const int majorSteps = 10;

	// vertical lines
	for (int x = (int)ceil(bbox.first.x); x <= bbox.second.x; ++x)
	{
		LineSegment2D seg(Vector2D(x, bbox.first.y), Vector2D(x, bbox.second.y));
		if (x % majorSteps == 0)
			grid_major.push_back(seg);
		else
			grid.push_back(seg);
	}

	// horizontal lines
	for (int y = (int)ceil(bbox.first.y); y <= bbox.second.y; ++y)
	{
		LineSegment2D seg(Vector2D(bbox.first.x, y), Vector2D(bbox.second.x, y));
		if (y % majorSteps == 0)
			grid_major.push_back(seg);
		else
			grid.push_back(seg);
	}

	addSegmentsToBuffer(grid_major, QColor(120, 120, 120), Target_Grid, Depth_Grid);
	addSegmentsToBuffer(grid, QColor(220, 220, 220), Target_Grid, Depth_Grid);
}

#pragma endregion

#pragma region [Main OpenGL functions]

void UMANSOpenGLWidget::initializeGL()
{
	f = QOpenGLContext::currentContext()->functions();
	f->initializeOpenGLFunctions();

	// set the background color
	glClearColor(1, 1, 1, 1);

	// Add the vertex and fragment shaders to the program.
	program.addShaderFromSourceCode(QOpenGLShader::Vertex, vertexShaderSource);
	program.addShaderFromSourceCode(QOpenGLShader::Fragment, fragmentShaderSource);

	// Tell the shader program that the "vertex" and "color" attributes can be read from arrays 0 and 1.
	program.bindAttributeLocation("vertex", 0);
	program.bindAttributeLocation("color", 1);

	program.link();
	program.bind();

	// Get the memory position of the projection matrix in the shader program.
	// This will allow us to update the projection matrix faster (by index instead of by name).
	matrixLocationInShader = program.uniformLocation("projectionMatrix");

	// Prepare the vertex array object for first-time use
	visualizationData[Target_Grid] = new VisualizationData(f, GL_LINES);
	visualizationData[Target_Environment_Solid] = new VisualizationData(f, GL_TRIANGLES);
	visualizationData[Target_Environment_Contours] = new VisualizationData(f, GL_LINES);
	visualizationData[Target_Agents_Solid] = new VisualizationData(f, GL_TRIANGLES);
	visualizationData[Target_Agents_Contours] = new VisualizationData(f, GL_LINES);

	glInitialized = true;

	// initialize the simulation
	// Load scenario requested from command line if available, otherwise default
	if (!pendingScenario.isEmpty())
	{
		startNewSimulation(pendingScenario.toStdString());
		pendingScenario.clear();
	}
	else
	{
		// Check if the default scenario file exists
		if (QFileInfo::exists(QString::fromStdString(DefaultScenarioFile)))
		{
			startNewSimulation(DefaultScenarioFile);
		}
		else
		{
			// If default file doesn't exist, try to open a file dialog
			// but don't block initialization
			std::cerr << "Default scenario file not found: " << DefaultScenarioFile << std::endl;
			// The user will be prompted to open a file when they click "Load Scenario"
		}
	}

	program.release();
}

void UMANSOpenGLWidget::paintGL()
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
	glEnable(GL_DEPTH_TEST);

	program.bind();

	// Store the orthographic projection in our vertex shader
	QMatrix4x4 mat; mat.ortho(viewBounds);
	program.setUniformValue(matrixLocationInShader, mat);

	// draw everything
	for (auto vis : visualizationData)
		vis.second->Draw();

	program.release();
}

void UMANSOpenGLWidget::resizeGL(int w, int h)
{
	bool firstTime = !windowSize.isValid();

	if (!firstTime)
	{
		// calculate how much the window size has changed
		auto dx = (float)w - windowSize.width();
		auto dy = (float)h - windowSize.height();

		// how should the view bounds change then?
		auto scale = getScreenToWorldScale();
		dx *= scale.width();
		dy *= scale.height();

		viewBounds.adjust(-dx / 2.0, -dy / 2.0, dx / 2.0, dy / 2.0);
	}

	// store the new window size for later
	windowSize.setWidth(w);
	windowSize.setHeight(h);

	if (firstTime)
	{
		// set the view bounds for first time
		ZoomToFit();
	}
}

#pragma endregion

#pragma region [User interaction]

void UMANSOpenGLWidget::mousePressEvent(QMouseEvent *event)
{
	setFocus(Qt::MouseFocusReason);
	if (event->button() == Qt::MouseButton::MiddleButton)
	{
		panning = true;
		// store the current mouse position, so that we can use it in a drag event
		m_lastPos = event->pos();

		updateCursor();
	}
	else if (event->button() == Qt::MouseButton::LeftButton)
	{
		mousePressConsumed = false;
		const auto modifiers = event->modifiers() | QGuiApplication::keyboardModifiers();
		const bool shiftDetected = (modifiers & Qt::ShiftModifier) || shiftPressed;
		const auto& p = screenToWorld(event->pos());

		if (moveAgentMode)
		{
			Agent* agentToMove = (simulator != nullptr ? simulator->GetWorld()->GetAgent(moveAgentID) : nullptr);
			if (agentToMove != nullptr)
			{
				agentToMove->setPosition(p);
				setActiveAgent(agentToMove);

				if (!simulationRunning && simulator != nullptr)
					simulator->GetWorld()->DoStep();

				drawSimulation();
				update();
			}

			moveAgentMode = false;
			moveAgentID = std::numeric_limits<size_t>::max();
			mousePressConsumed = true;
			return;
		}

		if (modifiers & Qt::ControlModifier)
		{
			// change the goal of the active agent
			if (activeAgent != nullptr)
			{
				activeAgent->setGoal(p);
				drawSimulation();
				update();
			}
			mousePressConsumed = true;
			return;
		}

		if (inAgentSelectMode || shiftDetected)
		{
			// select the agent closest to the mouse position, if it is nearby enough
			if (simulator != nullptr)
			{
				const auto& nearest = simulator->GetWorld()->ComputeNeighbors(p, 50, nullptr);
				if (!nearest.first.empty())
				{
					// check the pixel distance between the mouse and the agent
					double worldDistance = distance(nearest.first[0].GetPosition(), p);
					double screenDistance = worldDistance / getScreenToWorldScale().width();

					// if the agent is close enough, select it
					if (screenDistance <= 50)
					{
						Agent* selectedAgent = simulator->GetWorld()->GetAgent(nearest.first[0].realAgent->getID());
						if (selectedAgent != nullptr)
						{
							setActiveAgent(selectedAgent);
							showAgentContextMenu(event->globalPosition().toPoint());
						}
						else
						{
							setActiveAgent(nullptr);
						}
					}
					// otherwise, don't select anything
					else
					{
						setActiveAgent(nullptr);
					}

				}

				// if there are no nearby agents at all, don't select anything
				else
				{
					setActiveAgent(nullptr);
				}
			}

			drawSimulation();
			update();
			mousePressConsumed = true;
			return;
		}
	}
}

void UMANSOpenGLWidget::mouseReleaseEvent(QMouseEvent *event)
{
	const auto& p = screenToWorld(event->pos());

	if (event->button() == Qt::MouseButton::MiddleButton)
	{
		panning = false;
		updateCursor();
	}

	else if (event->button() == Qt::MouseButton::LeftButton && mousePressConsumed)
	{
		mousePressConsumed = false;
		return;
	}

	else if (event->button() == Qt::MouseButton::RightButton ||
	         (event->button() == Qt::MouseButton::LeftButton && (event->modifiers() & Qt::ControlModifier)))
	{
		// change the goal of the active agent
		if (activeAgent != nullptr)
		{
			activeAgent->setGoal(p);

			drawSimulation();
			update();
		}
	}

	else if (event->button() == Qt::MouseButton::LeftButton)
	{
		const auto modifiers = event->modifiers() | QGuiApplication::keyboardModifiers();
		const bool selecting = inAgentSelectMode || (modifiers & Qt::ShiftModifier);
		if (selecting && simulator != nullptr)
		{
			// select the agent closest to the mouse position, if it is nearby enough
			const auto& nearest = simulator->GetWorld()->ComputeNeighbors(p, 50, nullptr);
			if (!nearest.first.empty())
			{
				// check the pixel distance between the mouse and the agent
				double worldDistance = distance(nearest.first[0].GetPosition(), p);
				double screenDistance = worldDistance / getScreenToWorldScale().width();

				// if the agent is close enough, select it
				if (screenDistance <= 50)
					setActiveAgent(simulator->GetWorld()->GetAgent(nearest.first[0].realAgent->getID()));

				// otherwise, don't select anything
				else
					setActiveAgent(nullptr);

			}

			// if there are no nearby agents at all, don't select anything
			else
				setActiveAgent(nullptr);
		}
		else
		{
			// add an agent at the mouse position
			Agent::Settings settings;
			settings.policy_ = simulator->GetPolicy(0);

			Agent* agent = simulator->GetWorld()->AddAgent(p, settings);
			agent->setGoal(p);
			activeAgent = agent;
			
			// Initialize spatial structures for the new agent if simulation is not running
			if (!simulationRunning && simulator != nullptr)
			{
				simulator->GetWorld()->DoStep();
			}
		}

		drawSimulation();
		update();
	}
}

void UMANSOpenGLWidget::mouseMoveEvent(QMouseEvent *event)
{
	if (panning)
	{
		// calculate how much the mouse has moved
		QPointF diffScreen(event->pos() - m_lastPos);

		// calculate how much the view bounds should be moved then
		auto scale = getScreenToWorldScale();
		QPointF diffWorld(diffScreen.x() * scale.width(), diffScreen.y() * scale.height());

		// move the view bounds by that amount
		viewBounds.adjust(-diffWorld.x(), -diffWorld.y(), -diffWorld.x(), -diffWorld.y());
	}

	// store the new mouse position for later
	m_lastPos = event->pos();

	// refresh the screen
	update();
}

void UMANSOpenGLWidget::wheelEvent(QWheelEvent* event)
{
	auto center = viewBounds.center();

	// zoom in or out
	float scale = (event->angleDelta().y() < 0 ? 1.1 : 0.9);
	viewBounds.setWidth(viewBounds.width() * scale);
	viewBounds.setHeight(viewBounds.height() * scale);

	// keep the center point the same
	viewBounds.moveCenter(center);

	// refresh the screen
	update();
}

void UMANSOpenGLWidget::keyPressEvent(QKeyEvent* event)
{
	if (event->key() == Key_SelectAgent)
	{
		shiftPressed = true;
		inAgentSelectMode = true;
		updateCursor();
	}

	else if (event->key() == Key_PauseResume)
	{
		// pause or resume the simulation
		if (simulationRunning)
			PauseSimulation();
		else
			PlaySimulation();
	}

	else if (event->key() == Key_DeleteAgent || event->key() == Key_DeleteAgent_Alt)
	{
		// delete the selected agent
		if (activeAgent != nullptr)
		{
			simulator->GetWorld()->RemoveAgent(activeAgent->getID());
			setActiveAgent(nullptr);
			drawSimulation();
			update();
		}
	}

	else if (event->key() == Qt::Key::Key_S)
	{
		MakeScreenshot();
	}

	else if (event->key() == Qt::Key::Key_Escape)
	{
		// quit the application
		QCoreApplication::instance()->quit();
	}
}

void UMANSOpenGLWidget::keyReleaseEvent(QKeyEvent* event)
{
	if (event->key() == Key_SelectAgent)
	{
		shiftPressed = false;
		inAgentSelectMode = false;
		updateCursor();
	}
}

void UMANSOpenGLWidget::showAgentContextMenu(const QPoint& globalPos)
{
	if (activeAgent == nullptr || simulator == nullptr)
		return;

	QMenu menu(this);
	QAction* deleteAction = menu.addAction("Delete");
	QMenu* policyMenu = menu.addMenu("Policy");
	QAction* moveAction = menu.addAction("Move");

	// Resolve policies directory based on current scenario
	QString scenarioFile = QString::fromStdString(simulator->GetScenarioFilename());
	QFileInfo scenarioInfo(scenarioFile);
	QDir scenarioDir = scenarioInfo.dir();
	QDir policiesDir;
	if (scenarioDir.exists("policies"))
		policiesDir = QDir(scenarioDir.filePath("policies"));
	else if (scenarioDir.exists("Policies"))
		policiesDir = QDir(scenarioDir.filePath("Policies"));
	else
	{
		QDir cwd(QDir::currentPath());
		if (cwd.exists("policies"))
			policiesDir = QDir(cwd.filePath("policies"));
		else if (cwd.exists("examples/policies"))
			policiesDir = QDir(cwd.filePath("examples/policies"));
	}

	if (policiesDir.exists())
	{
		QStringList filters;
		filters << "*.xml";
		const QFileInfoList policyFiles = policiesDir.entryInfoList(filters, QDir::Files | QDir::Readable, QDir::Name);
		if (policyFiles.isEmpty())
		{
			QAction* emptyAction = policyMenu->addAction("No policies found");
			emptyAction->setEnabled(false);
		}
		else
		{
			for (const QFileInfo& info : policyFiles)
			{
				QAction* policyAction = policyMenu->addAction(info.baseName());
				policyAction->setData(info.absoluteFilePath());
			}
		}
	}
	else
	{
		QAction* emptyAction = policyMenu->addAction("No policies found");
		emptyAction->setEnabled(false);
	}

	QAction* selected = menu.exec(globalPos);
	if (!selected)
		return;

	if (selected == deleteAction)
	{
		simulator->GetWorld()->RemoveAgent(activeAgent->getID());
		setActiveAgent(nullptr);
		moveAgentMode = false;
		moveAgentID = std::numeric_limits<size_t>::max();
		drawSimulation();
		update();
		return;
	}

	if (selected == moveAction)
	{
		moveAgentMode = true;
		moveAgentID = activeAgent->getID();
		return;
	}

	const QString policyFile = selected->data().toString();
	if (!policyFile.isEmpty())
	{
		Policy* policy = nullptr;
		const std::string policyKey = policyFile.toStdString();
		auto it = policyCache_.find(policyKey);
		if (it != policyCache_.end())
			policy = it->second;
		else
		{
			policy = simulator->LoadPolicyFromFile(policyKey);
			if (policy != nullptr)
				policyCache_[policyKey] = policy;
		}

		if (policy != nullptr && activeAgent != nullptr)
		{
			activeAgent->setPolicy(policy);
			drawSimulation();
			update();
		}
	}
}

void UMANSOpenGLWidget::setActiveAgent(Agent* agent)
{
	activeAgent = agent;
	activeAgentID = (agent == nullptr ? std::numeric_limits<size_t>::max() : activeAgent->getID());
}

void UMANSOpenGLWidget::checkActiveAgent()
{
	// if the agent with the desired ID no longer exists, reset the pointer to the selected agent
	if (activeAgentID != std::numeric_limits<size_t>::max() && simulator->GetWorld()->GetAgent(activeAgentID) == nullptr)
		setActiveAgent(nullptr);
}

#pragma endregion

#pragma region [Environment and simulation]

void UMANSOpenGLWidget::updateCursor()
{
	if (inAgentSelectMode)
		setCursor(Qt::PointingHandCursor);
	else if (panning)
		setCursor(Qt::OpenHandCursor);
	else
		setCursor(Qt::ArrowCursor);
}

void UMANSOpenGLWidget::updateSimulation()
{
	simulator->RunSimulationSteps(1);
	checkActiveAgent();
	drawSimulation();
	update();

	if (makeScreenshotsPerFrame)
		MakeScreenshot();

	// visualize the new simulation time
	updateSimulationTimerText();

	// check if all agents have reached their goals
	const auto& agents = simulator->GetWorld()->GetAgents();
	if (!agents.empty())
	{
		bool allReached = true;
		for (const Agent* agent : agents)
		{
			if (!agent->hasReachedGoal())
			{
				allReached = false;
				break;
			}
		}
		
		if (allReached)
			PauseSimulation();
	}
}

void UMANSOpenGLWidget::updateSimulationTimerText()
{
	// Safety check: only update if simulator is available
	if (simulator == nullptr || simulator->GetWorld() == nullptr)
	{
		mainApplication->GetUI().Label_SimulationTime->setText("00:00.000");
		return;
	}
	
	auto simulationTime = simulator->GetWorld()->GetCurrentTime();

	int totalMilliseconds = (int)round(1000 * simulationTime);

	int totalSeconds = totalMilliseconds / 1000;
	int totalMinutes = totalSeconds / 60;

	int millisecondsComponent = totalMilliseconds % 1000;
	int secondsComponent = totalSeconds % 60;
	int minutesComponent = totalMinutes % 60;

	std::string timeText =
		HelperFunctions::ToStringWithLeadingZeros(totalMinutes, 2) + ":"
		+ HelperFunctions::ToStringWithLeadingZeros(secondsComponent, 2) + "."
		+ HelperFunctions::ToStringWithLeadingZeros(millisecondsComponent, 3);

	mainApplication->GetUI().Label_SimulationTime->setText(QString(timeText.c_str()));
}

#pragma endregion