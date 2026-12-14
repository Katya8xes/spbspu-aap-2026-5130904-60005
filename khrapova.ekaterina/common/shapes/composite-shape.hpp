#ifndef COMPOSITE_SHAPE_HPP
#define COMPOSITE_SHAPE_HPP

#include <cstddef>

#include "base-types.hpp"
#include "shape.hpp"

namespace khrapova
{
  class CompositeShape: public Shape
  {
  public:
    CompositeShape();
    CompositeShape(const CompositeShape& other);
    CompositeShape(CompositeShape&& other) noexcept;
    CompositeShape& operator=(const CompositeShape& other);
    CompositeShape& operator=(CompositeShape&& other) noexcept;
    ~CompositeShape() override;

    double getArea() const override;
    rectangle_t getFrameRect() const override;
    void move(const point_t& new_pos) override;
    void move(double dx, double dy) override;
    void scale(double coefficient) override;
    Shape* clone() const override;

    void preappend(const Shape& shape);
    void append(const Shape& shape);
    void add(size_t index, const Shape& shape);
    Shape& last();
    const Shape& last() const;
    Shape& first();
    const Shape& first() const;
    Shape& at(size_t index);
    const Shape& at(size_t index) const;
    Shape& get(size_t index) noexcept;
    const Shape& get(size_t index) const noexcept;
    void remove(size_t index);
    void dropFirst();
    void dropLast();
    void clear() noexcept;
    size_t size() const noexcept;
    bool empty() const noexcept;

    void reserve(size_t new_capacity);
    void shrink();
    size_t capacity() const noexcept;

  private:
    Shape** shapes_;
    size_t size_;
    size_t capacity_;

    void reallocate(size_t new_capacity);
    void swap(CompositeShape& other) noexcept;
    static void destroy(Shape** shapes, size_t count) noexcept;
  };
}

#endif
