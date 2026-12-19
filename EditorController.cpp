#include "EditorController.h"
#include "Log.h"
#include <utility>

namespace editor {

EditorController::EditorController(std::unique_ptr<IDocumentStorage> storage, std::shared_ptr<IDocumentObserver> view)
    : storage_{std::move(storage)}, view_{std::move(view)} {}

void EditorController::newDocument(const std::string& name) {
    logMessage("создан новый документ «" + name + "»");
    open(std::make_unique<Document>(name));
}

void EditorController::importDocument(const std::string& fileName) {
    open(storage_->load(fileName));
}

void EditorController::exportDocument(const std::string& fileName) const {
    if (!requireDocument()) {
        return;
    }
    storage_->save(*document_, fileName);
}

void EditorController::addShape(ShapeType type, const Point& where) {
    if (!requireDocument()) {
        return;
    }
    auto shape = factory_.create(type, document_->nextShapeId(), where);
    logMessage("в документ добавлен примитив «" + shape->name() + " №" + std::to_string(shape->id()) + "»");
    document_->addShape(std::move(shape));
}

void EditorController::removeShape(ShapeId id) {
    if (!requireDocument()) {
        return;
    }
    logMessage("из документа удаляется примитив №" + std::to_string(id));
    if (!document_->removeShape(id)) {
        logMessage("примитива №" + std::to_string(id) + " в документе нет");
    }
}

void EditorController::open(std::unique_ptr<Document> document) {
    document_ = std::move(document);   // прошлый документ удаляется вместе со своими примитивами
    document_->subscribe(view_);
    view_->onDocumentChanged(*document_);
}

bool EditorController::requireDocument() const {
    if (!document_) {
        logMessage("нет открытого документа");
    }
    return document_ != nullptr;
}

} // namespace editor
