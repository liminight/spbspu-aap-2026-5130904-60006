#include <iostream>
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include "../common/shape.hpp"
#include "../common/rectangle.hpp"
#include "../common/ellipse.hpp"
#include "../common/triangle.hpp"

namespace sherbakov
{
  const double half = 2.0;
  const double rect_w = 4.0;
  const double rect_h = 2.0;
  const double ellipse_rx = 3.0;
  const double ellipse_ry = 1.5;
  const double ellipse_x = 5.0;
  const double ellipse_y = 5.0;
  const double tri_bx = 4.0;
  const double tri_cy = 3.0;
  const double zero = 0.0;
  const int err_code = 1;

  rectangle_t getOverallFrameRect(Shape** shapes, size_t count)
  {
    rectangle_t overall = shapes[0]->getFrameRect();
    for (size_t i = 1; i < count; ++i)
    {
      const rectangle_t r = shapes[i]->getFrameRect();
      const double min_x = std::min(overall.pos.x - overall.width / half, r.pos.x - r.width / half);
      const double max_x = std::max(overall.pos.x + overall.width / half, r.pos.x + r.width / half);
      const double min_y = std::min(overall.pos.y - overall.height / half, r.pos.y - r.height / half);
      const double max_y = std::max(overall.pos.y + overall.height / half, r.pos.y + r.height / half);

      overall.width = max_x - min_x;
      overall.height = max_y - min_y;
      overall.pos = point_t{(min_x + max_x) / half, (min_y + max_y) / half};
    }
    return overall;
  }

  void scaleShapes(Shape** shapes, size_t count, const point_t& pivot, double k)
  {
    for (size_t i = 0; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      point_t new_center;
      new_center.x = pivot.x + (rect.pos.x - pivot.x) * k;
      new_center.y = pivot.y + (rect.pos.y - pivot.y) * k;
      shapes[i]->move(new_center);
      shapes[i]->scale(k);
    }
  }

  void printShapesInfo(Shape** shapes, size_t count)
  {
    double total_area = 0;
    for (size_t i = 0; i < count; ++i)
    {
      const rectangle_t rect = shapes[i]->getFrameRect();
      std::cout << "Shape " << i + 1 << ":" << std::endl
                << "Area: " << shapes[i]->getArea() << std::endl
                << "Bounding Box: width = " << rect.width << ",height = " << rect.height << ",center = (" << rect.pos.x
                << ", " << rect.pos.y << ")" << std::endl;
      total_area += shapes[i]->getArea();
    }
    std::cout << "Total area: " << total_area << std::endl;

    const rectangle_t overall = getOverallFrameRect(shapes, count);
    std::cout << "Overall Bounding Box:" << std::endl
              << "Width: " << overall.width << std::endl
              << "Height: " << overall.height << std::endl
              << "Center: (" << overall.pos.x << ", " << overall.pos.y << ")" << std::endl
              << std::endl;
  }
}

int main()
{
  using namespace sherbakov;
  const size_t count = 3;
  Shape* shapes[count] = {nullptr};

  try
  {
    shapes[0] = new Rectangle(rect_w, rect_h, point_t{zero, zero});
    shapes[1] = new Ellipse(ellipse_rx, ellipse_ry, point_t{ellipse_x, ellipse_y});
    shapes[2] = new Triangle(point_t{zero, zero}, point_t{tri_bx, zero}, point_t{zero, tri_cy});
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error creating shapes: " << e.what() << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return err_code;
  }

  std::cout << "Before scaling:" << std::endl;
  printShapesInfo(shapes, count);

  point_t pivot;
  double k = 0.0;
  std::cout << "Enter pivot point (x y) and scale factor (k > 0): ";

  if (!(std::cin >> pivot.x >> pivot.y >> k))
  {
    std::cerr << "Error: Invalid input format." << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return err_code;
  }

  if (k <= 0)
  {
    std::cerr << "Error: Scale factor must be positive." << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return err_code;
  }

  try
  {
    scaleShapes(shapes, count, pivot, k);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error scaling shapes: " << e.what() << std::endl;
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
    }
    return err_code;
  }

  std::cout << "After scaling:" << std::endl;
  printShapesInfo(shapes, count);

  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }

  return 0;
}
