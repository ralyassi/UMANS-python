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

#include "UMANSQtGuiApplication.h"
#include "ConfigurationDialog.h"

UMANSQtGuiApplication::UMANSQtGuiApplication(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	simulationView = ui.SimulationView;
	if (simulationView != nullptr)
		simulationView->SetMainApplication(this);
	// Ensure playback buttons are disabled until a scenario is loaded
	if (ui.Button_Play != nullptr)
		ui.Button_Play->setEnabled(false);
	if (ui.Button_Pause != nullptr)
		ui.Button_Pause->setEnabled(false);
}

void UMANSQtGuiApplication::LoadScenario(const QString& scenarioFilename)
{
	if (simulationView == nullptr)
		return;

	simulationView->LoadScenario(scenarioFilename);
}

void UMANSQtGuiApplication::OpenConfigurationDialog()
{
	ConfigurationDialog dialog(this);
	
	// Show the dialog and check if user clicked OK
	if (dialog.exec() == QDialog::Accepted)
	{
		// Refresh the visualization if cost function is being displayed
		// The RefreshVisualization method will check if it's safe to update
		if (simulationView != nullptr)
		{
			simulationView->RefreshVisualization();
			// Apply the new default policy to all loaded agents
			simulationView->ApplyPolicyToAgents();
			// Reset and redraw the display
			simulationView->update();
		}
	}
}
