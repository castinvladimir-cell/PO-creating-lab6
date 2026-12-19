#include "FileStorage.h"
#include "Document.h"
#include "Log.h"

namespace editor {

std::unique_ptr<Document> FileStorage::load(const std::string& path) {
    logMessage("документ прочитан из файла " + path);   // разбор формата в макете не нужен
    return std::make_unique<Document>(path);
}

void FileStorage::save(const Document& document, const std::string& path) {
    logMessage("документ «" + document.name() + "» записан в файл " + path + " (примитивов: " +
               std::to_string(document.shapeCount()) + ")");
}

} // namespace editor
