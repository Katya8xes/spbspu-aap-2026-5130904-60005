#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/exit-codes.hpp"
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/shape.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/xquare.hpp"
#include "../common/shapes/shape-utils.hpp"

namespace khrapova
{
  const double ellipse_x = 5.0;
  const double ellipse_y = 5.0;
  const double ellipse_rx = 3.0;
  const double ellipse_ry = 1.5;

  void printInfo(Shape** shapes, const char* const* names, size_t count)
  {

    for (size_t i = 0; i < count; ++i)
    {
      printShapeInfo(names[i], *shapes[i]);
    }
    printSummary(getTotalArea(shapes, count), getBoundingFrame(shapes, count));
  }

  void scaleAll(Shape** shapes, size_t count, const point_t& p, double k)
  {
    if (k <= min_scale_multiplier_v)
    {
      throw std::invalid_argument("Invalid coefficient");
    }
    for (size_t i = 0; i < count; ++i)
    {
      scaleAbout(*shapes[i], p, k);;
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
