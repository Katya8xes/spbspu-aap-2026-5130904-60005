#ifndef XQUARE_HPP
#define XQUARE_HPP

#include "base-types.hpp"
#include "shape.hpp"

namespace khrapova
{
  class Xquare: public Shape
  {
  public:
    Xquare(const point_t& center, double half_diag);

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

  private:
    point_t center_;
    double half_diag_;
  };
}

#endif
