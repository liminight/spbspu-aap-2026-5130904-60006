#include "ellipse.hpp"
#include <cmath>
#include <stdexcept>

namespace sherbakov
{
  const double two = 2.0;
  const double neg_one = -1.0;

  Ellipse::Ellipse(double rx, double ry, const point_t& center):
    rx_(rx),
    ry_(ry),
    center_(center)
  {
    if (rx <= 0 || ry <= 0)
    {
      throw std::invalid_argument("Ellipse radii must be positive");
    }
  }

  double Ellipse::getArea() const noexcept
  {
    const double pi = std::acos(neg_one);
    return pi * rx_ * ry_;
  }

  rectangle_t Ellipse::getFrameRect() const noexcept
  {
    return {two * rx_, two * ry_, center_};
  }

  void Ellipse::move(const point_t& p) noexcept
  {
    center_ = p;
  }

  void Ellipse::move(double dx, double dy) noexcept
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Ellipse::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    rx_ *= k;
    ry_ *= k;
  }

  Shape* Ellipse::clone() const
  {
    return new Ellipse(*this);
  }
}
