#pragma once

#include <QObject>
#include <QThread>
#include <atomic>

#include <opencv2/opencv.hpp>

class CameraWorker : public QThread
{
    Q_OBJECT

public:
    explicit CameraWorker(QObject* parent = nullptr);
    ~CameraWorker();

    void startCamera(int index = 0);
    void stop();

    bool isRunning() const { return running; }

signals:
    void frameReady(const cv::Mat& frame);
    void statusMessage(const QString& msg);

protected:
    void run() override;

private:
    std::atomic<bool> running{ false };
    int camIndex{ 0 };
    cv::VideoCapture cap;
};
