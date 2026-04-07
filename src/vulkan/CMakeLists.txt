add_library(vulkan OBJECT)

target_sources(vulkan
    PRIVATE
    renderer.c
    extensions.c
    layers.c
    debug_messenger.c
    device.c
    queue_family.c
    )

find_package(Vulkan REQUIRED)

target_link_libraries(vulkan glfw Vulkan::Vulkan)
target_include_directories(vulkan PRIVATE ${CMAKE_CURRENT_SOURCE_DIR})