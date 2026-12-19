#pragma once
#include "Point.h"
#include "Shape.h"
#include <memory>

namespace editor {

enum class ShapeType { Circle, Rectangle, Line };

class ShapeFactory {   // создаёт примитив по типу, остальной код не знает конкретных классов фигур
  public:
    std::unique_ptr<Shape> create(ShapeType type, ShapeId id, const Point& where) const;
};

} // namespace editor
