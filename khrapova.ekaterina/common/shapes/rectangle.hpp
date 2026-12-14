#ifndef RECTANGLE_HPP
#define RECTANGLE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace khrapova
{
  class Rectangle: public Shape
  {
  public:
    Rectangle(const point_t& pos, double width, double height);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    rectangle_t rect_;
  };
}

#endif
