#pragma once
#include "IDocumentStorage.h"
#include <string>

namespace editor {

class FileStorage final : public IDocumentStorage {   // хранение в файлах собственного формата (макет)
  public:
    explicit FileStorage(std::string extension);      // расширение файлов редактора, например ".vec"
    std::unique_ptr<Document> load(const std::string& fileName) override;
    void save(const Document& document, const std::string& fileName) override;

  private:
    std::string extension_;   // расширение знает только хранилище
};

} // namespace editor
