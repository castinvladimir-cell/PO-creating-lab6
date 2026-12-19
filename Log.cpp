#include "Log.h"
#include <iostream>

namespace editor {

void logMessage(const std::string& message) {
    std::cout << message << '\n';
}

} // namespace editor
