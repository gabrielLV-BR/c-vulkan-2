#if !defined(__vulkan_helper_extensions_h__)
#define __vulkan_helper_extensions_h__

#include <stdbool.h>
#include "include.h"

void vulkan_helper_print_extensions();
bool vulkan_helper_check_required_extensions(const char **extensions, int extensionCount);
const char** vulkan_helper_get_required_extensions(uint32_t *extensionCount);

#endif // __vulkan_helper_extensions_h__
