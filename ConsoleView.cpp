#include "ConsoleView.h"
#include "Document.h"
#include "Log.h"

namespace editor {

void ConsoleView::onDocumentChanged(const Document& document) {
    logMessage("  [вид] «" + document.name() + "», примитивов: " + std::to_string(document.shapeCount()));
    document.forEachShape([](const Shape& shape) {
        logMessage("    №" + std::to_string(shape.id()) + " " + shape.name() + ", " + shape.describe());
    });
}

} // namespace editor
