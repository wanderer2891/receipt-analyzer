#include <iostream>
#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>
#include <QApplication>
#include "MainWindow.hpp"

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////


int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    MainWindow window;
    window.resize(1000, 700);
    window.show();

    return app.exec();
}
