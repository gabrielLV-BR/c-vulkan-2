#if !defined(__vulkan_debug_messenger_h__)
#define __vulkan_debug_messenger_h__

#include "include.h"

void vulkan_init_debug_messenger_create_info(VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate);

VkResult vulkan_create_debug_utils_messenger(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate,
    const VkAllocationCallbacks *allocationCallbacks,
    VkDebugUtilsMessengerEXT *debugMessenger);

void vulkan_destroy_debug_utils_messenger(
    VkInstance instance, 
    VkDebugUtilsMessengerEXT debugMessenger,
    const VkAllocationCallbacks *allocationCallbacks);

#endif // __vulkan_debug_messenger_h__
