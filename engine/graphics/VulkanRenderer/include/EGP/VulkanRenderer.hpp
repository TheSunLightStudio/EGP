#pragma once
#include <assert.h>

#include <EGP/Config.hpp>
#include <EGP/Renderer.hpp>
#include <algorithm>
#include <cstdlib>
#include <cstring>
#include <functional>
#include <iostream>
#include <limits>
#include <memory>
#include <stdexcept>
#include <utility>
#include <vector>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace EGP {

class VulkanRenderer : public impl::renderer::Renderer {
 private:
  vk::raii::Context m_context;
  vk::raii::Instance m_instance = nullptr;
  vk::raii::DebugUtilsMessengerEXT m_debugMessenger = nullptr;
  vk::raii::SurfaceKHR m_surface = nullptr;
  vk::raii::PhysicalDevice m_physicalDevice = nullptr;
  vk::raii::Device m_device = nullptr;
  vk::raii::Queue m_queue = nullptr;
  vk::raii::SwapchainKHR m_swapChain = nullptr;
  std::vector<vk::Image> m_swapChainImages;
  vk::SurfaceFormatKHR m_swapChainSurfaceFormat;
  vk::Extent2D m_swapChainExtent;
  std::vector<vk::raii::ImageView> m_swapChainImageViews;

 public:
  std::function<std::vector<char*>()> m_getRequiredDeviceExtensions;
  std::function<std::pair<std::uint32_t, std::uint32_t>()> m_getFramebufferSize;
  std::function<vk::SurfaceKHR()> m_getSurface;

 private:
  void createInstance();
  void setupDebugMessenger();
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
  VulkanRenderer() = default;
  VulkanRenderer(const VulkanRenderer&) = delete;
  VulkanRenderer& operator=(const VulkanRenderer&) = delete;
  VulkanRenderer(VulkanRenderer&&) noexcept = delete;
  VulkanRenderer& operator=(const VulkanRenderer&&) noexcept = delete;
  ~VulkanRenderer() = default;

  VulkanRenderer& initContextImpl();
  VulkanRenderer& setSurfaceImpl(vk::SurfaceKHR surface);

  VulkanRenderer& setRequiredDeviceExtensionsGetter(
      std::function<std::vector<char*>()> getter) {
    m_getRequiredDeviceExtensions = std::move(getter);
    return *this;
  }

  VulkanRenderer& setFramebufferSizeGetter(
      std::function<std::pair<std::uint32_t, std::uint32_t>()> getter) {
    m_getFramebufferSize = std::move(getter);
    return *this;
  }
};
}  // namespace EGP
