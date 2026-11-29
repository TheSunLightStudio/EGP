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
  Engine() {
    VulkanRenderer::makeInstance([]() -> const std::vector<const char*> {
      auto extensions = sf::Vulkan::getGraphicsRequiredInstanceExtensions();
        if (EGP::config::is_debug) {
          extensions.push_back(vk::EXTDebugUtilsExtensionName);
        }
        return extensions;
    });
    m_window.emplace();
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

  void loop() {
    while (m_window->isOpen()) {
      // Handle events
      while (const std::optional<sf::Event> event = m_window->pollEvent()) {
          if (event->is<sf::Event::Closed>()) {
              m_window->close();
          }
      }

      // Render frame
    }
  }
};
}  // namespace EGP
