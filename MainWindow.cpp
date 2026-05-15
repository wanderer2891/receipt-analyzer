#include "MainWindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QImageReader>
#include <QMenuBar>
#include <QMessageBox>
#include <QPixmap>
#include <QTextEdit>
#include <QDockWidget>

#include <iostream>

#include <tesseract/baseapi.h>
#include <leptonica/allheaders.h>

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
{
    setWindowTitle("Receipt Scanner");

    imageLabel = new QLabel(this);
    imageLabel->setAlignment(Qt::AlignCenter);
    imageLabel->setBackgroundRole(QPalette::Base);
    imageLabel->setSizePolicy(QSizePolicy::Ignored, QSizePolicy::Ignored);
    imageLabel->setScaledContents(false);

    scrollArea = new QScrollArea(this);
    scrollArea->setBackgroundRole(QPalette::Dark);
    scrollArea->setWidget(imageLabel);
    scrollArea->setWidgetResizable(true);

    setCentralWidget(scrollArea);

    createMenus();
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void MainWindow::createMenus()
{
    QMenu* fileMenu = menuBar()->addMenu("&File");

    QAction* openAction = new QAction("&Open Image...", this);
    openAction->setShortcut(QKeySequence::Open);

    connect(openAction, &QAction::triggered, this, &MainWindow::loadImage);

    fileMenu->addAction(openAction);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void MainWindow::loadImage()
{
    const QString imagePath = QFileDialog::getOpenFileName(
        this,
        "Open Receipt Image",
        QString(),
        "Images (*.png *.jpg *.jpeg *.bmp *.tif *.tiff);;All Files (*.*)"
    );

    if(imagePath.isEmpty())
    {
        return;
    }

    displayImage(imagePath);

    if(!currentImagePath.isEmpty())
    {
        runOcr(currentImagePath);
    }
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void MainWindow::displayImage(const QString& imagePath)
{
    QImageReader reader(imagePath);
    reader.setAutoTransform(true);

    const QImage image = reader.read();

    if(image.isNull())
    {
        QMessageBox::critical(
            this,
            "Image Load Failed",
            "Could not load image:\n" + imagePath
        );

        currentImagePath.clear();
        return;
    }

    QPixmap pixmap = QPixmap::fromImage(image);

    imageLabel->setPixmap(pixmap);
    imageLabel->adjustSize();

    currentImagePath = imagePath;
    setWindowTitle("Receipt Scanner - " + imagePath);
}

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void MainWindow::runOcr(const QString& imagePath)
{
    tesseract::TessBaseAPI ocr;

    const char* tessdataPath =
        "C:/dev/vcpkg/installed/x64-windows/share/tessdata";

    if(ocr.Init(tessdataPath, "eng"))
    {
        QMessageBox::critical(
            this,
            "OCR Error",
            "Failed to initialize Tesseract.\n\n"
            "Check your tessdata path."
        );
        return;
    }
    ocr.SetPageSegMode(tesseract::PSM_SINGLE_BLOCK);
    ocr.SetVariable("preserve_interword_spaces", "1");
    Pix* image = pixRead(imagePath.toStdString().c_str());

    if(!image)
    {
        QMessageBox::critical(
            this,
            "OCR Error",
            "Tesseract could not read the image."
        );
        return;
    }

    ocr.SetImage(image);

    char* text = ocr.GetUTF8Text();

    QString extractedText;

    if(text)
    {
        extractedText = QString::fromUtf8(text);
        delete[] text;
    }

    pixDestroy(&image);

    if(extractedText.trimmed().isEmpty())
    {
        QMessageBox::information(
            this,
            "OCR Result",
            "No text was detected."
        );
        return;
    }

    QTextEdit* textEdit = new QTextEdit(this);
    textEdit->setReadOnly(true);
    textEdit->setPlainText(extractedText);

    QDockWidget* dock = new QDockWidget("Extracted Receipt Text", this);
    dock->setWidget(textEdit);

    addDockWidget(Qt::RightDockWidgetArea, dock);
}