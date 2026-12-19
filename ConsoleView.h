#pragma once
#include "IDocumentObserver.h"

namespace editor {

class ConsoleView final : public IDocumentObserver {   // представление: вместо окна выводит документ в консоль
  public:
    void onDocumentChanged(const Document& document) override;
};

} // namespace editor
