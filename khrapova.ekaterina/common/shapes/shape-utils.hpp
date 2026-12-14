#ifndef SHAPE_UTILS_HPP
#define SHAPE_UTILS_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace khrapova
{
  double getTotalArea(const Shape* const* shapes, size_t count);
  rectangle_t getBoundingFrame(const Shape* const* shapes, size_t count);
  void scaleAbout(Shape& shape, const point_t& center, double coefficient);
  void printShapeInfo(const char* name, const Shape& shape);
  void printSummary(double total_area, const rectangle_t& frame);
}

#endif
