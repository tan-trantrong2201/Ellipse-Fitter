#pragma once

#include <vector>
#include <opencv2/opencv.hpp>

namespace RansacEllipse
{
    cv::RotatedRect ransacModel(
        const std::vector<cv::Point2f>& pts,
        std::vector<int>& out_inliers,
        int maxIter = 500,
        double thresh = 5.0
    );

    struct Model
    {
        cv::RotatedRect rect;
        std::vector<int> inliers;
    };

    Model ransacFit(
        const std::vector<cv::Point2f>& pts,
        std::vector<int>& out_inliers,
        int maxIter = 500,
        double thresh = 5.0
    );
}
