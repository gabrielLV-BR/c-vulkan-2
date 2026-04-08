#include "layers.h"

#include "include.h"
#include "../error.h"

#include <stdlib.h>
#include <string.h>

void vulkan_print_layers() {
    uint32_t layerPropertyCount;
    vkEnumerateInstanceLayerProperties(&layerPropertyCount, NULL);

    info("There are %d layers supported", layerPropertyCount);

    VkLayerProperties *layerProperties;
    layerProperties = malloc(sizeof(VkLayerProperties) * layerPropertyCount);
    vkEnumerateInstanceLayerProperties(&layerPropertyCount, layerProperties);

    int i;
    for (i = 0; i < layerPropertyCount; i++) {
        info("\tExtension property %d: [%s]", i, layerProperties[i].layerName);
    }

    free(layerProperties);
}

bool vulkan_check_required_layers(const char **layers, int layerCount) {
    int i, j, found;
    uint32_t layerPropertyCount;
    
    vkEnumerateInstanceLayerProperties(&layerPropertyCount, NULL);

    info("There are %d layers supported", layerPropertyCount);

    VkLayerProperties *layerProperties;
    layerProperties = malloc(sizeof(VkLayerProperties) * layerPropertyCount);
    vkEnumerateInstanceLayerProperties(&layerPropertyCount, layerProperties);

    for (i = 0; i < layerPropertyCount; i++) {
        info("\tLayer supported: %s", layerProperties[i].layerName);
    }

    for (i = 0; i < layerCount; i++) {
        found = 0;
        for (j = 0; j < layerPropertyCount; j++) {
            if (strcmp(layers[i], layerProperties[j].layerName) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            break;
        }
    }

    free(layerProperties);
    return found;
}