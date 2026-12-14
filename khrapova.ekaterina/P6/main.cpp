#include <cstddef>
#include <iostream>
#include <stdexcept>

#include "../common/exit-codes.hpp"
#include "../common/shapes/base-types.hpp"
#include "../common/shapes/composite-shape.hpp"
#include "../common/shapes/ellipse.hpp"
#include "../common/shapes/rectangle.hpp"
#include "../common/shapes/shape-utils.hpp"
#include "../common/shapes/xquare.hpp"

namespace khrapova
{
  constexpr double ellipse_x = 5.0;
  constexpr double ellipse_y = 5.0;
  constexpr double ellipse_rx = 3.0;
  constexpr double ellipse_ry = 1.5;

  void printComposite(const CompositeShape& composite, const char* const* names)
  {
    for (size_t i = 0; i < composite.size(); ++i)
    {
      printShapeInfo(names[i], composite.get(i));
    }
    printSummary(composite.getArea(), composite.getFrameRect());
  }

  CompositeShape makeScaled(const CompositeShape& source, const point_t& p, double k)
  {
    CompositeShape result(source);
    scaleAbout(result, p, k);
    return result;
  }
}

int main()
{
  using namespace khrapova;

  const char* const names[] = {"Rectangle", "Ellipse", "Xquare"};
  CompositeShape original;

  try
  {
    original.append(Rectangle({0, 0}, 4, 2));
    original.append(Xquare({-2, 4}, 2));
    original.add(1, Ellipse({ellipse_x, ellipse_y}, ellipse_rx, ellipse_ry));
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error creating shapes: " << e.what() << "\n";
    return invalid_argument_error;
  }

  std::cout << "--- BEFORE SCALING ---\n";
  printComposite(original, names);

  double px = zero;
  double py = zero;
  double k = zero;
  std::cout << "Enter scaling center (x y) and coefficient (k): ";
  if (!(std::cin >> px >> py >> k))
  {
    std::cerr << "Input error\n";
    return input_error;
  }

  try
  {
    const CompositeShape scaled = makeScaled(original, {px, py}, k);
    std::cout << "\n--- AFTER SCALING ---\n";
    printComposite(scaled, names);
  }
  catch (const std::exception& e)
  {
    std::cerr << "Error scaling shapes: " << e.what() << "\n";
    return invalid_argument_error;
  }

  return good;
}
