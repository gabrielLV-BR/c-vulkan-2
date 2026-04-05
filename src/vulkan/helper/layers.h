#if !defined(__vulkan_helper_layers_h__)
#define __vulkan_helper_layers_h__

#include <stdbool.h>

void vulkan_helper_print_layers();
bool vulkan_helper_check_required_layers(const char **layers, int layerCount);

#endif // __vulkan_helper_layers_h__
