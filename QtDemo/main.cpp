#include "UMANSQtGuiApplication.h"
#include <QtWidgets/QApplication>

int main(int argc, char *argv[])
{
	QApplication a(argc, argv);
	UMANSQtGuiApplication w;
	w.show();
	return a.exec();
}
