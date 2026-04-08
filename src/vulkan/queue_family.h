#if !defined(__vulkan_queue_family_h__)
#define __vulkan_queue_family_h__

#include <stdbool.h>
#include "include.h"

#define QUEUE_FAMILY_INDEX_NOT_FOUND UINT32_MAX

#define QUEUE_FAMILY_INDEX_COUNT 2

typedef struct queue_family_indices {
    union {
        struct {
            uint32_t graphicsFamily;
            uint32_t presentFamily;
        };
        struct {
            uint32_t familyIndices[QUEUE_FAMILY_INDEX_COUNT];
        };
    };

    bool isComplete;
} queue_family_indices;

int vulkan_get_family_indices(VkPhysicalDevice physicalDevice, VkSurfaceKHR surface, queue_family_indices *indices);

#endif // __vulkan_queue_family_h__
