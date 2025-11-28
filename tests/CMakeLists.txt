# tests/CMakeLists.txt

include(FetchContent)

# Лучше фиксировать версию gtest на релизе, а не main:
FetchContent_Declare(
  googletest
  URL https://github.com/google/googletest/archive/refs/tags/v1.14.0.zip
  # DOWNLOAD_EXTRACT_TIMESTAMP TRUE  # можно включить, чтобы убрать предупреждение CMP0135
)
set(gtest_force_shared_crt ON CACHE BOOL "" FORCE)
FetchContent_MakeAvailable(googletest)

enable_testing()

add_executable(unit_tests
    test_csv.cpp
    test_md5.cpp
    test_scanner.cpp  # убедись, что .cpp, не .c
)

# Если в тестах нужны файлы из tests/data — это оставляем:
add_custom_command(TARGET unit_tests POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_directory
        ${CMAKE_SOURCE_DIR}/tests/data
        $<TARGET_FILE_DIR:unit_tests>/data)

# ВНИМАНИЕ: DLL копировать к тестам НЕ надо, мы линкуемся со статикой.
# Поэтому убираем copy_if_different scanner_lib и add_dependencies(unit_tests scanner_lib)

# Линкуемся со СТАТИЧЕСКОЙ библиотекой из lib/CMakeLists.txt
# (там должен быть add_library(scanner_static STATIC ...))
target_link_libraries(unit_tests
    PRIVATE
        scanner_static
        gtest_main
)

# Если у scanner_static в CMake PUBLIC include-директории уже прописаны,
# этот include можно опустить. Но оставить не помешает:
target_include_directories(unit_tests PRIVATE
    ${CMAKE_SOURCE_DIR}/lib/include
)

include(GoogleTest)
gtest_discover_tests(unit_tests)
