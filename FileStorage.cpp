#include "FileStorage.h"
#include "Document.h"
#include "Log.h"
#include <utility>

namespace editor {

FileStorage::FileStorage(std::string extension) : extension_{std::move(extension)} {}

std::unique_ptr<Document> FileStorage::load(const std::string& fileName) {
    logMessage("документ прочитан из файла " + fileName + extension_);   // разбор формата в макете не нужен
    return std::make_unique<Document>(fileName);                         // документ называется как файл, без расширения
}

void FileStorage::save(const Document& document, const std::string& fileName) {
    logMessage("документ «" + document.name() + "» записан в файл " + fileName + extension_ +
               " (примитивов: " + std::to_string(document.shapeCount()) + ")");
}

} // namespace editor
