#include "Circle.h"
#include "Line.h"
#include "Rectangle.h"
#include <format>

namespace editor {

Circle::Circle(ShapeId id, const Point& center, double radius)
    : Shape{id}, center_{center}, radius_{radius} {}

std::string Circle::name() const {
    return "круг";
}

std::string Circle::describe() const {
    return std::format("центр ({}, {}), радиус {}", center_.x, center_.y, radius_);
}

Rectangle::Rectangle(ShapeId id, const Point& topLeft, double width, double height)//noexcept
    : Shape{id}, topLeft_{topLeft}, width_{width}, height_{height} {}

std::string Rectangle::name() const {
    return "прямоугольник";
}

std::string Rectangle::describe() const {
    return std::format("угол ({}, {}), {} x {}", topLeft_.x, topLeft_.y, width_, height_);
}

Line::Line(ShapeId id, const Point& from, const Point& to)
    : Shape{id}, from_{from}, to_{to} {}

std::string Line::name() const {
    return "отрезок";
}

std::string Line::describe() const {
    return std::format("от ({}, {}) до ({}, {})", from_.x, from_.y, to_.x, to_.y);
}

} // namespace editor
