#include "debug_messenger.h"

#include <memory.h>
#include "../../error.h"

VkBool32 vulkan_helper_debug_callback(
    VkDebugUtilsMessageSeverityFlagBitsEXT messageSeverity,
    VkDebugUtilsMessageTypeFlagsEXT messageTypes,
    const VkDebugUtilsMessengerCallbackDataEXT* pCallbackData,
    void* pUserData) {

    if (messageSeverity >= VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT) {
        info(pCallbackData->pMessage);
    }

    return VK_FALSE;
}

void vulkan_helper_init_debug_messenger_create_info(VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate) {
    debugMessengerCreate->sType = VK_STRUCTURE_TYPE_DEBUG_UTILS_MESSENGER_CREATE_INFO_EXT;
    debugMessengerCreate->messageSeverity =
        VK_DEBUG_UTILS_MESSAGE_SEVERITY_VERBOSE_BIT_EXT
        | VK_DEBUG_UTILS_MESSAGE_SEVERITY_WARNING_BIT_EXT
        | VK_DEBUG_UTILS_MESSAGE_SEVERITY_ERROR_BIT_EXT;
    debugMessengerCreate->messageType
        = VK_DEBUG_UTILS_MESSAGE_TYPE_GENERAL_BIT_EXT
        | VK_DEBUG_UTILS_MESSAGE_TYPE_VALIDATION_BIT_EXT
        | VK_DEBUG_UTILS_MESSAGE_TYPE_PERFORMANCE_BIT_EXT;
    debugMessengerCreate->pfnUserCallback = vulkan_helper_debug_callback;
    debugMessengerCreate->pNext = NULL;
    debugMessengerCreate->pUserData = NULL;
    debugMessengerCreate->flags = 0;
}

VkResult vulkan_helper_create_debug_utils_messenger(
    VkInstance instance,
    const VkDebugUtilsMessengerCreateInfoEXT *debugMessengerCreate,
    const VkAllocationCallbacks *allocationCallbacks,
    VkDebugUtilsMessengerEXT *debugMessenger
) {
    const char *FUNC_NAME = "vkCreateDebugUtilsMessengerEXT";

    PFN_vkCreateDebugUtilsMessengerEXT _createFunc;
    _createFunc = (PFN_vkCreateDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, FUNC_NAME);

    if (!_createFunc) {
        error("Could not load (%s) func", FUNC_NAME);
        return VK_ERROR_EXTENSION_NOT_PRESENT;
    }

    return _createFunc(instance, debugMessengerCreate, allocationCallbacks, debugMessenger);
}

void vulkan_helper_destroy_debug_utils_messenger(
    VkInstance instance, 
    VkDebugUtilsMessengerEXT debugMessenger,
    const VkAllocationCallbacks *allocationCallbacks
) {
    const char *FUNC_NAME = "vkDestroyDebugUtilsMessengerEXT";

    PFN_vkDestroyDebugUtilsMessengerEXT _destroyFunc;
    _destroyFunc = (PFN_vkDestroyDebugUtilsMessengerEXT) vkGetInstanceProcAddr(instance, FUNC_NAME);

    if (!_destroyFunc) {
        error("Could not load (%s) func", FUNC_NAME);
        return;
    }
    
    _destroyFunc(instance, debugMessenger, allocationCallbacks);
}