#include <iostream>
#include <stdexcept>
#include "../common/composite-shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/triangle.hpp"

namespace sherbakov
{
  const double rect_w = 4.0;
  const double rect_h = 2.0;
  const double ellipse_rx = 3.0;
  const double ellipse_ry = 1.5;
  const double ellipse_x = 5.0;
  const double ellipse_y = 5.0;
  const double tri_bx = 4.0;
  const double tri_cy = 3.0;
  const double zero = 0.0;
  const double err_code = 1.0;

  void print(const CompositeShape& c)
  {
    for (std::size_t i = 0; i < c.size(); ++i)
    {
      const Shape& s = c.at(i);
      const rectangle_t r = s.getFrameRect();
      std::cout << "shape " << i + 1 << ": area=" << s.getArea() << " width=" << r.width << " height=" << r.height
                << " center=(" << r.pos.x << ", " << r.pos.y << ")\n";
    }
    const rectangle_t r = c.getFrameRect();
    std::cout << "total area=" << c.getArea() << "\n";
    std::cout << "overall: width=" << r.width << " height=" << r.height << " center=(" << r.pos.x << ", " << r.pos.y
              << ")\n";
  }

  void scaleAll(CompositeShape& c, const point_t& pivot, double k)
  {
    for (std::size_t i = 0; i < c.size(); ++i)
    {
      Shape& s = c.at(i);
      const rectangle_t r = s.getFrameRect();
      const double new_x = pivot.x + (r.pos.x - pivot.x) * k;
      const double new_y = pivot.y + (r.pos.y - pivot.y) * k;
      s.move(new_x - r.pos.x, new_y - r.pos.y);
      s.scale(k);
    }
  }
}

int main()
{
  using namespace sherbakov;
  CompositeShape composite;
  try
  {
    composite.append(Rectangle(rect_w, rect_h, point_t{zero, zero}));
    composite.preappend(Ellipse(ellipse_rx, ellipse_ry, point_t{ellipse_x, ellipse_y}));
    composite.append(Triangle(point_t{zero, zero}, point_t{tri_bx, zero}, point_t{zero, tri_cy}));
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error: " << e.what() << "\n";
    return err_code;
  }

  std::cout << "before:\n";
  print(composite);

  point_t pivot;
  double k = 0.0;
  std::cout << "enter pivot and k: ";
  if (!(std::cin >> pivot.x >> pivot.y >> k))
  {
    std::cerr << "bad input\n";
    return err_code;
  }
  if (k <= 0)
  {
    std::cerr << "k must be positive\n";
    return err_code;
  }

  scaleAll(composite, pivot, k);

  std::cout << "after:\n";
  print(composite);

  return 0;
}
