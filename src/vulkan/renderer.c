#include "renderer.h"

#include <stdlib.h>
#include <memory.h>

#include "include.h"
#include "extensions.h"
#include "layers.h"
#include "device.h"
#include "debug_messenger.h"
#include "queue_family.h"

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

    int i;
    info("Adding %d extensions", requiredExtensionCount);
    for (i = 0; i < requiredExtensionCount; i++) {
        info("\tExtension: %s", requiredExtensions[i]);
    }

    VkInstanceCreateInfo instance_create = {0};
    instance_create.sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO;
    instance_create.pApplicationInfo = &app_info;
    instance_create.enabledExtensionCount = requiredExtensionCount;
    instance_create.ppEnabledExtensionNames = requiredExtensions;

    #ifndef NDEBUG
    vulkan_check_required_layers(VALIDATION_LAYERS, VALIDATION_LAYER_COUNT);

    info ("Adding %d layers", VALIDATION_LAYER_COUNT);
    for (i = 0; i < VALIDATION_LAYER_COUNT; i++) {
        info("\tLayer: %s", VALIDATION_LAYERS[i]);
    }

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

int _pick_physical_device(
    VkInstance instance,
    VkSurfaceKHR surface,
    VkPhysicalDevice *physicalDevice
) {
    uint32_t physicalDeviceCount = 0;
    VkPhysicalDevice *physicalDevices = NULL;
    vkEnumeratePhysicalDevices(instance, &physicalDeviceCount, NULL);

    if (physicalDeviceCount == 0) {
        error("No physical devices available");
        return ERROR;
    }

    physicalDevices = malloc(sizeof(VkPhysicalDevice) * physicalDeviceCount);
    vkEnumeratePhysicalDevices(instance, &physicalDeviceCount, physicalDevices);

    int i;
    int bestScore = 0;
    int bestDeviceIndex = 0;

    for (i = 0; i < physicalDeviceCount; i++) {
        int score = vulkan_rank_device_suitability(physicalDevices[i], surface);
        if (score > bestScore) {
            bestDeviceIndex = i;
            bestScore = score;
        }
    }

    *physicalDevice = physicalDevices[bestDeviceIndex];
    free(physicalDevices);

    if (bestScore == 0) {
        error("No suitable physical device found");
        return ERROR;
    }

    return OK;
}

int _create_device(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, VkDevice *device, queue_family_indices *indices) {
    if (!vulkan_get_family_indices(physicalDevice, surface, indices) || !indices->isComplete) {
        error("Physical device has no valid queue family index");
        return ERROR;
    }

    uint32_t queueFilter = 0;
    float queuePriorities = 1.0f;
    
    uint32_t deviceQueueCount = 0;
    VkDeviceQueueCreateInfo *deviceQueueCreates = calloc(sizeof(VkDeviceQueueCreateInfo), QUEUE_FAMILY_INDEX_COUNT);

    int i;
    for (i = 0; i < QUEUE_FAMILY_INDEX_COUNT; i++) {
        uint32_t familyIndex = indices->familyIndices[i];
        uint32_t familyIndexFlag = UINT32_MAX - familyIndex;

        if (queueFilter & familyIndexFlag) {
            continue;
        }

        deviceQueueCreates[deviceQueueCount].sType = VK_STRUCTURE_TYPE_DEVICE_QUEUE_CREATE_INFO;
        deviceQueueCreates[deviceQueueCount].queueCount = 1;
        deviceQueueCreates[deviceQueueCount].queueFamilyIndex = familyIndex;
        deviceQueueCreates[deviceQueueCount].pQueuePriorities = &queuePriorities;
        deviceQueueCount++;

        queueFilter |= familyIndexFlag;
    }

    VkPhysicalDeviceFeatures physicalDeviceFeatures = {0};
    
    VkDeviceCreateInfo deviceCreate = {0};
    deviceCreate.sType = VK_STRUCTURE_TYPE_DEVICE_CREATE_INFO;
    deviceCreate.queueCreateInfoCount = deviceQueueCount;
    deviceCreate.pQueueCreateInfos = deviceQueueCreates;
    deviceCreate.pEnabledFeatures = &physicalDeviceFeatures;

    #ifndef NDEBUG
    // not necessary but good for compatibility
    deviceCreate.enabledLayerCount = VALIDATION_LAYER_COUNT;
    deviceCreate.ppEnabledLayerNames = VALIDATION_LAYERS;
    #endif

    VkResult result = vkCreateDevice(physicalDevice, &deviceCreate, NULL, device);

    free(deviceQueueCreates);

    VK_ASSERT(result, "Could not create device");
    return OK;
}

int _create_surface(VkInstance instance, GLFWwindow *window, VkSurfaceKHR *surface) {
    VK_ASSERT(glfwCreateWindowSurface(instance, window, NULL, surface), "Could not create surface");
    return OK;
}

int vulkan_renderer_init(vulkan_renderer *renderer_ptr, GLFWwindow *window) {
    vulkan_renderer renderer = {0};
    queue_family_indices queueIndices;

    if (!_create_vulkan_instance(&renderer.instance)) return ERROR;
    if (!_create_vulkan_debug_messenger(renderer.instance, &renderer.debugMessenger)) return ERROR;
    if (!_create_surface(renderer.instance, window, &renderer.surface)) return ERROR;
    if (!_pick_physical_device(renderer.instance, renderer.surface, &renderer.physicalDevice)) return ERROR;
    if (!_create_device(renderer.physicalDevice, renderer.surface, &renderer.device, &queueIndices)) return ERROR;

    vkGetDeviceQueue(renderer.device, queueIndices.graphicsFamily, 0, &renderer.graphicsQueue);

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

    vkDestroySurfaceKHR(renderer->instance, renderer->surface, NULL);
    vkDestroyDevice(renderer->device, NULL);
    vkDestroyInstance(renderer->instance, NULL);

    memset(renderer, 0, sizeof (vulkan_renderer));
}
