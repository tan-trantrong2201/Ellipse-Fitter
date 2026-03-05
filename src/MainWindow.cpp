#include "MainWindow.h"

#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QJsonObject>
#include <QJsonArray>
#include <QFile>
#include <QThread>

MainWindow::MainWindow(QWidget* parent): QMainWindow(parent)
{
    setupUi();

    worker = new CameraWorker();

    connect(worker, &CameraWorker::frameReady, this, &MainWindow::onFrameReady);
    connect(worker, &CameraWorker::statusMessage, this, &MainWindow::updateStatusMessage);
}

MainWindow::~MainWindow()
{
    if (worker && worker->isRunning())
        worker->stop();

    delete worker;
}

void MainWindow::setupUi()
{
    QWidget* w = new QWidget(this);
    setCentralWidget(w);

    QVBoxLayout* mainLay = new QVBoxLayout(w);

    imageLabel = new QLabel();
    imageLabel->setMinimumSize(640, 480);
    imageLabel->setAlignment(Qt::AlignCenter);
    mainLay->addWidget(imageLabel);

    QHBoxLayout* ctlLay = new QHBoxLayout();

    btnOpenImage = new QPushButton("Open Image");
    btnStartCam  = new QPushButton("Start Camera");
    btnStopCam   = new QPushButton("Stop Camera");
    btnExportCSV = new QPushButton("Export CSV");
    btnSaveJSON  = new QPushButton("Save JSON");

    ctlLay->addWidget(btnOpenImage);
    ctlLay->addWidget(btnStartCam);
    ctlLay->addWidget(btnStopCam);
    ctlLay->addWidget(btnExportCSV);
    ctlLay->addWidget(btnSaveJSON);

    mainLay->addLayout(ctlLay);

    QHBoxLayout* sliders = new QHBoxLayout();

    sliderThresh = new QSlider(Qt::Horizontal);
    sliderThresh->setRange(0, 255);
    sliderThresh->setValue(0);

    sliderMinBlob = new QSlider(Qt::Horizontal);
    sliderMinBlob->setRange(1, 5000);
    sliderMinBlob->setValue(5);

    sliderMaxBlob = new QSlider(Qt::Horizontal);
    sliderMaxBlob->setRange(1, 20000);
    sliderMaxBlob->setValue(10000);

    sliders->addWidget(sliderThresh);
    sliders->addWidget(sliderMinBlob);
    sliders->addWidget(sliderMaxBlob);

    mainLay->addLayout(sliders);

    statusBar_ = statusBar();

    connect(btnStartCam,  &QPushButton::clicked, this, &MainWindow::onStartCamera);
    connect(btnStopCam,   &QPushButton::clicked, this, &MainWindow::onStopCamera);
    connect(btnOpenImage, &QPushButton::clicked, this, &MainWindow::onOpenImage);
    connect(btnExportCSV, &QPushButton::clicked, this, &MainWindow::onExportCSV);
    connect(btnSaveJSON,  &QPushButton::clicked, this, &MainWindow::onSaveJSON);
}

void MainWindow::onStartCamera()
{
    if (!cameraRunning)
    {
        worker->startCamera(0); // default camera
        cameraRunning = true;
    }
}

void MainWindow::onStopCamera()
{
    if (cameraRunning)
    {
        worker->stop();
        cameraRunning = false;
    }
}

void MainWindow::onOpenImage()
{
    QString file = QFileDialog::getOpenFileName(this, "Open image", QString(), "Images (*.png *.jpg *.bmp)");

    if (file.isEmpty())
        return;

    cv::Mat img = cv::imread(file.toStdString(), cv::IMREAD_COLOR);
    if (img.empty())
        return;

    processAndDisplay(img);
}

void MainWindow::onFrameReady(const cv::Mat& frame)
{
    // Called from worker thread; Qt will queue to UI thread
    currentFrame = frame.clone();
    processAndDisplay(currentFrame);
}

void MainWindow::processAndDisplay(const cv::Mat& frame)
{
    auto res = fitter.process(frame);

    cv::Mat disp = frame.clone();
    fitter.drawResult(disp, res);

    
    QImage qimg(disp.data, disp.cols, disp.rows, static_cast<int>(disp.step), QImage::Format_BGR888);

    imageLabel->setPixmap(QPixmap::fromImage(qimg).scaled(imageLabel->size(), Qt::KeepAspectRatio));

    updateStatusMessage(
        QString("Blobs=%1; RMSE LS=%2; RMSE RANSAC=%3")
            .arg(static_cast<int>(res.blobCount))
            .arg(res.rmseLS, 0, 'f', 3)
            .arg(res.rmseRANSAC, 0, 'f', 3)
    );
}

void MainWindow::onExportCSV()
{
    QString file = QFileDialog::getSaveFileName(this, "Export CSV", QString(), "CSV Files (*.csv)");

    if (file.isEmpty())
        return;

    fitter.exportCSV(file.toStdString());
}

void MainWindow::onSaveJSON()
{
    QString file = QFileDialog::getSaveFileName(this, "Save JSON"QString(), "JSON Files (*.json)");

    if (file.isEmpty())
        return;

    fitter.saveJSON(file.toStdString());
}

void MainWindow::updateStatusMessage(const QString& msg)
{
    statusBar_->showMessage(msg, 5000);
}
