#include "stats/descriptive.hpp"

#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace ndt::stats {

namespace {
constexpr double kNaN = std::numeric_limits<double>::quiet_NaN();
}

const Vec& default_probs() {
    static const Vec probs = {0.01, 0.05, 0.10, 0.25, 0.50, 0.75, 0.90, 0.95, 0.99};
    return probs;
}

double mean(const Vec& x) {
    if (x.empty()) return kNaN;
    double s = 0.0;
    for (double v : x) s += v;
    return s / static_cast<double>(x.size());
}

namespace {
double sum_sq_dev(const Vec& x, double m) {
    double s = 0.0;
    for (double v : x) s += (v - m) * (v - m);
    return s;
}
}  // namespace

double var_sample(const Vec& x) {
    if (x.size() < 2) return kNaN;
    return sum_sq_dev(x, mean(x)) / static_cast<double>(x.size() - 1);
}

double var_mle(const Vec& x) {
    if (x.empty()) return kNaN;
    return sum_sq_dev(x, mean(x)) / static_cast<double>(x.size());
}

double skewness(const Vec& x) {
    if (x.size() < 3) return kNaN;
    const double m = mean(x);
    double m2 = 0.0, m3 = 0.0;
    for (double v : x) {
        const double d = v - m;
        m2 += d * d;
        m3 += d * d * d;
    }
    const double n = static_cast<double>(x.size());
    m2 /= n;
    m3 /= n;
    return m2 > 0.0 ? m3 / std::pow(m2, 1.5) : kNaN;
}

double quantile_sorted(const Vec& s, double p) {
    if (s.empty()) return kNaN;
    if (s.size() == 1) return s.front();
    const double h = (static_cast<double>(s.size()) - 1.0) * p;
    const auto lo = static_cast<std::size_t>(std::floor(h));
    if (lo + 1 >= s.size()) return s.back();
    return s[lo] + (h - static_cast<double>(lo)) * (s[lo + 1] - s[lo]);
}

Summary summarize(Vec x, const Vec& probs) {
    Summary out;
    out.n = x.size();
    out.probs = probs;
    if (x.empty()) {
        out.mean = out.median = out.var = out.sd = out.min = out.max = out.skewness = kNaN;
        out.quantiles.assign(probs.size(), kNaN);
        return out;
    }
    std::sort(x.begin(), x.end());
    out.mean = mean(x);
    out.median = quantile_sorted(x, 0.5);
    out.var = var_sample(x);
    out.sd = std::sqrt(out.var);
    out.min = x.front();
    out.max = x.back();
    out.skewness = skewness(x);
    for (double p : probs) out.quantiles.push_back(quantile_sorted(x, p));
    return out;
}

BoxStats box_stats(Vec x) {
    BoxStats b;
    if (x.empty()) return b;
    std::sort(x.begin(), x.end());
    b.q1 = quantile_sorted(x, 0.25);
    b.med = quantile_sorted(x, 0.5);
    b.q3 = quantile_sorted(x, 0.75);
    b.mean = mean(x);
    const double iqr = b.q3 - b.q1;
    const double lo_fence = b.q1 - 1.5 * iqr;
    const double hi_fence = b.q3 + 1.5 * iqr;
    b.whislo = b.q1;
    b.whishi = b.q3;
    for (double v : x) {
        if (v >= lo_fence) {
            b.whislo = v;
            break;
        }
    }
    for (auto it = x.rbegin(); it != x.rend(); ++it) {
        if (*it <= hi_fence) {
            b.whishi = *it;
            break;
        }
    }
    for (double v : x)
        if (v < lo_fence || v > hi_fence) b.fliers.push_back(v);
    return b;
}

double Histogram::density(std::size_t i) const {
    const double width = edges[i + 1] - edges[i];
    return (n == 0 || width <= 0.0) ? 0.0 : static_cast<double>(counts[i]) / (static_cast<double>(n) * width);
}

Histogram histogram_with_edges(const Vec& x, const Vec& edges) {
    if (edges.size() < 2) throw std::invalid_argument("histograma precisa de >= 2 bordas");
    Histogram h;
    h.edges = edges;
    h.counts.assign(edges.size() - 1, 0);
    for (double v : x) {
        if (v < edges.front() || v > edges.back()) continue;
        auto it = std::upper_bound(edges.begin(), edges.end(), v);
        std::size_t idx = static_cast<std::size_t>(it - edges.begin());
        idx = (idx == 0) ? 0 : idx - 1;
        if (idx >= h.counts.size()) idx = h.counts.size() - 1;  // v == última borda
        ++h.counts[idx];
        ++h.n;
    }
    return h;
}

Histogram histogram_fd(const Vec& x, bool integer_bins, std::size_t max_bins) {
    if (x.empty()) throw std::invalid_argument("histograma de vetor vazio");
    Vec s = x;
    std::sort(s.begin(), s.end());
    const double lo = s.front();
    const double hi = s.back();
    const double n = static_cast<double>(s.size());
    const double iqr = quantile_sorted(s, 0.75) - quantile_sorted(s, 0.25);
    double width = 2.0 * iqr * std::pow(n, -1.0 / 3.0);
    const double range = hi - lo;
    if (!(width > 0.0)) width = range > 0.0 ? range / std::sqrt(n) : 1.0;
    if (range / width > static_cast<double>(max_bins)) width = range / static_cast<double>(max_bins);

    Vec edges;
    if (integer_bins) {
        width = std::max(1.0, std::round(width));
        double e = std::floor(lo) - 0.5;
        edges.push_back(e);
        while (e < hi) {
            e += width;
            edges.push_back(e);
        }
    } else {
        const std::size_t bins = std::max<std::size_t>(1, static_cast<std::size_t>(std::ceil(range / width)));
        const double step = range > 0.0 ? range / static_cast<double>(bins) : 1.0;
        for (std::size_t i = 0; i <= bins; ++i) edges.push_back(lo + step * static_cast<double>(i));
        if (range <= 0.0) edges = {lo - 0.5, lo + 0.5};
    }
    return histogram_with_edges(x, edges);
}

double ks_statistic(Vec x, const dist::ContinuousDist& d) {
    if (x.empty()) return kNaN;
    std::sort(x.begin(), x.end());
    const double n = static_cast<double>(x.size());
    double dmax = 0.0;
    for (std::size_t i = 0; i < x.size(); ++i) {
        const double f = d.cdf(x[i]);
        const double up = static_cast<double>(i + 1) / n - f;
        const double down = f - static_cast<double>(i) / n;
        dmax = std::max({dmax, up, down});
    }
    return dmax;
}

}  // namespace ndt::stats
