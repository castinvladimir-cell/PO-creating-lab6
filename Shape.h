#pragma once
#include <cstddef>
#include <string>

namespace editor {

using ShapeId = std::size_t;

class Shape {   // базовый графический примитив, с ним работают через указатель на базу
  public:
    explicit Shape(ShapeId id) : id_{id} {}
    virtual ~Shape()               = default;
    Shape(const Shape&)            = delete;              // копия через базу срезала бы наследника
    Shape& operator=(const Shape&) = delete;

    ShapeId id() const { return id_; }
    virtual std::string name()     const = 0;      // "круг", "прямоугольник"итд
    virtual std::string describe() const = 0;     // параметры фигуры для вывода

  private:
    ShapeId id_ { };
};

} // namespace editor
