#ifndef ELLIPSE_HPP
#define ELLIPSE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace khrapova
{
  class Ellipse: public Shape
  {
  public:
    Ellipse(const point_t& center, double rx, double ry);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double rx_;
    double ry_;
  };
}

#endif
