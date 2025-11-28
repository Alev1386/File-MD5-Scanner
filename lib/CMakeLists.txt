# Общее ядро (без scanner_api.cpp)
add_library(scanner_core OBJECT
    src/CsvDB.cpp
    src/FileHasher.cpp
    src/Logger.cpp
    src/ThreadPool.cpp
    src/Scanner.cpp
    ${CMAKE_SOURCE_DIR}/third_party/md5/md5.cpp
)

target_include_directories(scanner_core
    PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/include
      ${CMAKE_SOURCE_DIR}/third_party/md5
)

# DLL для приложения (экспорт только API)
add_library(scanner_lib SHARED
    $<TARGET_OBJECTS:scanner_core>
    src/scanner_api.cpp
)
target_include_directories(scanner_lib
    PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/include
      ${CMAKE_SOURCE_DIR}/third_party/md5
)
target_compile_definitions(scanner_lib PRIVATE SCANNER_EXPORTS)

# Статическая библиотека для тестов
add_library(scanner_static STATIC
    $<TARGET_OBJECTS:scanner_core>
)
target_include_directories(scanner_static
    PUBLIC
      ${CMAKE_CURRENT_SOURCE_DIR}/include
      ${CMAKE_SOURCE_DIR}/third_party/md5
)
