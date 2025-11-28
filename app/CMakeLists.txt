add_executable(scanner main.cpp)
target_link_libraries(scanner PRIVATE scanner_lib)
target_include_directories(scanner PRIVATE ${CMAKE_SOURCE_DIR}/lib/include)

add_custom_command(TARGET scanner POST_BUILD
    COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:scanner_lib>
        $<TARGET_FILE_DIR:scanner>)
