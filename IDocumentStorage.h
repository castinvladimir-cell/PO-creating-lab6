#pragma once
#include <memory>
#include <string>

namespace editor {

class Document;

class IDocumentStorage {   // импорт и экспорт, конкретный формат файла скрыт за интерфейсом
  public:
    virtual ~IDocumentStorage() = default;
    virtual std::unique_ptr<Document> load(const std::string& path) = 0;
    virtual void save(const Document& document, const std::string& path) = 0;
};

} // namespace editor
