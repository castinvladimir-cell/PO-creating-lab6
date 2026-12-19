#include "Document.h"
#include <algorithm>
#include <utility>

namespace editor {

Document::Document(std::string name) : name_{std::move(name)} {}

const std::string& Document::name() const {
    return name_;
}

ShapeId Document::nextShapeId() {
    return ++lastShapeId_;
}

void Document::addShape(std::unique_ptr<Shape> shape) {
    shapes_.push_back(std::move(shape));   // документ забирает владение примитивом
    notify();
}

bool Document::removeShape(ShapeId id) {
    const auto removed = std::erase_if(shapes_, [id](const std::unique_ptr<Shape>& shape) { return shape->id() == id; });
    if (removed > 0) {
        notify();
    }
    return removed > 0;
}

std::size_t Document::shapeCount() const {
    return shapes_.size();
}

void Document::forEachShape(const std::function<void(const Shape&)>& visit) const {
    for (const auto& shape : shapes_) {
        visit(*shape);
    }
}

void Document::subscribe(const std::weak_ptr<IDocumentObserver>& observer) {
    observers_.push_back(observer);
}

void Document::notify() const {
    for (const auto& weak : observers_) {
        if (const auto observer = weak.lock()) {   // представление уже могло исчезнуть
            observer->onDocumentChanged(*this);
        }
    }
}

} // namespace editor
