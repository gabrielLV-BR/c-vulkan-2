#if !defined(__vulkan_renderer_h)
#define __vulkan_renderer_h

#include "include.h"

typedef struct vulkan_renderer {
    int enable_validation_layers;
    VkInstance instance;
    VkPhysicalDevice physicalDevice;
    VkDevice device;
    VkSurfaceKHR surface;
    
    VkQueue graphicsQueue;

    VkDebugUtilsMessengerEXT debugMessenger;
} vulkan_renderer;

int vulkan_renderer_init(vulkan_renderer *renderer, GLFWwindow *window);
void vulkan_renderer_destroy(vulkan_renderer *renderer);

#endif // __vulkan_renderer_h
