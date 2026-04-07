#if !defined(__vulkan_queue_family_h__)
#define __vulkan_queue_family_h__

#include <stdbool.h>
#include "include.h"

#define QUEUE_FAMILY_INDEX_NOT_FOUND ((uint32_t)~0)

typedef struct queue_family_indices {
    uint32_t graphicsFamily;
    bool isComplete;
} queue_family_indices;

int vulkan_get_family_indices(VkPhysicalDevice physicalDevice, queue_family_indices *indices);

#endif // __vulkan_queue_family_h__
