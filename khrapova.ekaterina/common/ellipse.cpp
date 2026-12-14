#include "shapes/ellipse.hpp"

#include <stdexcept>

khrapova::Ellipse::Ellipse(const point_t& center, double rx, double ry):
  center_(center),
  rx_(rx),
  ry_(ry)
{
  if (rx <= min_length_v || ry <= min_length_v)
  {
    throw std::invalid_argument("Invalid radius");
  }
}

double khrapova::Ellipse::getArea() const
{
  return pi * rx_ * ry_;
}

khrapova::rectangle_t khrapova::Ellipse::getFrameRect() const
{
  return {center_, rx_ * diameter_multiplier, ry_ * diameter_multiplier};
}

void khrapova::Ellipse::move(const point_t& new_pos)
{
  center_ = new_pos;
}

void khrapova::Ellipse::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void khrapova::Ellipse::scale(double coefficient)
{
  if (coefficient <= min_scale_multiplier_v)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  rx_ *= coefficient;
  ry_ *= coefficient;
}

khrapova::Shape* khrapova::Ellipse::clone() const
{
  return new Ellipse(*this);
}
