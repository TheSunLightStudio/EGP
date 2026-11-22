#pragma once
#include <EGP/Renderer.hpp>
#include <vulkan/vulkan.hpp>
#include <vulkan/vulkan_raii.hpp>

namespace EGP {

class VulkanRenderer : public impl::renderer::Renderer {
  vk::raii::Context m_context;
  vk::raii::Instance m_instance = nullptr;
  vk::raii::PhysicalDevice m_physicalDevice = nullptr;
  vk::raii::Device m_device = nullptr;
  vk::raii::Queue m_graphicsQueue = nullptr;
  vk::raii::Queue m_presentQueue = nullptr;
  vk::raii::SurfaceKHR m_surface = nullptr;

 public:
  VulkanRenderer() = default;
  VulkanRenderer(const VulkanRenderer&) = delete;
  VulkanRenderer& operator=(const VulkanRenderer&) = delete;
  VulkanRenderer(VulkanRenderer&&) noexcept;
  VulkanRenderer& operator=(const VulkanRenderer&&) noexcept;
  ~VulkanRenderer();

  VulkanRenderer& initContextImpl();
  VulkanRenderer& setSurfaceImpl(vk::SurfaceKHR surface);
};
}  // namespace EGP
