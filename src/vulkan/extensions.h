#if !defined(__vulkan_extensions_h__)
#define __vulkan_extensions_h__

#include <stdbool.h>
#include "include.h"

void vulkan_print_extensions();
bool vulkan_check_required_extensions(const char **extensions, int extensionCount);
const char** vulkan_get_required_extensions(uint32_t *extensionCount);

#endif // __vulkan_extensions_h__
