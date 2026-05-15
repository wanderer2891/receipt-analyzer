#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QScrollArea>
#include <QString>

////////////////////////////////////////////////////////////////////////////////
////////////////////////////////////////////////////////////////////////////////
class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void loadImage();

private:
    void createMenus();
    void displayImage(const QString& imagePath);
    void runOcr(const QString& imagePath);
    void saveRawOcrResult(
        const QString& imagePath,
        const QString& rawOcrText
    );

private:
    QLabel* imageLabel = nullptr;
    QScrollArea* scrollArea = nullptr;

    QString currentImagePath;
};