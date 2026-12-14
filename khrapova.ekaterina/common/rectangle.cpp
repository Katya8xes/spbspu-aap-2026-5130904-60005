#include "shapes/rectangle.hpp"

#include <stdexcept>

khrapova::Rectangle::Rectangle(const point_t& pos, double width, double height):
  rect_{pos, width, height}
{
  if (width <= min_length_v || height <= min_length_v)
  {
    throw std::invalid_argument("Invalid size");
  }
}

double khrapova::Rectangle::getArea() const
{
  return rect_.width * rect_.height;
}

khrapova::rectangle_t khrapova::Rectangle::getFrameRect() const
{
  return rect_;
}

void khrapova::Rectangle::move(const point_t& new_pos)
{
  rect_.pos = new_pos;
}

void khrapova::Rectangle::move(double dx, double dy)
{
  rect_.pos.x += dx;
  rect_.pos.y += dy;
}

void khrapova::Rectangle::scale(double coefficient)
{
  if (coefficient <= min_scale_multiplier_v)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  rect_.width *= coefficient;
  rect_.height *= coefficient;
}

khrapova::Shape* khrapova::Rectangle::clone() const
{
  return new Rectangle(*this);
}
