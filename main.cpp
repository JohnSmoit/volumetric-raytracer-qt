#include <iostream>

#include <vulkan/vulkan.hpp>
#include <GLFW/glfw3.h>

template <typename T> 
T& unmove(T && fuck) { return fuck; }

class GraphicsContext {
public:
    VkDevice         m_dev;
    VkPhysicalDevice m_pdev;
};

class SurfaceHandler {
public:
    SurfaceHandler(GLFWwindow * p_win, VkSurfaceKHR p_surface, GraphicsContext & p_ctx);
    VkSwapchainKHR m_swapchain;
    VkSurfaceKHR   m_surface;
    
    GLFWwindow *   m_win;
};

SurfaceHandler::SurfaceHandler(GLFWwindow * p_win, VkSurfaceKHR p_surface, GraphicsContext & p_ctx) : m_win(p_win) {

    int width, height;
    glfwGetWindowSize(p_win, &width, &height);

    uint32_t count;
    vkGetPhysicalDeviceSurfaceFormatsKHR(p_ctx.m_pdev, p_surface, &count, NULL);

    VkSwapchainCreateInfoKHR swapchain_create_info = {
        .sType           = VK_STRUCTURE_TYPE_SWAPCHAIN_CREATE_INFO_KHR,
        .surface         = p_surface,
        .imageColorSpace = VK_COLORSPACE_SRGB_NONLINEAR_KHR,
        .imageExtent     = {
            .width  = static_cast<uint32_t>(width),
            .height = static_cast<uint32_t>(height),
        },
        .imageFormat = 
    }; 
    m_swapchain = vkCreateSwapchainKHR(ctx.m_dev, );
}

int main(int argc, char * argv[]) {
    GLFWwindow * win;

    assert(glfwInit());

    win = glfwCreateWindow(800, 600, "Shit", NULL, NULL);
    if (!win) {
        std::cerr << "Failed to create tah window\n";
        return -1;
    }

    for (; !glfwWindowShouldClose(win);) {
        glfwPollEvents();
    }

    vk::DebugUtilsMessengerEXT messenger;

    std::cout << "Creating instance\n";

    VkInstance inst;

    VkInstanceCreateInfo instance_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &unmove(VkApplicationInfo{
            .sType               = VK_STRUCTURE_TYPE_APPLICATION_INFO,
            .apiVersion          = VK_API_VERSION_1_3,
        }),
        .enabledLayerCount       = 1,
        .ppEnabledLayerNames     = unmove(std::array{
            "VK_LAYER_KHRONOS_validation",
        }).data(),
        .enabledExtensionCount   = 0,
        .ppEnabledExtensionNames = NULL,
    };

    auto res = vkCreateInstance(&instance_info, nullptr, &inst);

    if (res != VK_SUCCESS) {
        std::cerr << "Shit: " << vk::to_string(static_cast<vk::Result>(res)) <<  "\n";
        return -1;
    }

    std::cout << "Destroying instance\n";
    vkDestroyInstance(inst, nullptr);

    glfwDestroyWindow(win);
    glfwTerminate();

    return 0;
}
