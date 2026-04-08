#include "device.h"

#include "include.h"
#include "queue_family.h"
#include "../error.h"

int vulkan_rank_device_suitability(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface) {
    int score = 0;
    VkPhysicalDeviceProperties physicalDeviceProperties;
    VkPhysicalDeviceFeatures physicalDeviceFeatures;
    queue_family_indices queueFamilyIndices;

    vkGetPhysicalDeviceProperties(physicalDevice, &physicalDeviceProperties);
    vkGetPhysicalDeviceFeatures(physicalDevice, &physicalDeviceFeatures);

    if (physicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
        score += 1000;
    }

    score += physicalDeviceProperties.limits.maxImageDimension2D;

    if (physicalDeviceFeatures.geometryShader) {
        score += 100;
    }

    if (!vulkan_get_family_indices(physicalDevice, surface, &queueFamilyIndices)
        || !queueFamilyIndices.isComplete) {
        return 0;
    }

    return score;
}