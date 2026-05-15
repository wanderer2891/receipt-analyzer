#include "MainWindow.hpp"

#include <QAction>
#include <QFileDialog>
#include <QImageReader>
#include <QMenuBar>
#include <QMessageBox>
#include <QPixmap>
#include <QTextEdit>
#include <QDockWidget>
#include <QCoreApplication>
#include <QDateTime>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QJsonArray>
#include <QJsonDocument>
#include <QJsonObject>
#include <QSettings>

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
    QSettings settings(
        "ReceiptAnalyzer",
        "ReceiptAnalyzerApp"
    );

    const QString lastReceiptImageDir = settings.value(
        "lastReceiptImageDir",
        QDir::homePath()
    ).toString();

    const QString imagePath = QFileDialog::getOpenFileName(
        this,
        "Open Receipt Image",
        lastReceiptImageDir,
        "Images (*.png *.jpg *.jpeg *.bmp *.tif *.tiff);;All Files (*.*)"
    );

    if(imagePath.isEmpty())
    {
        return;
    }

    const QFileInfo imageFileInfo(imagePath);

    settings.setValue(
        "lastReceiptImageDir",
        imageFileInfo.absolutePath()
    );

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

    saveRawOcrResult(imagePath, extractedText);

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

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
void MainWindow::saveRawOcrResult(
    const QString& imagePath,
    const QString& rawOcrText
)
{
    const QString appDir = QCoreApplication::applicationDirPath();

    QDir rawProcessingDir(appDir + "/raw_processing");

    if(!rawProcessingDir.exists())
    {
        if(!rawProcessingDir.mkpath("."))
        {
            QMessageBox::warning(
                this,
                "Save Error",
                "Could not create raw_processing directory."
            );
            return;
        }
    }

    const QFileInfo imageFileInfo(imagePath);

    const QString timestamp =
        QDateTime::currentDateTime().toString("yyyyMMdd_HHmmss_zzz");

    const QString jsonFileName =
        imageFileInfo.completeBaseName()
        + "_"
        + timestamp
        + ".json";

    const QString jsonFilePath = rawProcessingDir.filePath(jsonFileName);

    QJsonObject root;
    root["receipt_scan_path"] = imagePath;
    root["ocr_raw_text"] = rawOcrText;

    QJsonArray rawLines;

    const QStringList lines = rawOcrText.split('\n');

    for(const QString& line : lines)
    {
        rawLines.append(line);
    }

    root["ocr_raw_lines"] = rawLines;

    QJsonDocument document(root);

    QFile file(jsonFilePath);

    if(!file.open(QIODevice::WriteOnly | QIODevice::Text))
    {
        QMessageBox::warning(
            this,
            "Save Error",
            "Could not write OCR JSON file:\n" + jsonFilePath
        );
        return;
    }

    file.write(document.toJson(QJsonDocument::Indented));
    file.close();
}
