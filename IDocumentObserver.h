#pragma once

namespace editor {

class Document;

class IDocumentObserver {   // тот, кому нужно знать об изменениях документа (представление)
  public:
    virtual     ~IDocumentObserver() = default;
    virtual void onDocumentChanged(const Document& document) = 0;
};

} // namespace editor
