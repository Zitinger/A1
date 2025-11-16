#include <iostream>
#include <random>
#include <iomanip>

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  double x1, y1, r1;
  double x2, y2, r2;
  double x3, y3, r3;

  std::cin >> x1 >> y1 >> r1;
  std::cin >> x2 >> y2 >> r2;
  std::cin >> x3 >> y3 >> r3;

  double left = x1 - r1;
  if (x2 - r2 > left) {
    left = x2 - r2;
  }
  if (x3 - r3 > left) {
    left = x3 - r3;
  }

  double right = x1 + r1;
  if (x2 + r2 < right) {
    right = x2 + r2;
  }
  if (x3 + r3 < right) {
    right = x3 + r3;
  }

  double bottom = y1 - r1;
  if (y2 - r2 > bottom) {
    bottom = y2 - r2;
  }
  if (y3 - r3 > bottom) {
    bottom = y3 - r3;
  }

  double top = y1 + r1;
  if (y2 + r2 < top) {
    top = y2 + r2;
  }
  if (y3 + r3 < top) {
    top = y3 + r3;
  }

  if (left >= right || bottom >= top) {
    std::cout << std::fixed << std::setprecision(10) << 0.0;
    return 0;
  }

  double width = right - left;
  double height = top - bottom;
  double rectArea = width * height;

  int points = 500000;

  std::mt19937 rng(123456789);
  std::uniform_real_distribution<double> dist(0.0, 1.0);

  int inside = 0;

  double r1sq = r1 * r1;
  double r2sq = r2 * r2;
  double r3sq = r3 * r3;

  for (int i = 0; i < points; ++i) {
    double ux = dist(rng);
    double uy = dist(rng);

    double x = left + ux * width;
    double y = bottom + uy * height;

    double dx1 = x - x1;
    double dy1 = y - y1;
    double d1 = dx1 * dx1 + dy1 * dy1;
    if (d1 > r1sq) {
      continue;
    }

    double dx2 = x - x2;
    double dy2 = y - y2;
    double d2 = dx2 * dx2 + dy2 * dy2;
    if (d2 > r2sq) {
      continue;
    }

    double dx3 = x - x3;
    double dy3 = y - y3;
    double d3 = dx3 * dx3 + dy3 * dy3;
    if (d3 > r3sq) {
      continue;
    }

    ++inside;
  }

  double S = rectArea * inside / points;

  std::cout << std::fixed << std::setprecision(10) << S;

  return 0;
}
