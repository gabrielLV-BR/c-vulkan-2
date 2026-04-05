add_library(vulkan OBJECT)

target_sources(vulkan
    PRIVATE
    renderer.c
    helper/extensions.c
    helper/layers.c
    helper/debug_messenger.c
    )

find_package(Vulkan REQUIRED)

target_link_libraries(vulkan glfw Vulkan::Vulkan)
target_include_directories(vulkan PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})