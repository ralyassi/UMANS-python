#pragma once

#include <QtWidgets/QWidget>
#include "ui_UMANSQtGuiApplication.h"

class OGLWidget;

class UMANSQtGuiApplication : public QWidget
{
	Q_OBJECT

private:
	Ui::Application ui;
	UMANSOpenGLWidget* simulationView;

public:
	UMANSQtGuiApplication(QWidget *parent = Q_NULLPTR);
	inline Ui::Application& GetUI() { return ui; }
};
