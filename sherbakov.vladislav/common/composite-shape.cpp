#include "composite-shape.hpp"
#include <algorithm>
#include <stdexcept>

namespace sherbakov
{
  const double half = 2.0;

  CompositeShape::CompositeShape() noexcept:
    shapes_(nullptr),
    size_(0)
  {}

  CompositeShape::CompositeShape(const CompositeShape& other):
    shapes_(nullptr),
    size_(0)
  {
    if (other.size_ == 0)
    {
      return;
    }
    shapes_ = new Shape*[other.size_]();
    try
    {
      for (std::size_t i = 0; i < other.size_; ++i)
      {
        shapes_[i] = other.shapes_[i]->clone();
        ++size_;
      }
    }
    catch (...)
    {
      clear();
      throw;
    }
  }

  CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
    shapes_(other.shapes_),
    size_(other.size_)
  {
    other.shapes_ = nullptr;
    other.size_ = 0;
  }

  CompositeShape& CompositeShape::operator=(const CompositeShape& other)
  {
    if (this != &other)
    {
      CompositeShape temp(other);
      clear();
      shapes_ = temp.shapes_;
      size_ = temp.size_;
      temp.shapes_ = nullptr;
      temp.size_ = 0;
    }
    return *this;
  }

  CompositeShape& CompositeShape::operator=(CompositeShape&& other) noexcept
  {
    if (this != &other)
    {
      clear();
      shapes_ = other.shapes_;
      size_ = other.size_;
      other.shapes_ = nullptr;
      other.size_ = 0;
    }
    return *this;
  }

  CompositeShape::~CompositeShape()
  {
    clear();
  }

  void CompositeShape::preappend(const Shape& shape)
  {
    add(0, shape);
  }

  void CompositeShape::append(const Shape& shape)
  {
    add(size_, shape);
  }

  void CompositeShape::add(std::size_t index, const Shape& shape)
  {
    if (index > size_)
    {
      throw std::out_of_range("Index out of range");
    }
    Shape** const new_shapes = new Shape*[size_ + 1]();
    try
    {
      new_shapes[index] = shape.clone();
    }
    catch (...)
    {
      delete[] new_shapes;
      throw;
    }
    for (std::size_t i = 0; i < index; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
    for (std::size_t i = index; i < size_; ++i)
    {
      new_shapes[i + 1] = shapes_[i];
    }
    delete[] shapes_;
    shapes_ = new_shapes;
    ++size_;
  }

  Shape& CompositeShape::first()
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return get(0);
  }

  const Shape& CompositeShape::first() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return get(0);
  }

  Shape& CompositeShape::last()
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return get(size_ - 1);
  }

  const Shape& CompositeShape::last() const
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    return get(size_ - 1);
  }

  Shape& CompositeShape::at(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return get(index);
  }

  const Shape& CompositeShape::at(std::size_t index) const
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    return get(index);
  }

  Shape& CompositeShape::get(std::size_t index)
  {
    return *shapes_[index];
  }

  const Shape& CompositeShape::get(std::size_t index) const
  {
    return *shapes_[index];
  }

  void CompositeShape::remove(std::size_t index)
  {
    if (index >= size_)
    {
      throw std::out_of_range("Index out of range");
    }
    delete shapes_[index];
    for (std::size_t i = index; i < size_ - 1; ++i)
    {
      shapes_[i] = shapes_[i + 1];
    }
    --size_;
    if (size_ == 0)
    {
      delete[] shapes_;
      shapes_ = nullptr;
    }
  }

  void CompositeShape::dropFirst()
  {
    remove(0);
  }

  void CompositeShape::dropLast()
  {
    if (empty())
    {
      throw std::out_of_range("Composite shape is empty");
    }
    remove(size_ - 1);
  }

  void CompositeShape::clear() noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      delete shapes_[i];
    }
    delete[] shapes_;
    shapes_ = nullptr;
    size_ = 0;
  }

  std::size_t CompositeShape::size() const noexcept
  {
    return size_;
  }

  bool CompositeShape::empty() const noexcept
  {
    return size_ == 0;
  }

  double CompositeShape::getArea() const noexcept
  {
    double total_area = 0.0;
    for (std::size_t i = 0; i < size_; ++i)
    {
      total_area += shapes_[i]->getArea();
    }
    return total_area;
  }

  rectangle_t CompositeShape::getFrameRect() const noexcept
  {
    if (empty())
    {
      return {0.0, 0.0, {0.0, 0.0}};
    }
    rectangle_t overall = shapes_[0]->getFrameRect();
    for (std::size_t i = 1; i < size_; ++i)
    {
      const rectangle_t r = shapes_[i]->getFrameRect();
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

  void CompositeShape::move(const point_t& p) noexcept
  {
    const rectangle_t rect = getFrameRect();
    move(p.x - rect.pos.x, p.y - rect.pos.y);
  }

  void CompositeShape::move(double dx, double dy) noexcept
  {
    for (std::size_t i = 0; i < size_; ++i)
    {
      shapes_[i]->move(dx, dy);
    }
  }

  void CompositeShape::scale(double k)
  {
    if (k <= 0)
    {
      throw std::invalid_argument("Scale factor must be positive");
    }
    const point_t center = getFrameRect().pos;
    for (std::size_t i = 0; i < size_; ++i)
    {
      const point_t shape_center = shapes_[i]->getFrameRect().pos;
      const double new_x = center.x + (shape_center.x - center.x) * k;
      const double new_y = center.y + (shape_center.y - center.y) * k;
      shapes_[i]->move(new_x - shape_center.x, new_y - shape_center.y);
      shapes_[i]->scale(k);
    }
  }

  Shape* CompositeShape::clone() const
  {
    return new CompositeShape(*this);
  }
}
