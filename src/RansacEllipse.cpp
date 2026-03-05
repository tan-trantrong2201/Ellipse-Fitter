#include "RansacEllipse.h"

#include <random>
#include <limits>

using namespace RansacEllipse;

Model RansacEllipse::ransacFit(const std::vector<cv::Point2f>& pts, std::vector<int>& out_inliers, int maxIter, double thresh)
{
    Model best;
    best.inliers.clear();

    if (pts.size() < 6)
        return best;

    std::mt19937 rng((unsigned)std::random_device{}());
    std::uniform_int_distribution<int> dist(0, (int)pts.size() - 1);

    int bestCount = 0;

    for (int it = 0; it < maxIter; ++it)
    {
        std::set<int> s;
        while (s.size() < 6)
            s.insert(dist(rng));

        std::vector<cv::Point2f> sample;
        for (int idx : s)
            sample.push_back(pts[idx]);

        try
        {
            cv::RotatedRect r = cv::fitEllipse(sample);

            std::vector<int> inliers;
            for (size_t i = 0; i < pts.size(); ++i)
            {
                const auto& p = pts[i];

                double t = atan2(p.y - r.center.y, p.x - r.center.x);

                double ex =
                    r.center.x +
                    cos(r.angle * M_PI / 180.0) *
                        (std::max(r.size.width, r.size.height) / 2.0) * cos(t) -
                    sin(r.angle * M_PI / 180.0) *
                        (std::min(r.size.width, r.size.height) / 2.0) * sin(t);

                double ey =
                    r.center.y +
                    sin(r.angle * M_PI / 180.0) *
                        (std::max(r.size.width, r.size.height) / 2.0) * cos(t) +
                    cos(r.angle * M_PI / 180.0) *
                        (std::min(r.size.width, r.size.height) / 2.0) * sin(t);

                double d = hypot(p.x - ex, p.y - ey);
                if (d <= thresh)
                    inliers.push_back((int)i);
            }

            if ((int)inliers.size() > bestCount)
            {
                bestCount = (int)inliers.size();
                best.rect = r;
                best.inliers = inliers;
            }
        }
        catch (...)
        {
            continue;
        }
    }

    out_inliers = best.inliers;
    return best;
}
