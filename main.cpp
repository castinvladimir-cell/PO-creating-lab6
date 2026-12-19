#include "ConsoleView.h"
#include "EditorController.h"
#include "FileStorage.h"
#include <memory>
#include <string>

using editor::EditorController;
using editor::Point;
using editor::ShapeId;
using editor::ShapeType;

// Обработчики GUI. В настоящем редакторе их вызывали бы кнопки и пункты меню,
// они только передают команду контроллеру и сами ничего не решают.

void onNewDocumentClicked(EditorController& controller) {
    controller.newDocument("Без имени");
}

void onImportClicked(EditorController& controller, const std::string& path) {
    controller.importDocument(path);
}

void onExportClicked(const EditorController& controller, const std::string& path) {
    controller.exportDocument(path);
}

void onShapeToolClicked(EditorController& controller, ShapeType type, const Point& where) {
    controller.addShape(type, where);
}

void onDeleteClicked(EditorController& controller, ShapeId id) {
    controller.removeShape(id);
}

int main() {
    auto view = std::make_shared<editor::ConsoleView>();
    EditorController controller(std::make_unique<editor::FileStorage>(), view);

    // Сеанс пользователя
    onNewDocumentClicked(controller);
    onShapeToolClicked(controller, ShapeType::Circle, {10., 10.});
    onShapeToolClicked(controller, ShapeType::Rectangle, {30., 20.});
    onShapeToolClicked(controller, ShapeType::Line, {0., 50.});
    onDeleteClicked(controller, 2);
    onExportClicked(controller, "picture.vec");
    onImportClicked(controller, "old_picture.vec");
    onShapeToolClicked(controller, ShapeType::Circle, {5., 5.});
    return 0;
}
