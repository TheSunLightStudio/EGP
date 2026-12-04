#include <EGP/Engine.hpp>

namespace EGP {
Engine::Engine() {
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

void Engine::loop() {
  while (m_window.has_value() && m_window->isOpen()) {
    while (const std::optional<sf::Event> event = m_window->pollEvent()) {
      EGP::KeyEvent key{EGP::KeyEvent::Unknown};

      if (event->is<sf::Event::Closed>()) {
        m_window->close();
      } else if (const auto* textEntered =
                     event->getIf<sf::Event::TextEntered>()) {
        if (is_ui_mode) {
          // TODO: 将 textEntered->unicode 传递给 UI 输入框组件
        }
      } else if (const auto* keyPress = event->getIf<sf::Event::KeyPressed>()) {
        key = EGP::window::SFMLWindow::mapSFMLKeyToEGPKey(keyPress->code);
      }

      if (key != EGP::KeyEvent::Unknown) {
        if (!is_ui_mode) {  // 非UI模式时，触发
          auto it = m_viewportCallbacks.find(key);
          if (it != m_viewportCallbacks.end()) {
            for (const auto& callback : it->second) {
              callback();
            }
          }
        } else {
          auto it = m_uiCallbacks.find(key);
          if (it != m_uiCallbacks.end()) {
            for (const auto& callback : it->second) {
              callback();
            }
          }
        }
      }
    }
  }
}
}  // namespace EGP
