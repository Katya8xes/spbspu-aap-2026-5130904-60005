#ifndef BASE_TYPES_HPP
#define BASE_TYPES_HPP

namespace khrapova
{
  const double pi = 3.14159265358979323846;
  const double min_length_v = 0.0;
  const double min_scale_multiplier_v = 0.0;
  const double diameter_multiplier = 2.0;
  const double half_divisor = 2.0;

  struct point_t
  {
    double x;
    double y;
  };

  struct rectangle_t
  {
    point_t pos;
    double width;
    double height;
  };
}

#endif
