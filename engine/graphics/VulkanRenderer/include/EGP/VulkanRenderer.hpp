#pragma once
#include <assert.h>

#include <EGP/Config.hpp>
#include <EGP/Renderer.hpp>
#include <algorithm>
#include <atomic>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <iostream>
#include <limits>
#include <memory>
#include <mutex>
#include <stdexcept>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace EGP {

class VulkanRenderer : public impl::renderer::Renderer {
  friend class Renderer;

 private:
  inline static vk::raii::Context context;
  inline static vk::raii::Instance instance = nullptr;
  inline static vk::raii::DebugUtilsMessengerEXT debugMessenger = nullptr;
  vk::raii::SurfaceKHR m_surface = nullptr;
  vk::raii::PhysicalDevice m_physicalDevice = nullptr;
  vk::raii::Device m_device = nullptr;
  vk::raii::Queue m_queue = nullptr;
  vk::raii::SwapchainKHR m_swapChain = nullptr;
  std::vector<vk::Image> m_swapChainImages;
  vk::SurfaceFormatKHR m_swapChainSurfaceFormat;
  vk::Extent2D m_swapChainExtent;
  std::vector<vk::raii::ImageView> m_swapChainImageViews;

  inline static std::once_flag instanceInitFlag;
  inline static std::atomic<bool> instanceInitialized{false};

  inline static std::function<const std::vector<const char*>()>
      getRequiredDeviceExtensionsFunction;

  VulkanRenderer& initContextImpl();
  VulkanRenderer& setSurfaceImpl(vk::SurfaceKHR surface);

 public:
  std::function<std::pair<std::uint32_t, std::uint32_t>()>
      getFramebufferSizeFunction;
  std::function<vk::SurfaceKHR()> getSurfaceFunction;

 private:
  static void createInstance();
  static void setupDebugMessenger();
  void createSurface();
  void pickPhysicalDevice();
  void createLogicalDevice();
  void createSwapChain();
  void createImageViews();
  bool isDeviceSuitable(vk::raii::PhysicalDevice const& physicalDevice);
  vk::Extent2D chooseSwapExtent(vk::SurfaceCapabilitiesKHR const& capabilities);
  static vk::SurfaceFormatKHR chooseSwapSurfaceFormat(
      const std::vector<vk::SurfaceFormatKHR>& availableFormats);
  static vk::PresentModeKHR chooseSwapPresentMode(
      std::vector<vk::PresentModeKHR> const& availablePresentModes);
  static uint32_t chooseSwapMinImageCount(
      vk::SurfaceCapabilitiesKHR const& surfaceCapabilities);

 public:
  /// @brief VulkanRenderer constructor
  /// @param getFramebufferSize function to get framebuffer size
  /// @param getSurface function to get Vulkan surface
  ///
  VulkanRenderer(std::function<std::pair<std::uint32_t, std::uint32_t>()>
                     getFramebufferSize,
                 std::function<vk::SurfaceKHR()> getSurface);

  /// @brief Make VulkanRenderer instance
  /// @param getRequiredDeviceExtensions function to get required device
  /// extensions
  ///
  static void makeInstance(std::function<const std::vector<const char*>()>
                               getRequiredDeviceExtensions);
  VulkanRenderer(const VulkanRenderer&) = delete;
  VulkanRenderer& operator=(const VulkanRenderer&) = delete;
  VulkanRenderer(VulkanRenderer&&) noexcept = delete;
  VulkanRenderer& operator=(const VulkanRenderer&&) noexcept = delete;
  ~VulkanRenderer() = default;

  VulkanRenderer& setFramebufferSizeGetter(
      std::function<std::pair<std::uint32_t, std::uint32_t>()> getter) {
    getFramebufferSizeFunction = std::move(getter);
    return *this;
  }
  static VkInstance getVkInstance() {
    return static_cast<VkInstance>(*instance);
  }
};
}  // namespace EGP
