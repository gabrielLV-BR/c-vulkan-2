#if !defined(__vulkan_helper_debug_messenger_h__)
#define __vulkan_helper_debug_messenger_h__

#include "include.h"

void vulkan_helper_init_debug_messenger_create_info(VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate);

VkResult vulkan_helper_create_debug_utils_messenger(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate,
    const VkAllocationCallbacks *allocationCallbacks,
    VkDebugUtilsMessengerEXT *debugMessenger);

void vulkan_helper_destroy_debug_utils_messenger(
    VkInstance instance, 
    VkDebugUtilsMessengerEXT debugMessenger,
    const VkAllocationCallbacks *allocationCallbacks);

#endif // __vulkan_helper_debug_messenger_h__
