#include "CameraWorker.h"

#include <QThread>
#include <QDebug>

CameraWorker::CameraWorker(QObject* parent)
    : QThread(parent)
{
}

CameraWorker::~CameraWorker()
{
    stop();
}

void CameraWorker::startCamera(int index)
{
    if (running)
        return;

    camIndex = index;
    running = true;
    start();
}

void CameraWorker::stop()
{
    running = false;

    if (cap.isOpened())
        cap.release();

    quit();
    wait();
}

void CameraWorker::run()
{
    cap.open(camIndex);

    if (!cap.isOpened())
    {
        emit statusMessage("Cannot open camera");
        running = false;
        return;
    }

    emit statusMessage("Camera started");

    cv::Mat frame;
    while (running)
    {
        cap >> frame;

        if (frame.empty())
        {
            QThread::msleep(10);
            continue;
        }

        emit frameReady(frame);

        QThread::msleep(10);
    }

    cap.release();
    emit statusMessage("Camera stopped");
}
