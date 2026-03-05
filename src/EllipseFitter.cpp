#include "EllipseFitter.h"
#include "RansacEllipse.h"
#include "VisionUtils.h"

#include <fstream>
#include <nlohmann/json.hpp> 

EllipseFitter::EllipseFitter()
{
}

FitResult EllipseFitter::process(const cv::Mat& img)
{
    FitResult out;

    cv::Mat gray;
    if (img.channels() > 1)
        cv::cvtColor(img, gray, cv::COLOR_BGR2GRAY);
    else
        gray = img.clone();

    auto blobs = findBlobs(gray, 5, 20000);
    out.blobCount = (int)blobs.size();

    auto centers = blobCentroids(blobs);
    lastPts = centers;

    if (centers.size() < 6)
        return out; // need >5 pts

    auto ls = fitLeastSquares(centers);
    auto ransac = fitRansacThenLS(centers);

    out = ransac; // prefer robust
    out.rmseLS = ls.rmseLS;
    out.rmseRANSAC = ransac.rmseRANSAC;
    out.blobCount = (int)centers.size();

    return out;
}


FitResult EllipseFitter::fitLeastSquares(const std::vector<cv::Point2f>& pts)
{
    FitResult r;
    if (pts.size() < 6)
        return r;

    cv::RotatedRect rr = cv::fitEllipse(pts);

    r.cx = rr.center.x;
    r.cy = rr.center.y;
    r.major = std::max(rr.size.width, rr.size.height) / 2.0;
    r.minor = std::min(rr.size.width, rr.size.height) / 2.0;
    r.angle = rr.angle;

    
    double sum = 0;

    for (auto& p : pts)
    {
        
        double t = atan2(p.y - r.cy, p.x - r.cx);
        double ex = r.cx + cos(r.angle * M_PI / 180.0) * r.major * cos(t) - sin(r.angle * M_PI / 180.0) * r.minor * sin(t);
        double ey = r.cy + sin(r.angle * M_PI / 180.0) * r.major * cos(t) + cos(r.angle * M_PI / 180.0) * r.minor * sin(t);
        double d = hypot(p.x - ex, p.y - ey);
        sum += d * d;
    }
    r.rmseLS = sqrt(sum / pts.size());
    r.valid = true;
    return r;
}

FitResult EllipseFitter::fitRansacThenLS(const std::vector<cv::Point2f>& pts)
{
    FitResult r;
    if (pts.size() < 6)
        return r;

    
    std::vector<int> inliers;
    auto model = RansacEllipse::ransacFit(pts, inliers, 1000, 5.0);

    if (inliers.empty())
    {
       
        return fitLeastSquares(pts);
    }

    std::vector<cv::Point2f> inPts;
    for (int idx : inliers)
        inPts.push_back(pts[idx]);

    
    auto refined = fitLeastSquares(inPts);

    
    double sum = 0;

    for (auto& p : pts)
    {
        double t = atan2(p.y - refined.cy, p.x - refined.cx);
        double ex = refined.cx + cos(refined.angle * M_PI / 180.0) * refined.major * cos(t) - sin(refined.angle * M_PI / 180.0) * refined.minor * sin(t);
        double ey = refined.cy + sin(refined.angle * M_PI / 180.0) * refined.major * cos(t) + cos(refined.angle * M_PI / 180.0) * refined.minor * sin(t);
        double d = hypot(p.x - ex, p.y - ey);
        sum += d * d;
    }

    refined.rmseRANSAC = sqrt(sum / pts.size());
    refined.blobCount = (int)pts.size();

    return refined;
}

void EllipseFitter::drawResult(cv::Mat& img, const FitResult& res)
{
    if (!res.valid)
        return;

    
    cv::Scalar color(0, 0, 255);
    cv::Size axes((int)round(res.major), (int)round(res.minor));

    cv::ellipse(
        img,
        cv::Point((int)round(res.cx), (int)round(res.cy)),
        axes,
        res.angle,
        0,
        360,
        color,
        2
    );

    
    cv::Point2f center(res.cx, res.cy);
    double a = res.major, b = res.minor;
    double theta = res.angle * M_PI / 180.0;

    cv::Point2f p1(center.x + cos(theta) * a, center.y + sin(theta) * a);
    cv::Point2f p2(center.x - cos(theta) * a, center.y - sin(theta) * a);

    cv::line(img, p1, p2, cv::Scalar(255, 0, 0), 1);
}

void EllipseFitter::exportCSV(const std::string& file)
{
    std::ofstream ofs(file);
    ofs << "cx,cy,major,minor,angle,rmseLS,rmseRANSAC,blobCount\n";
    
    ofs.close();
}

void EllipseFitter::saveJSON(const std::string& file)
{
    std::ofstream ofs(file);
    ofs << "{}";
    ofs.close();
}
