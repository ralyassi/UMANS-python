/****************************************************************************
**
** Copyright (C) 2016 The Qt Company Ltd.
** Contact: https://www.qt.io/licensing/
**
** This file is part of the examples of the Qt Toolkit.
**
** $QT_BEGIN_LICENSE:BSD$
** Commercial License Usage
** Licensees holding valid commercial Qt licenses may use this file in
** accordance with the commercial license agreement provided with the
** Software or, alternatively, in accordance with the terms contained in
** a written agreement between you and The Qt Company. For licensing terms
** and conditions see https://www.qt.io/terms-conditions. For further
** information use the contact form at https://www.qt.io/contact-us.
**
** BSD License Usage
** Alternatively, you may use this file under the terms of the BSD license
** as follows:
**
** "Redistribution and use in source and binary forms, with or without
** modification, are permitted provided that the following conditions are
** met:
**   * Redistributions of source code must retain the above copyright
**     notice, this list of conditions and the following disclaimer.
**   * Redistributions in binary form must reproduce the above copyright
**     notice, this list of conditions and the following disclaimer in
**     the documentation and/or other materials provided with the
**     distribution.
**   * Neither the name of The Qt Company Ltd nor the names of its
**     contributors may be used to endorse or promote products derived
**     from this software without specific prior written permission.
**
**
** THIS SOFTWARE IS PROVIDED BY THE COPYRIGHT HOLDERS AND CONTRIBUTORS
** "AS IS" AND ANY EXPRESS OR IMPLIED WARRANTIES, INCLUDING, BUT NOT
** LIMITED TO, THE IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR
** A PARTICULAR PURPOSE ARE DISCLAIMED. IN NO EVENT SHALL THE COPYRIGHT
** OWNER OR CONTRIBUTORS BE LIABLE FOR ANY DIRECT, INDIRECT, INCIDENTAL,
** SPECIAL, EXEMPLARY, OR CONSEQUENTIAL DAMAGES (INCLUDING, BUT NOT
** LIMITED TO, PROCUREMENT OF SUBSTITUTE GOODS OR SERVICES; LOSS OF USE,
** DATA, OR PROFITS; OR BUSINESS INTERRUPTION) HOWEVER CAUSED AND ON ANY
** THEORY OF LIABILITY, WHETHER IN CONTRACT, STRICT LIABILITY, OR TORT
** (INCLUDING NEGLIGENCE OR OTHERWISE) ARISING IN ANY WAY OUT OF THE USE
** OF THIS SOFTWARE, EVEN IF ADVISED OF THE POSSIBILITY OF SUCH DAMAGE."
**
** $QT_END_LICENSE$
**
****************************************************************************/

#include "UMANSOpenGLWidget.h"
#include "UMANSQtGuiApplication.h"

#include <QMouseEvent>
#include <QTimer>
#include <QOpenGLShaderProgram>
#include <QCoreApplication>
#include <QFileDialog>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#include <tools/Color.h>
#include <tools/HelperFunctions.h>

// Enable this line to change the visualization for video purposes.
//#define MAKE_VIDEOS

// Vertex shader: calculates the position of a vertex in the OpenGL view, and passes a color onto the fragment shader.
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
static const Qt::Key Key_DeleteRoute = Qt::Key::Key_R;

static const int nrThreadsForSimulation = 4;

static const std::string DefaultScenarioFile = "../examples/Circle15-RVO.xml";

const double Depth_Grid = 0.1;
const double Depth_Obstacles = 0.2;
const double Depth_Agents = 0.5;

UMANSOpenGLWidget::UMANSOpenGLWidget(QWidget *parent) : QOpenGLWidget(parent), simulationTimer(nullptr), simulator(nullptr), activeAgent(nullptr)
{
	panning = false;
	simulationRunning = false;
	inAgentSelectMode = false;
	makeScreenshotsPerFrame = false;

	setFocusPolicy(Qt::FocusPolicy::ClickFocus);

	mainApplication = (UMANSQtGuiApplication*)parent;
}

void UMANSOpenGLWidget::resetVisualization(bool deleteCurrentVisualization)
{
	if (deleteCurrentVisualization)
	{
		// delete all visualization
		for (auto& vis : visualizationData)
			vis.second->ClearData();
		ZoomToFit();
	}

	drawEnvironment();
	drawSimulation();

	// visualize the new simulation time
	updateSimulationTimerText();

	update();
}

