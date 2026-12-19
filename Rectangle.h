#pragma once
#include "Point.h"
#include "Shape.h"

namespace editor {

class Rectangle final : public Shape {
  public:
    Rectangle(ShapeId id, const Point& topLeft, double width, double height);
    std::string name()     const override;
    std::string describe() const override;

  private:
    Point topLeft_ { };
    double width_  { };
    double height_ { };
};

} // namespace editor
