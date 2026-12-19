cmake_minimum_required(VERSION 3.20)

# Номер сборки приходит из CI через -DPATCH_VERSION, локально будет 1
set(PATCH_VERSION "1" CACHE INTERNAL "Patch version")
project(editor VERSION 0.0.${PATCH_VERSION} LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 23)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(editor
        main.cpp Log.cpp Shapes.cpp ShapeFactory.cpp Document.cpp
        ConsoleView.cpp FileStorage.cpp EditorController.cpp)

target_compile_options(editor PRIVATE
        $<$<CXX_COMPILER_ID:MSVC>:/W4 /utf-8>
        $<$<NOT:$<CXX_COMPILER_ID:MSVC>>:-Wall -Wextra -Wpedantic>)

# Каждый заголовок компилируется отдельно: так проверяется, что он сам подключает всё, что использует
file(GLOB HEADERS CONFIGURE_DEPENDS ${CMAKE_CURRENT_SOURCE_DIR}/*.h)
set(HEADER_CHECKS)
foreach (header ${HEADERS})
    get_filename_component(name ${header} NAME_WE)
    set(check ${CMAKE_CURRENT_BINARY_DIR}/header_check/${name}.cpp)
    file(WRITE ${check} "#include \"${header}\"\n")
    list(APPEND HEADER_CHECKS ${check})
endforeach ()
add_library(header_check OBJECT ${HEADER_CHECKS})

install(TARGETS editor RUNTIME DESTINATION bin)

# Пакет: DEB для Linux, архив для macOS
if (APPLE)
    set(CPACK_GENERATOR TGZ)
else ()
    set(CPACK_GENERATOR DEB)
endif ()

set(CPACK_PACKAGE_VERSION_MAJOR "${PROJECT_VERSION_MAJOR}")
set(CPACK_PACKAGE_VERSION_MINOR "${PROJECT_VERSION_MINOR}")
set(CPACK_PACKAGE_VERSION_PATCH "${PROJECT_VERSION_PATCH}")
set(CPACK_PACKAGE_CONTACT example@example.com)

include(CPack)
