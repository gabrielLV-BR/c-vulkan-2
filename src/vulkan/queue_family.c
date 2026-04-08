#include "queue_family.h"

#include <stdlib.h>
#include <memory.h>
#include "../error.h"

int vulkan_get_family_indices(
    VkPhysicalDevice physicalDevice,
    VkSurfaceKHR surface,
    queue_family_indices *indices
) {
    memset(indices, 0, sizeof (queue_family_indices));

    uint32_t queueFamilyCount;
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, NULL);

    if (queueFamilyCount == 0) {
        error("No queue family indices available");
        return ERROR;
    }

    VkQueueFamilyProperties *queueFamilyProperties = malloc(sizeof (VkQueueFamilyProperties) * queueFamilyCount);
    vkGetPhysicalDeviceQueueFamilyProperties(physicalDevice, &queueFamilyCount, queueFamilyProperties);

    int i;
    for (i = 0; i < queueFamilyCount; i++) {
        VkBool32 canPresent;
        indices->graphicsFamily = QUEUE_FAMILY_INDEX_NOT_FOUND;
        indices->presentFamily = QUEUE_FAMILY_INDEX_NOT_FOUND;

        if (queueFamilyProperties->queueFlags & VK_QUEUE_GRAPHICS_BIT) {
            indices->graphicsFamily = i;
        }

        vkGetPhysicalDeviceSurfaceSupportKHR(physicalDevice, i, surface, &canPresent);

        if (canPresent) {
            indices->presentFamily = i;
        }

        if (indices->graphicsFamily != QUEUE_FAMILY_INDEX_NOT_FOUND
            && indices->presentFamily != QUEUE_FAMILY_INDEX_NOT_FOUND) {
            indices->isComplete = true;
            break;
        }
    }

    free(queueFamilyProperties);

    return OK;
}