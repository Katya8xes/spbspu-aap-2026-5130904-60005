#include "shapes/composite-shape.hpp"

#include <stdexcept>
#include <utility>

#include "shapes/shape-utils.hpp"

namespace
{
  constexpr size_t initial_capacity = 4;
  constexpr size_t growth_factor = 2;
}

khrapova::CompositeShape::CompositeShape():
  shapes_(nullptr),
  size_(0),
  capacity_(0)
{
}

khrapova::CompositeShape::CompositeShape(const CompositeShape& other):
  shapes_(other.size_ == 0 ? nullptr : new Shape*[other.size_]),
  size_(0),
  capacity_(other.size_)
{
  try
  {
    for (; size_ < other.size_; ++size_)
    {
      shapes_[size_] = other.shapes_[size_]->clone();
    }
  }
  catch (...)
  {
    destroy(shapes_, size_);
    throw;
  }
}

khrapova::CompositeShape::CompositeShape(CompositeShape&& other) noexcept:
  shapes_(other.shapes_),
  size_(other.size_),
  capacity_(other.capacity_)
{
  other.shapes_ = nullptr;
  other.size_ = 0;
  other.capacity_ = 0;
}

khrapova::CompositeShape& khrapova::CompositeShape::operator=(const CompositeShape& other)
{
  CompositeShape temp(other);
  swap(temp);
  return *this;
}

khrapova::CompositeShape& khrapova::CompositeShape::operator=(CompositeShape&& other) noexcept
{
  CompositeShape temp(std::move(other));
  swap(temp);
  return *this;
}

khrapova::CompositeShape::~CompositeShape()
{
  destroy(shapes_, size_);
}

double khrapova::CompositeShape::getArea() const
{
  return getTotalArea(shapes_, size_);
}

khrapova::rectangle_t khrapova::CompositeShape::getFrameRect() const
{
  return getBoundingFrame(shapes_, size_);
}

void khrapova::CompositeShape::move(const point_t& new_pos)
{
  const point_t center = getFrameRect().pos;
  move(new_pos.x - center.x, new_pos.y - center.y);
}

void khrapova::CompositeShape::move(double dx, double dy)
{
  for (size_t i = 0; i < size_; ++i)
  {
    shapes_[i]->move(dx, dy);
  }
}

void khrapova::CompositeShape::scale(double coefficient)
{
  if (coefficient <= min_scale_multiplier_v)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  const point_t center = getFrameRect().pos;
  for (size_t i = 0; i < size_; ++i)
  {
    scaleAbout(*shapes_[i], center, coefficient);
  }
}

khrapova::Shape* khrapova::CompositeShape::clone() const
{
  return new CompositeShape(*this);
}

void khrapova::CompositeShape::preappend(const Shape& shape)
{
  add(0, shape);
}

void khrapova::CompositeShape::append(const Shape& shape)
{
  add(size_, shape);
}

void khrapova::CompositeShape::add(size_t index, const Shape& shape)
{
  if (index > size_)
  {
    throw std::out_of_range("Invalid index");
  }
  Shape* const copy = shape.clone();
  if (size_ == capacity_)
  {
    try
    {
      reserve(capacity_ == 0 ? initial_capacity : capacity_ * growth_factor);
    }
    catch (...)
    {
      delete copy;
      throw;
    }
  }
  for (size_t i = size_; i > index; --i)
  {
    shapes_[i] = shapes_[i - 1];
  }
  shapes_[index] = copy;
  ++size_;
}

khrapova::Shape& khrapova::CompositeShape::last()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

const khrapova::Shape& khrapova::CompositeShape::last() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[size_ - 1];
}

khrapova::Shape& khrapova::CompositeShape::first()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

const khrapova::Shape& khrapova::CompositeShape::first() const
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  return *shapes_[0];
}

khrapova::Shape& khrapova::CompositeShape::at(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[index];
}

const khrapova::Shape& khrapova::CompositeShape::at(size_t index) const
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  return *shapes_[index];
}

khrapova::Shape& khrapova::CompositeShape::get(size_t index) noexcept
{
  return *shapes_[index];
}

const khrapova::Shape& khrapova::CompositeShape::get(size_t index) const noexcept
{
  return *shapes_[index];
}

void khrapova::CompositeShape::remove(size_t index)
{
  if (index >= size_)
  {
    throw std::out_of_range("Invalid index");
  }
  delete shapes_[index];
  for (size_t i = index + 1; i < size_; ++i)
  {
    shapes_[i - 1] = shapes_[i];
  }
  --size_;
}

void khrapova::CompositeShape::dropFirst()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  remove(0);
}

void khrapova::CompositeShape::dropLast()
{
  if (empty())
  {
    throw std::out_of_range("Composite shape is empty");
  }
  remove(size_ - 1);
}

void khrapova::CompositeShape::clear() noexcept
{
  for (size_t i = 0; i < size_; ++i)
  {
    delete shapes_[i];
  }
  size_ = 0;
}

size_t khrapova::CompositeShape::size() const noexcept
{
  return size_;
}

bool khrapova::CompositeShape::empty() const noexcept
{
  return size_ == 0;
}

void khrapova::CompositeShape::reserve(size_t new_capacity)
{
  if (new_capacity > capacity_)
  {
    reallocate(new_capacity);
  }
}

void khrapova::CompositeShape::shrink()
{
  if (capacity_ > size_)
  {
    reallocate(size_);
  }
}

size_t khrapova::CompositeShape::capacity() const noexcept
{
  return capacity_;
}

void khrapova::CompositeShape::reallocate(size_t new_capacity)
{
  Shape** new_shapes = nullptr;
  if (new_capacity > 0)
  {
    new_shapes = new Shape*[new_capacity];
    for (size_t i = 0; i < size_; ++i)
    {
      new_shapes[i] = shapes_[i];
    }
  }
  delete[] shapes_;
  shapes_ = new_shapes;
  capacity_ = new_capacity;
}

void khrapova::CompositeShape::swap(CompositeShape& other) noexcept
{
  std::swap(shapes_, other.shapes_);
  std::swap(size_, other.size_);
  std::swap(capacity_, other.capacity_);
}

void khrapova::CompositeShape::destroy(Shape** shapes, size_t count) noexcept
{
  for (size_t i = 0; i < count; ++i)
  {
    delete shapes[i];
  }
  delete[] shapes;
}
