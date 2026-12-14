#include "shapes/xquare.hpp"

#include <stdexcept>

khrapova::Xquare::Xquare(const point_t& center, double half_diag):
  center_(center),
  half_diag_(half_diag)
{
  if (half_diag <= min_length_v)
  {
    throw std::invalid_argument("Invalid size");
  }
}

double khrapova::Xquare::getArea() const
{
  const double diag = half_diag_ * diameter_multiplier;
  return diag * diag / half_divisor;
}

khrapova::rectangle_t khrapova::Xquare::getFrameRect() const
{
  const double diag = half_diag_ * diameter_multiplier;
  return {center_, diag, diag};
}

void khrapova::Xquare::move(const point_t& new_pos)
{
  center_ = new_pos;
}

void khrapova::Xquare::move(double dx, double dy)
{
  center_.x += dx;
  center_.y += dy;
}

void khrapova::Xquare::scale(double coefficient)
{
  if (coefficient <= min_scale_multiplier_v)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  half_diag_ *= coefficient;
}

khrapova::Shape* khrapova::Xquare::clone() const
{
  return new Xquare(*this);
}