void UMANSOpenGLWidget::startNewSimulation(const std::string& scenarioFilename)
{
	bool firstTime = simulator == nullptr;

	// try to load a new simulation
	CrowdSimulator* newSimulator = CrowdSimulator::FromConfigFile(scenarioFilename, false);
	if (newSimulator != nullptr)
	{
		// delete the current simulation, if applicable
		if (simulator != nullptr)
			delete simulator;

		setActiveAgent(nullptr);

		simulator = newSimulator;
	}

	// reset the UI
	resetVisualization(!firstTime);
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
	simulationTimer->stop();

	mainApplication->GetUI().Button_Play->setEnabled(true);
	mainApplication->GetUI().Button_Pause->setEnabled(false);
}

void UMANSOpenGLWidget::ResetSimulation()
{
	startNewSimulation(simulator->GetScenarioFilename());
	PauseSimulation();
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

void UMANSOpenGLWidget::SetPlaybackMultiplier(int value)
{
	playbackMultiplier = value;

	bool simulationWasPlaying = false;

	// prepare a timer for automatically running the simulation
	if (simulationTimer == nullptr)
		simulationTimer = new QTimer(this);
	else
	{
		disconnect(simulationTimer, SIGNAL(timeout()), this, SLOT(updateSimulation()));

		if (simulationTimer->isActive())
		{
			simulationWasPlaying = true;
			simulationTimer->stop();
		}
	}

	simulationTimer->setInterval((int)(1000 * simulator->GetWorld()->GetDeltaTime() / playbackMultiplier));
	connect(simulationTimer, SIGNAL(timeout()), this, SLOT(updateSimulation()));


	// if the simulation was running before we changed this multiplier, make sure it continues running
	if (simulationWasPlaying)
		simulationTimer->start();
}

void UMANSOpenGLWidget::OpenScenarioFileDialog()
{
	PauseSimulation();
	// get the folder that contained the current environment
	const std::string& currentEnvFilename = simulator->GetScenarioFilename();
	const std::string& currentEnvFolder = currentEnvFilename.substr(0, currentEnvFilename.find_last_of('/'));

	// open a dialog that starts at that folder
	const QString& fileName = QFileDialog::getOpenFileName(this,
		tr("Open Scenario File..."), QString::fromStdString(currentEnvFolder),
		tr("Scenarios (*.xml);;All Files (*)"));

	if (fileName.isEmpty())
		return;

	// reset the simulation
	startNewSimulation(fileName.toStdString());
}

void UMANSOpenGLWidget::ToggleCSVOutput()
{
	writeCSVOutput = !writeCSVOutput;
	if (writeCSVOutput)
		simulator->StartCSVOutput("../output/");
	else
		simulator->StopCSVOutput();
}

void UMANSOpenGLWidget::ZoomToFit()
{
	// find the bbox and aspect ratio of the environment
	const std::pair<Vector2D, Vector2D>& bbox = { {-10, -10}, {10, 10} };
	double width_environment = bbox.second.x - bbox.first.x;
	double height_environment = bbox.second.y - bbox.first.y;
	double aspect_environment = width_environment / height_environment;

	// compare it with the aspect ratio of the window
	double width_window = windowSize.width();
	double height_window = windowSize.height();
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

void UMANSOpenGLWidget::MakeScreenshot()
{
	const QRect rect(0, 0, width(), height());
	QPixmap pixmap = grab(rect);

	std::string scenarioPath = simulator->GetScenarioFilename();
	auto lastSlash = scenarioPath.find_last_of("/");
	std::string scenarioName = (lastSlash == std::string::npos ? scenarioPath : scenarioPath.substr(lastSlash + 1));
	std::string scenarioFolder = (lastSlash == std::string::npos ? "" : scenarioPath.substr(0, lastSlash));

	std::string filename = scenarioFolder + "/screenshots/" + scenarioName + "-" + HelperFunctions::ToStringWithLeadingZeros((int)(simulator->GetWorld()->GetCurrentTime()*1000), 4) + ".png";
	pixmap.save(filename.c_str());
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
	visualizationData[Target_Agents_Solid]->ClearData();
	visualizationData[Target_Agents_Contours]->ClearData();

	for (const auto& agent : simulator->GetWorld()->GetAgents())
		drawAgent(*agent);
}

void UMANSOpenGLWidget::drawAgent(const Agent& agent)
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
	Color agentColor(255, 180, 0);
	QColor agentQColor(agentColor.r, agentColor.g, agentColor.b);
	addPointsToBuffer(approximateDisk_Triangles(agent.getPosition(), radius), agentQColor, Target_Agents_Solid, Depth_Agents);

	if (isActiveAgent)
	{
		// highlight the agent
		addPointsToBuffer(approximateDisk_Triangles(agent.getPosition(), radius*1.25), QColor(0, 0, 0), Target_Agents_Solid, Depth_Agents);

		// draw the goal
		addPointsToBuffer(approximateDisk_Triangles(agent.getGoal(), radius, 8), QColor(0, 255, 128), Target_Agents_Solid, Depth_Agents);
	}

	/*// draw the trajectory that the agent has traversed so far
	QColor agentQColorLight(255 - (255 - agentColor.r) / 3, 255 - (255 - agentColor.g) / 3, 255 - (255 - agentColor.b) / 3);

	for (const auto& pt : agent.GetTrajectory())
		addPointsToBuffer(approximateDisk_Triangles(pt, radius / 3.0), agentQColorLight, Target_DynamicData_Solid, Depth_Obstacles);*/
}

void UMANSOpenGLWidget::drawEnvironment(const bool refresh)
{
	// clear the old visualization?
	if (refresh)
	{
		visualizationData[Target_Grid]->ClearData();
		visualizationData[Target_Environment_Solid]->ClearData();
		visualizationData[Target_Environment_Contours]->ClearData();
	}

	// - draw the interior of all obstacles
	for (const auto& ob : simulator->GetWorld()->GetObstacles())
		for (const auto& t : ob.GetTriangles())
			addPointsToBuffer(t, QColor(195, 195, 195), Target_Environment_Solid, Depth_Obstacles);

	// - draw a grid for scale
	std::vector<LineSegment2D> grid, grid_major;
	const int xMin = -100, xMax = 100, yMin = -100, yMax = 100, majorSteps = 10;
	for (int x = xMin; x <= xMax; ++x)
	{
		LineSegment2D seg(Vector2D(x, yMin), Vector2D(x, yMax));
		if (x % majorSteps == 0)
			grid_major.push_back(seg);
		else
			grid.push_back(seg);
	}
	for (int y = yMin; y <= yMax; ++y)
	{
		LineSegment2D seg(Vector2D(xMin, y), Vector2D(xMax, y));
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
#ifdef MAKE_VIDEOS
	glClearColor(0, 0, 0, 1);
#else
	glClearColor(1, 1, 1, 1);
#endif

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

	// initialize the simulation
	startNewSimulation(DefaultScenarioFile);

	// prepare a timer for updating the simulation
	SetPlaybackMultiplier(1);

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
	if (event->button() == Qt::MouseButton::MiddleButton)
	{
		panning = true;
		// store the current mouse position, so that we can use it in a drag event
		m_lastPos = event->pos();

		updateCursor();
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

	else if (event->button() == Qt::MouseButton::LeftButton)
	{
		if (inAgentSelectMode)
		{
			// select the agent closest to the mouse position, if it is nearby enough
			const auto& nearest = simulator->GetWorld()->ComputeNeighbors(p, 50, nullptr);
			if (!nearest.first.empty())
			{
				// check the pixel distance between the mouse and the agent
				double worldDistance = distance(nearest.first[0].position, p);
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
		}

		drawSimulation();
		update();
	}

	else if (event->button() == Qt::MouseButton::RightButton)
	{
		// change the goal of the active agent
		if (activeAgent != nullptr)
		{
			activeAgent->setGoal(p);

			drawSimulation();
			update();
		}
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

	else if (event->key() == Key_DeleteAgent)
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
		inAgentSelectMode = false;
		updateCursor();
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
}

void UMANSOpenGLWidget::updateSimulationTimerText()
{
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