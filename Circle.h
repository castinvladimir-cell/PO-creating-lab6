#pragma once
#include "Point.h"
#include "Shape.h"

namespace editor {

class Circle final : public Shape {
  public:
    Circle(ShapeId id, const Point& center, double radius);
    std::string name()     const override;
    std::string describe() const override;

  private:
    Point  center_ { };
    double radius_ { };
};

} // namespace editor
