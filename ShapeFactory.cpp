#include "ShapeFactory.h"
#include "Circle.h"
#include "Line.h"
#include "Rectangle.h"

namespace editor {

std::unique_ptr<Shape> ShapeFactory::create(ShapeType type, ShapeId id, const Point& where) const {
    switch (type) {   // размеры по умолчанию, в редакторе их потом меняли бы мышью
    case ShapeType::Circle:
        return std::make_unique<Circle>(id, where, 10.);
    case ShapeType::Rectangle:
        return std::make_unique<Rectangle>(id, where, 40., 20.);
    case ShapeType::Line:
        return std::make_unique<Line>(id, where, Point{where.x + 30., where.y});
    }
    return nullptr;
}

} // namespace editor
