#pragma once
#include "IDocumentObserver.h"
#include "Shape.h"
#include <cstddef>
#include <functional>
#include <memory>
#include <string>
#include <vector>

namespace editor {

class Document {   // модель: документ владеет своими примитивами
  public:
    explicit Document(std::string name);

    const std::string& name() const;
    ShapeId nextShapeId();                                                        // номер для нового примитива
    void addShape(std::unique_ptr<Shape> shape);
    bool removeShape(ShapeId id);
    std::size_t shapeCount() const;
    void forEachShape(const std::function<void(const Shape&)>& visit) const;    // обход без выдачи контейнера наружу
    void subscribe(const std::weak_ptr<IDocumentObserver>& observer);          // наблюдатель не продлевает жизнь представления

  private:
    void notify() const;

    std::string name_;
    std::vector<std::unique_ptr<Shape>> shapes_;
    std::vector<std::weak_ptr<IDocumentObserver>> observers_;
    ShapeId lastShapeId_ { 0 };
};

} // namespace editor
