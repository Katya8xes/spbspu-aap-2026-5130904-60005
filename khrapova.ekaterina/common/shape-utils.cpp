#include "shapes/shape-utils.hpp"

#include <algorithm>
#include <iostream>
#include <stdexcept>

double khrapova::getTotalArea(const Shape* const* shapes, size_t count)
{
  double total_area = zero;
  for (size_t i = 0; i < count; ++i)
  {
    total_area += shapes[i]->getArea();
  }
  return total_area;
}

khrapova::rectangle_t khrapova::getBoundingFrame(const Shape* const* shapes, size_t count)
{
  if (count == 0)
  {
    return {{zero, zero}, zero, zero};
  }

  const rectangle_t first = shapes[0]->getFrameRect();
  double min_x = first.pos.x - first.width / half_divisor;
  double max_x = first.pos.x + first.width / half_divisor;
  double min_y = first.pos.y - first.height / half_divisor;
  double max_y = first.pos.y + first.height / half_divisor;

  for (size_t i = 1; i < count; ++i)
  {
    const rectangle_t frame = shapes[i]->getFrameRect();
    min_x = std::min(min_x, frame.pos.x - frame.width / half_divisor);
    max_x = std::max(max_x, frame.pos.x + frame.width / half_divisor);
    min_y = std::min(min_y, frame.pos.y - frame.height / half_divisor);
    max_y = std::max(max_y, frame.pos.y + frame.height / half_divisor);
  }

  const point_t center = {(min_x + max_x) / half_divisor, (min_y + max_y) / half_divisor};
  return {center, max_x - min_x, max_y - min_y};
}

void khrapova::scaleAbout(Shape& shape, const point_t& center, double coefficient)
{
  if (coefficient <= min_scale_multiplier_v)
  {
    throw std::invalid_argument("Invalid coefficient");
  }
  const point_t old_pos = shape.getFrameRect().pos;
  const double dx = (old_pos.x - center.x) * coefficient;
  const double dy = (old_pos.y - center.y) * coefficient;
  shape.move(center);
  shape.move(dx, dy);
  shape.scale(coefficient);
}

void khrapova::printShapeInfo(const char* name, const Shape& shape)
{
  const rectangle_t frame = shape.getFrameRect();
  std::cout << name << ":\n";
  std::cout << "  Area: " << shape.getArea() << "\n";
  std::cout << "  Frame Rect: pos(" << frame.pos.x << ", " << frame.pos.y;
  std::cout << "), width: " << frame.width << ", height: " << frame.height << "\n";
}

void khrapova::printSummary(double total_area, const rectangle_t& frame)
{
  std::cout << "-----------------------\n";
  std::cout << "Total Area: " << total_area << "\n";
  std::cout << "Overall Frame Rect: pos(" << frame.pos.x << ", " << frame.pos.y;
  std::cout << "), width: " << frame.width << ", height: " << frame.height << "\n\n";
}
