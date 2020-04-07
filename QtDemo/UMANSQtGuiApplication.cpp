#include "UMANSQtGuiApplication.h"

UMANSQtGuiApplication::UMANSQtGuiApplication(QWidget *parent)
	: QWidget(parent)
{
	ui.setupUi(this);
	simulationView = ui.SimulationView;
}
