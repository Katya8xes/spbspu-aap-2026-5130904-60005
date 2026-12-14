#include <cstddef>
#include <iostream>
#include <limits>
#include <stdexcept>

#include "../common/shapes/base-types.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/xquare.hpp"

namespace khrapova
{
  const double zero = 0.0;
  const int good = 0;
  const int input_error = 1;
  const int invalid_argument_error = 2;
  const double ellipse_x = 5.0;
  const double ellipse_y = 5.0;
  const double ellipse_rx = 3.0;
  const double ellipse_ry = 1.5;

  void printInfo(Shape** shapes, const char* const* names, size_t count)
  {
    double total_area = zero;
    double min_x = std::numeric_limits< double >::max();
    double max_x = std::numeric_limits< double >::lowest();
    double min_y = min_x;
    double max_y = max_x;

    for (size_t i = 0; i < count; ++i)
    {
      const double area = shapes[i]->getArea();
      const rectangle_t frame = shapes[i]->getFrameRect();

      std::cout << names[i] << ":\n";
      std::cout << "  Area: " << area << "\n";
      std::cout << "  Frame Rect: pos(" << frame.pos.x << ", " << frame.pos.y;
      std::cout << "), width: " << frame.width << ", height: " << frame.height << "\n";

      total_area += area;

      const double left = frame.pos.x - frame.width / half_divisor;
      const double right = frame.pos.x + frame.width / half_divisor;
      const double bottom = frame.pos.y - frame.height / half_divisor;
      const double top = frame.pos.y + frame.height / half_divisor;

      if (left < min_x)
      {
        min_x = left;
      }
      if (right > max_x)
      {
        max_x = right;
      }
      if (bottom < min_y)
      {
        min_y = bottom;
      }
      if (top > max_y)
      {
        max_y = top;
      }
    }

    std::cout << "-----------------------\n";
    std::cout << "Total Area: " << total_area << "\n";
    if (count > 0)
    {
      std::cout << "Overall Frame Rect: pos(" << (min_x + max_x) / half_divisor << ", ";
      std::cout << (min_y + max_y) / half_divisor << "), width: " << (max_x - min_x);
      std::cout << ", height: " << (max_y - min_y) << "\n";
    }
    std::cout << "\n";
  }

  void scaleAll(Shape** shapes, size_t count, const point_t& p, double k)
  {
    if (k <= min_scale_multiplier_v)
    {
      throw std::invalid_argument("Invalid coefficient");
    }
    for (size_t i = 0; i < count; ++i)
    {
      const point_t c = shapes[i]->getFrameRect().pos;
      shapes[i]->move(p);
      shapes[i]->move((c.x - p.x) * k, (c.y - p.y) * k);
      shapes[i]->scale(k);
    }
  }

  void freeAll(Shape** shapes, size_t count)
  {
    for (size_t i = 0; i < count; ++i)
    {
      delete shapes[i];
      shapes[i] = nullptr;
    }
  }
}

int main()
{
  using namespace khrapova;

  const size_t count = 3;
  Shape* shapes[count] = {nullptr, nullptr, nullptr};
  const char* const names[count] = {"Rectangle", "Ellipse", "Xquare"};

  try
  {
    shapes[0] = new Rectangle({0, 0}, 4, 2);
    shapes[1] = new Ellipse({ellipse_x, ellipse_y}, ellipse_rx, ellipse_ry);
    shapes[2] = new Xquare({-2, 4}, 2);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error creating shapes: " << e.what() << "\n";
    freeAll(shapes, count);
    return invalid_argument_error;
  }

  std::cout << "--- BEFORE SCALING ---\n";
  printInfo(shapes, names, count);

  double px = zero;
  double py = zero;
  double k = zero;
  std::cout << "Enter scaling center (x y) and coefficient (k): ";
  if (!(std::cin >> px >> py >> k))
  {
    std::cerr << "Input error\n";
    freeAll(shapes, count);
    return input_error;
  }

  try
  {
    scaleAll(shapes, count, {px, py}, k);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error scaling shapes: " << e.what() << "\n";
    freeAll(shapes, count);
    return invalid_argument_error;
  }

  std::cout << "\n--- AFTER SCALING ---\n";
  printInfo(shapes, names, count);

  freeAll(shapes, count);
  return good;
}
