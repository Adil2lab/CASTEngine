#pragma once

#include "cast/core/Unit.hpp"

namespace cast {

class VulkanRenderer : public Unit {
public:
    VulkanRenderer();
    ~VulkanRenderer() override;

    void step() override;

private:
    void initVulkan();
    void createSwapchain();
    void createSyncPrimitives();
    
    // Dynamic Rendering support (Vulkan 1.3/1.4)
    void renderFrame();

    // Synchronization
    // Manual management as requested
};

} // namespace cast
