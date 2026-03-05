#pragma once

#include <vector>
#include <opencv2/opencv.hpp>

struct FitResult
{
    bool valid = false;
    double cx = 0, cy = 0;
    double major = 0, minor = 0;
    double angle = 0;        // axes in pixels, angle in degrees
    double rmseLS = 0;       // direct LS
    double rmseRANSAC = 0;   // after RANSAC
    int blobCount = 0;
};

class EllipseFitter
{
public:
    EllipseFitter();

    FitResult process(const cv::Mat& img);
    void drawResult(cv::Mat& img, const FitResult& res);
    void exportCSV(const std::string& file);
    void saveJSON(const std::string& file);

private:
    FitResult fitLeastSquares(const std::vector<cv::Point2f>& pts);
    FitResult fitRansacThenLS(const std::vector<cv::Point2f>& pts);

    std::vector<cv::Point2f> lastPts;
};
