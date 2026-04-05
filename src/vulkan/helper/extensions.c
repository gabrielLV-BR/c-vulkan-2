#include "extensions.h"

#include "include.h"
#include "../../error.h"

#include <stdlib.h>
#include <string.h>

const char ** vulkan_helper_get_required_extensions(uint32_t *extensionCount) {
    uint32_t glfwExtensionCount;
    const char **glfwExtensions;

    glfwExtensions = glfwGetRequiredInstanceExtensions(&glfwExtensionCount);

    uint32_t allExtensionsCount = glfwExtensionCount;

    #ifndef NDEBUG
    allExtensionsCount ++;
    #endif

    const char **extensions = malloc(sizeof(char *) * allExtensionsCount);

    int i;
    for (i = 0; i < glfwExtensionCount; i++) {
        extensions[i] = glfwExtensions[i];
    }

    #ifndef NDEBUG
    extensions[allExtensionsCount - 1] = VK_EXT_DEBUG_UTILS_EXTENSION_NAME;
    #endif

    *extensionCount = allExtensionsCount;
    return extensions;
}

void vulkan_helper_print_extensions() {
    uint32_t extensionPropertyCount;
    vkEnumerateInstanceExtensionProperties(NULL, &extensionPropertyCount, NULL);

    info("There are %d extensions supported", extensionPropertyCount);

    VkExtensionProperties *extensionProperties;
    extensionProperties = malloc(sizeof(VkExtensionProperties) * extensionPropertyCount);
    vkEnumerateInstanceExtensionProperties(NULL, &extensionPropertyCount, extensionProperties);

    int i;
    for (i = 0; i < extensionPropertyCount; i++) {
        info("\tExtension property %d: [%s]", i, extensionProperties[i].extensionName);
    }

    free(extensionProperties);
}

bool vulkan_helper_check_required_extensions(const char **extensions, int extensionCount) {
    int i, j, found;
    uint32_t extensionPropertyCount;
    vkEnumerateInstanceExtensionProperties(NULL, &extensionPropertyCount, NULL);

    info("There are %d extensions supported", extensionPropertyCount);

    VkExtensionProperties *extensionProperties;
    extensionProperties = malloc(sizeof(VkExtensionProperties) * extensionPropertyCount);
    vkEnumerateInstanceExtensionProperties(NULL, &extensionPropertyCount, extensionProperties);

    for (i = 0; i < extensionCount; i++) {
        found = 0;
        for (j = 0; j < extensionPropertyCount; j++) {
            if (strcmp(extensions[i], extensionProperties[j].extensionName) == 0) {
                found = 1;
                break;
            }
        }

        if (!found) {
            break;
        }
    }

    free(extensionProperties);
    return found;
}