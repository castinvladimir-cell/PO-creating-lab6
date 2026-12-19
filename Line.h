#pragma once
#include "Point.h"
#include "Shape.h"

namespace editor {

class Line final : public Shape {
  public:
    Line(ShapeId id, const Point& from, const Point& to);
    std::string name()     const override;
    std::string describe() const override;

  private:
    Point from_ { };
    Point to_   { };
};

} // namespace editor
