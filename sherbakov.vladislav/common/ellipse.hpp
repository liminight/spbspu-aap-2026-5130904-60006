#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "shape.hpp"

namespace sherbakov
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(double rx, double ry, const point_t& center);
    double getArea() const noexcept override;
    rectangle_t getFrameRect() const noexcept override;
    void move(const point_t& p) noexcept override;
    void move(double dx, double dy) noexcept override;
    void scale(double k) override;
    Shape* clone() const override;
  private:
    double rx_;
    double ry_;
    point_t center_;
  };
}

#endif
