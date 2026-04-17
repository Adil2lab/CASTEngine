/**
 * @file VulkanRenderer.hpp
 * @brief Vulkan 1.4 graphics renderer unit.
 */

#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

/**
 * @class VulkanRenderer
 * @brief High-performance renderer utilizing Vulkan 1.4 for F1 simulation.
 * 
 * Optimized for Intel HD 620 integrated graphics, this renderer uses 
 * Dynamic Rendering to minimize boilerplate and a Forward+ path to
 * maximize performance on UMA architectures.
 */
class VulkanRenderer : public Unit {
public:
    /**
     * @brief Constructs the renderer and initiates Vulkan bootstrap.
     */
    VulkanRenderer();

    /**
     * @brief Destructor ensures manual cleanup of all Vulkan resources.
     */
    ~VulkanRenderer() override;

    /**
     * @brief Executes a rendering step.
     */
    void step() override;

private:
    /**
     * @brief Initializes the Vulkan instance, physical device, and logical device.
     */
    void initVulkan();

    /**
     * @brief Manually creates and manages the swapchain.
     */
    void createSwapchain();

    /**
     * @brief Initializes fences and semaphores for GPU-CPU synchronization.
     */
    void createSyncPrimitives();
    
    /**
     * @brief Submits a frame for rendering using Vulkan 1.4 Dynamic Rendering.
     */
    void renderFrame();
};

} // namespace cast
