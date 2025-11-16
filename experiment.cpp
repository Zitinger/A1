#include <iostream>
#include <random>
#include <iomanip>
#include <cmath>

double sqr(double x) {
  return x * x;
}

bool insideAll(double x, double y,
               double x1, double y1, double r1sq,
               double x2, double y2, double r2sq,
               double x3, double y3, double r3sq) {
  double d1 = sqr(x - x1) + sqr(y - y1);
  if (d1 > r1sq) {
    return false;
  }

  double d2 = sqr(x - x2) + sqr(y - y2);
  if (d2 > r2sq) {
    return false;
  }

  double d3 = sqr(x - x3) + sqr(y - y3);
  if (d3 > r3sq) {
    return false;
  }

  return true;
}

double estimateArea(double xmin, double xmax,
                    double ymin, double ymax,
                    int samples,
                    std::mt19937 &rng,
                    double x1, double y1, double r1sq,
                    double x2, double y2, double r2sq,
                    double x3, double y3, double r3sq) {
  std::uniform_real_distribution<double> dist(0.0, 1.0);

  double width = xmax - xmin;
  double height = ymax - ymin;
  double rectArea = width * height;

  int inside = 0;

  for (int i = 0; i < samples; ++i) {
    double ux = dist(rng);
    double uy = dist(rng);

    double x = xmin + ux * width;
    double y = ymin + uy * height;

    if (insideAll(x, y, x1, y1, r1sq, x2, y2, r2sq, x3, y3, r3sq)) {
      ++inside;
    }
  }

  return rectArea * inside / samples;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  double x1 = 1.0;
  double y1 = 1.0;
  double r1 = 1.0;

  double x2 = 1.5;
  double y2 = 2.0;
  double r2 = std::sqrt(5.0) / 2.0;

  double x3 = 2.0;
  double y3 = 1.5;
  double r3 = std::sqrt(5.0) / 2.0;

  double r1sq = r1 * r1;
  double r2sq = r2 * r2;
  double r3sq = r3 * r3;

  double pi = std::acos(-1.0);
  double S_exact = 0.25 * pi + 1.25 * std::asin(0.8) - 1.0;

  double wide_xmin = x1 - r1;
  if (x2 - r2 < wide_xmin) {
    wide_xmin = x2 - r2;
  }
  if (x3 - r3 < wide_xmin) {
    wide_xmin = x3 - r3;
  }

  double wide_xmax = x1 + r1;
  if (x2 + r2 > wide_xmax) {
    wide_xmax = x2 + r2;
  }
  if (x3 + r3 > wide_xmax) {
    wide_xmax = x3 + r3;
  }

  double wide_ymin = y1 - r1;
  if (y2 - r2 < wide_ymin) {
    wide_ymin = y2 - r2;
  }
  if (y3 - r3 < wide_ymin) {
    wide_ymin = y3 - r3;
  }

  double wide_ymax = y1 + r1;
  if (y2 + r2 > wide_ymax) {
    wide_ymax = y2 + r2;
  }
  if (y3 + r3 > wide_ymax) {
    wide_ymax = y3 + r3;
  }

  double narrow_xmin = x1 - r1;
  if (x2 - r2 > narrow_xmin) {
    narrow_xmin = x2 - r2;
  }
  if (x3 - r3 > narrow_xmin) {
    narrow_xmin = x3 - r3;
  }

  double narrow_xmax = x1 + r1;
  if (x2 + r2 < narrow_xmax) {
    narrow_xmax = x2 + r2;
  }
  if (x3 + r3 < narrow_xmax) {
    narrow_xmax = x3 + r3;
  }

  double narrow_ymin = y1 - r1;
  if (y2 - r2 > narrow_ymin) {
    narrow_ymin = y2 - r2;
  }
  if (y3 - r3 > narrow_ymin) {
    narrow_ymin = y3 - r3;
  }

  double narrow_ymax = y1 + r1;
  if (y2 + r2 < narrow_ymax) {
    narrow_ymax = y2 + r2;
  }
  if (y3 + r3 < narrow_ymax) {
    narrow_ymax = y3 + r3;
  }

  std::mt19937 rng(123456789);

  int trials = 20;

  std::cout << "N;"
      << "S_wide;"
      << "rel_error_wide;"
      << "S_narrow;"
      << "rel_error_narrow\n";

  for (int N = 100; N <= 100000; N += 500) {
    double sumWide = 0.0;
    double sumNarrow = 0.0;

    for (int t = 0; t < trials; ++t) {
      double Sw = estimateArea(
        wide_xmin, wide_xmax,
        wide_ymin, wide_ymax,
        N, rng,
        x1, y1, r1sq,
        x2, y2, r2sq,
        x3, y3, r3sq
      );

      double Sn = estimateArea(
        narrow_xmin, narrow_xmax,
        narrow_ymin, narrow_ymax,
        N, rng,
        x1, y1, r1sq,
        x2, y2, r2sq,
        x3, y3, r3sq
      );

      sumWide += Sw;
      sumNarrow += Sn;
    }

    double avgWide = sumWide / trials;
    double avgNarrow = sumNarrow / trials;

    double errWide = std::fabs(avgWide - S_exact) / S_exact;
    double errNarrow = std::fabs(avgNarrow - S_exact) / S_exact;

    std::cout << N << ";"
        << std::setprecision(10) << std::fixed << avgWide << ";"
        << errWide << ";"
        << avgNarrow << ";"
        << errNarrow << "\n";
  }

  return 0;
}
