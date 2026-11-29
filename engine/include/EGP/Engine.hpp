#pragma once
#include <EGP/Config.hpp>
#include <EGP/SFMLWindow.hpp>
#include <EGP/VulkanRenderer.hpp>
#include <optional>

namespace EGP {
class Engine {
  std::optional<window::SFMLWindow> m_window = std::nullopt;
  std::optional<VulkanRenderer> m_renderer = std::nullopt;

 public:
  void init() {
    VulkanRenderer::makeInstance([]() -> const std::vector<const char*> {
      return sf::Vulkan::getGraphicsRequiredInstanceExtensions();
    });
    m_window->create();
    m_renderer.emplace(
        [this]() -> std::pair<std::uint32_t, std::uint32_t> {
          return m_window->getFramebufferSize();
        },
        [this]() -> vk::SurfaceKHR {
          return m_window->createSurface(
              static_cast<VkInstance>(m_renderer->getVkInstance()));
        });
  }
};
}  // namespace EGP
