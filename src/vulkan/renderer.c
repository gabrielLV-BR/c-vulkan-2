#include "renderer.h"

#include <stdlib.h>
#include <memory.h>

#include "include.h"
#include "extensions.h"
#include "layers.h"
#include "device.h"
#include "debug_messenger.h"

#include "../error.h"

const int VALIDATION_LAYER_COUNT = 1;
const char *VALIDATION_LAYERS[] = {
    "VK_LAYER_KHRONOS_validation"
};

#define VK_ASSERT(x, msg) \
    do \
    {\
        if ((x) != VK_SUCCESS) \
        {\
            error("Error during Vulkan initialization: %s", (msg)); \
            return ERROR; \
        }\
    } while(0)

int _create_vulkan_instance(VkInstance *instance) {
    VkResult result = VK_ERROR_UNKNOWN;
    VkApplicationInfo app_info = {0};
    app_info.sType = VK_STRUCTURE_TYPE_APPLICATION_INFO;
    app_info.pEngineName = "Gecko";
    // TODO eventually parameterize these
    app_info.apiVersion = VK_MAKE_API_VERSION(0, 1, 3, 0);
    app_info.applicationVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    app_info.engineVersion = VK_MAKE_API_VERSION(0, 1, 0, 0);
    app_info.pEngineName = "Gecko";
    app_info.pApplicationName = "Learning Vulkan";

    uint32_t requiredExtensionCount;
    const char **requiredExtensions = vulkan_get_required_extensions(&requiredExtensionCount);

    if (!vulkan_check_required_extensions(requiredExtensions, requiredExtensionCount)) {
        error("Could not find support for all required extensions");
        goto CLEANUP;
    }

    VkInstanceCreateInfo instance_create = {0};
    instance_create.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_create.pApplicationInfo = &app_info;
    instance_create.enabledExtensionCount = requiredExtensionCount;
    instance_create.ppEnabledExtensionNames = requiredExtensions;

    #ifndef NDEBUG
    vulkan_check_required_layers(VALIDATION_LAYERS, VALIDATION_LAYER_COUNT);

    instance_create.enabledLayerCount = VALIDATION_LAYER_COUNT;
    instance_create.ppEnabledLayerNames = VALIDATION_LAYERS;

    VkDebugUtilsMessengerCreateInfoEXT debugMessengerCreate;
    vulkan_init_debug_messenger_create_info(&debugMessengerCreate);

    instance_create.pNext = &debugMessengerCreate;
    #endif

    result = vkCreateInstance(&instance_create, NULL, instance);
    
CLEANUP:

    free(requiredExtensions);

    VK_ASSERT(result, "Could not create instance");

    return OK;
}

int _create_vulkan_debug_messenger(
    VkInstance instance,
    VkDebugUtilsMessengerEXT *debugMessenger
) {
    #ifndef NDEBUG
    VkDebugUtilsMessengerCreateInfoEXT debugMessengerCreate;
    vulkan_init_debug_messenger_create_info(&debugMessengerCreate);

    VK_ASSERT(vulkan_create_debug_utils_messenger(
        instance,
        &debugMessengerCreate,
        NULL,
        debugMessenger), "Could not create debug messenger");
    #endif

    return OK;
}

int _pick_physical_device(VkInstance instance, VkPhysicalDevice *physicalDevice) {
    uint32_t physicalDeviceCount;
    VkResult result = VK_ERROR_UNKNOWN;
    VkPhysicalDevice *physicalDevices = NULL;
    vkEnumeratePhysicalDevices(instance, &physicalDeviceCount, NULL);

    if (physicalDevices == 0) {
        error("No physical devices available");
        return ERROR;
    }

    physicalDevices = malloc(sizeof(VkPhysicalDevice) * physicalDeviceCount);
    vkEnumeratePhysicalDevices(instance, &physicalDeviceCount, physicalDevices);

    int i;
    int bestScore = 0;
    int bestDeviceIndex = 0;

    for (i = 0; i < physicalDeviceCount; i++) {
        int score = vulkan_rank_device_suitability(physicalDevices[i]);
        if (score > bestScore) {
            bestDeviceIndex = i;
            bestScore = score;
        }
    }

    if (bestScore == 0) {
        error("No suitable physical device found");
        goto CLEANUP;
    }

CLEANUP:

    free(physicalDevices);
    VK_ASSERT(result, "Could not pick physical device");
    return OK;
}

int vulkan_renderer_init(vulkan_renderer *renderer_ptr) {
    vulkan_renderer renderer = {0};

    if (!_create_vulkan_instance(&renderer.instance)) return ERROR;
    if (!_create_vulkan_debug_messenger(renderer.instance, &renderer.debugMessenger)) return ERROR;

    memcpy(renderer_ptr, &renderer, sizeof (vulkan_renderer));

    info("Initialized renderer successfully");
    return OK;
}

void vulkan_renderer_destroy(vulkan_renderer *renderer) {
    #ifndef NDEBUG
    vulkan_destroy_debug_utils_messenger(
        renderer->instance,
        renderer->debugMessenger,
        NULL);
    #endif

    vkDestroyInstance(renderer->instance, NULL);

    memset(renderer, 0, sizeof (vulkan_renderer));
}
