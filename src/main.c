#include <stdlib.h>
#include <stdio.h>

#define GLFW_INCLUDE_VULKAN
#include "GLFW/glfw3.h"

#include "error.h"

#include "vulkan/renderer.h"

int main() {
    info("Initializing application");
    if (!glfwInit()) {
        error("There was an error initializing GLFW");
        return -1;
    }

    if (!glfwVulkanSupported()) {
        error("Vulkan is not supported");
        return -1;
    }

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 1);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
    GLFWwindow *window = glfwCreateWindow(500, 500, "Learning Vulkan Again", NULL, NULL);

    if (!window) {
        error("Could not initialize window");
        return -1;
    }

    vulkan_renderer renderer;

    if (!vulkan_renderer_init(&renderer, window)) {
        error("Error initializing vulkan renderer.");
        // theoretically we should clean up GLFW
        return -1;
    }

    while (!glfwWindowShouldClose(window)) {
        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    info("Cleaning up");

    vulkan_renderer_destroy(&renderer);

    glfwDestroyWindow(window);
    glfwTerminate();

    return 0;
}