#pragma once
#include "Document.h"
#include "IDocumentObserver.h"
#include "IDocumentStorage.h"
#include "Point.h"
#include "ShapeFactory.h"
#include <memory>
#include <string>

namespace editor {

class EditorController {   // контроллер: получает команды от GUI и меняет модель
  public:
    EditorController(std::unique_ptr<IDocumentStorage> storage, std::shared_ptr<IDocumentObserver> view);

    void newDocument(const std::string& name);
    void importDocument(const std::string& fileName);
    void exportDocument(const std::string& fileName) const;
    void addShape(ShapeType type, const Point& where);
    void removeShape(ShapeId id);

  private:
    void open(std::unique_ptr<Document> document);   // сделать документ текущим и подписать на него представление
    bool requireDocument() const;                    // открыт ли документ, если нет, сообщает об этом

    std::unique_ptr<IDocumentStorage> storage_;
    std::shared_ptr<IDocumentObserver> view_;
    std::unique_ptr<Document> document_;
    ShapeFactory factory_;
};

} // namespace editor
