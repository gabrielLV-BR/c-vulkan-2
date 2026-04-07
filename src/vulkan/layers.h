#if !defined(__vulkan_layers_h__)
#define __vulkan_layers_h__

#include <stdbool.h>

void vulkan_print_layers();
bool vulkan_check_required_layers(const char **layers, int layerCount);

#endif // __vulkan_layers_h__
