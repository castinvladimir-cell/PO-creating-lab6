#pragma once
#include "IDocumentStorage.h"

namespace editor {

class FileStorage final : public IDocumentStorage {   // хранение в файле собственного формата (макет)
  public:
    std::unique_ptr<Document> load(const std::string& path) override;
    void save(const Document& document, const std::string& path) override;
};

} // namespace editor
