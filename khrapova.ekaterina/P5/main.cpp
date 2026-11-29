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

  void printInfo(Shape** shapes, const char* const* names, size_t count)
  {
    double totalArea = zero;
    double minX = std::numeric_limits< double >::max();
    double maxX = std::numeric_limits< double >::lowest();
    double minY = minX;
    double maxY = maxX;

    for (size_t i = 0; i < count; ++i)
    {
      double area = shapes[i]->getArea();
      rectangle_t frame = shapes[i]->getFrameRect();

      std::cout << names[i] << ":\n";
      std::cout << "  Area: " << area << "\n";
      std::cout << "  Frame Rect: pos(" << frame.pos.x << ", " << frame.pos.y;
      std::cout << "), width: " << frame.width << ", height: " << frame.height << "\n";

      totalArea += area;

      double left = frame.pos.x - frame.width / half_divisor;
      double right = frame.pos.x + frame.width / half_divisor;
      double bottom = frame.pos.y - frame.height / half_divisor;
      double top = frame.pos.y + frame.height / half_divisor;

      if (left < minX)
      {
        minX = left;
      }
      if (right > maxX)
      {
        maxX = right;
      }
      if (bottom < minY)
      {
        minY = bottom;
      }
      if (top > maxY)
      {
        maxY = top;
      }
    }

    std::cout << "-----------------------\n";
    std::cout << "Total Area: " << totalArea << "\n";
    if (count > 0)
    {
      std::cout << "Overall Frame Rect: pos(" << (minX + maxX) / half_divisor << ", ";
      std::cout << (minY + maxY) / half_divisor << "), width: " << (maxX - minX);
      std::cout << ", height: " << (maxY - minY) << "\n";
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
      point_t c = shapes[i]->getFrameRect().pos;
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
    shapes[1] = new Ellipse({5, 5}, 3, 1.5);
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
