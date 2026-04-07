#include "device.h"

#include "include.h"

int vulkan_rank_device_suitability(VkPhysicalDevice physicalDevice) {
    int score = 0;
    VkPhysicalDeviceProperties physicalDeviceProperties;
    VkPhysicalDeviceFeatures physicalDeviceFeatures;

    vkGetPhysicalDeviceProperties(physicalDevice, &physicalDeviceProperties);
    vkGetPhysicalDeviceFeatures(physicalDevice, &physicalDeviceFeatures);

    if (physicalDeviceProperties.deviceType == VK_PHYSICAL_DEVICE_TYPE_DISCRETE_GPU) {
        score += 1000;
    }

    score += physicalDeviceProperties.limits.maxImageDimension2D;

    if (!physicalDeviceFeatures.geometryShader) {
        return 0;
    }

    return score;
}