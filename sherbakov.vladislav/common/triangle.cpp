#include "triangle.hpp"
#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace sherbakov
{
  const double center_divisor = 3.0;
  const double area_divisor = 2.0;
  const double half = 2.0;

  Triangle::Triangle(const point_t& a, const point_t& b, const point_t& c):
    a_(a),
    b_(b),
    c_(c)
  {}

  point_t Triangle::getCenter() const noexcept
  {
    return {(a_.x + b_.x + c_.x) / center_divisor, (a_.y + b_.y + c_.y) / center_divisor};
  }

  double Triangle::getArea() const noexcept
  {
    return std::abs((a_.x * (b_.y - c_.y) + b_.x * (c_.y - a_.y) + c_.x * (a_.y - b_.y)) / area_divisor);
  }

  rectangle_t Triangle::getFrameRect() const noexcept
  {
    const double min_x = std::min({a_.x, b_.x, c_.x});
    const double max_x = std::max({a_.x, b_.x, c_.x});
    const double min_y = std::min({a_.y, b_.y, c_.y});
    const double max_y = std::max({a_.y, b_.y, c_.y});

    return {max_x - min_x, max_y - min_y, {(min_x + max_x) / half, (min_y + max_y) / half}};
  }

  void Triangle::move(const point_t& p) noexcept
  {
    const point_t center = getCenter();
    move(p.x - center.x, p.y - center.y);
  }

  void Triangle::move(double dx, double dy) noexcept
  {
    a_.x += dx;
    a_.y += dy;
    b_.x += dx;
    b_.y += dy;
    c_.x += dx;
    c_.y += dy;
  }

  void Triangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t center = getCenter();

    a_.x = center.x + (a_.x - center.x) * k;
    a_.y = center.y + (a_.y - center.y) * k;

    b_.x = center.x + (b_.x - center.x) * k;
    b_.y = center.y + (b_.y - center.y) * k;

    c_.x = center.x + (c_.x - center.x) * k;
    c_.y = center.y + (c_.y - center.y) * k;
  }

  Shape* Triangle::clone() const
  {
    return new Triangle(*this);
  }
}
