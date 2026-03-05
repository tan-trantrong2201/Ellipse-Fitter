#pragma once

#include <QMainWindow>
#include <QLabel>
#include <QPushButton>
#include <QSlider>
#include <QCheckBox>
#include <QComboBox>
#include <QSpinBox>
#include <QStatusBar>
#include <QGraphicsView>
#include <QGraphicsScene>
#include <QFileDialog>
#include <QJsonDocument>

#include <opencv2/opencv.hpp>

#include "CameraWorker.h"
#include "EllipseFitter.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onStartCamera();
    void onStopCamera();
    void onOpenImage();
    void onFrameReady(const cv::Mat& frame);
    void onProcessFrame();
    void onExportCSV();
    void onSaveJSON();
    void updateStatusMessage(const QString& msg);

private:
    void setupUi();
    void processAndDisplay(const cv::Mat& frame);

private:
    QLabel* imageLabel;
    QPushButton* btnStartCam;
    QPushButton* btnStopCam;
    QPushButton* btnOpenImage;
    QPushButton* btnExportCSV;
    QPushButton* btnSaveJSON;

    QSlider* sliderThresh;
    QSlider* sliderMinBlob;
    QSlider* sliderMaxBlob;

    CameraWorker* worker;
    EllipseFitter fitter;
    QStatusBar* statusBar_;

    cv::Mat currentFrame;
    bool cameraRunning = false;
};
