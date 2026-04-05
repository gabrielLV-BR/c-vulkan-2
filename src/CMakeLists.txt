add_subdirectory(vulkan)

add_executable(${PROJECT_NAME} main.c)

target_sources(${PROJECT_NAME}
    PRIVATE
    error.c)

target_link_libraries(${PROJECT_NAME} glfw vulkan)