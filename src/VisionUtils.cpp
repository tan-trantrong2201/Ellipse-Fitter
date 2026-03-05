#include "VisionUtils.h"

std::vector<std::vector<cv::Point>>
findBlobs(const cv::Mat& gray, int minArea, int maxArea)
{
    cv::Mat bw;
    if (gray.channels() > 1)
        cv::cvtColor(gray, bw, cv::COLOR_BGR2GRAY);
    else
        bw = gray.clone();

    cv::Mat thr;
    cv::threshold(bw, thr, 0, 255, cv::THRESH_BINARY | cv::THRESH_OTSU);

    cv::Mat labeled;
    thr.convertTo(labeled, CV_32S);

    int rows = labeled.rows;
    int cols = labeled.cols;

    std::vector<std::vector<cv::Point>> blobs;

    // FloodFill-based labeling
    cv::Mat tmp = labeled.clone();
    int label = 2; // reserve 0 and 1

    for (int y = 0; y < rows; ++y)
    {
        for (int x = 0; x < cols; ++x)
        {
            int v = tmp.at<int>(y, x);
            if (v != 0 && v != 1)
                continue;

            cv::Rect rect;
            cv::floodFill(tmp, cv::Point(x, y), label, &rect, 0, 0, 4);

            std::vector<cv::Point> blob;
            for (int i = rect.y; i < rect.y + rect.height; ++i)
            {
                for (int j = rect.x; j < rect.x + rect.width; ++j)
                {
                    if (tmp.at<int>(i, j) == label)
                        blob.emplace_back(j, i);
                }
            }

            if (static_cast<int>(blob.size()) >= minArea &&
                static_cast<int>(blob.size()) <= maxArea)
            {
                blobs.push_back(blob);
            }

            label++;
        }
    }

    return blobs;
}

std::vector<cv::Point2f>
blobCentroids(const std::vector<std::vector<cv::Point>>& blobs)
{
    std::vector<cv::Point2f> centers;

    for (const auto& b : blobs)
    {
        cv::Moments m = cv::moments(b);
        if (m.m00 != 0)
        {
            centers.emplace_back(static_cast<float>(m.m10 / m.m00), static_cast<float>(m.m01 / m.m00));
        }
    }

    return centers;
}
