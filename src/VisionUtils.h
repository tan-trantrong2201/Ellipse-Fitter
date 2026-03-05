#pragma once

#include <opencv2/opencv.hpp>
#include <vector>

std::vector<std::vector<cv::Point>>
findBlobs(const cv::Mat& gray, int minArea, int maxArea);

std::vector<cv::Point2f>
blobCentroids(const std::vector<std::vector<cv::Point>>& blobs);
