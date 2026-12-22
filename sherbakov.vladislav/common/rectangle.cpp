#include "rectangle.hpp"
#include <stdexcept>

namespace sherbakov
{
  Rectangle::Rectangle(double width, double height, const point_t& center):
    width_(width),
    height_(height),
    center_(center)
  {
    if (width <= 0 || height <= 0)
    {
      throw std::invalid_argument("Rectangle dimensions must be positive");
    }
  }

  double Rectangle::getArea() const noexcept
  {
    return width_ * height_;
  }

  rectangle_t Rectangle::getFrameRect() const noexcept
  {
    return {width_, height_, center_};
  }

  void Rectangle::move(const point_t& p) noexcept
  {
    center_ = p;
  }

  void Rectangle::move(double dx, double dy) noexcept
  {
    center_.x += dx;
    center_.y += dy;
  }

  void Rectangle::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    width_ *= k;
    height_ *= k;
  }

  Shape* Rectangle::clone() const
  {
    return new Rectangle(*this);
  }
}
