#include <EGP/Engine.hpp>
#include <type_traits>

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
  m_renderer->initContext();
}

void Engine::loop() {
  while (m_window.has_value() && m_window->isOpen()) {
    while (const std::optional<EGP::Event> event = m_window->pollEvent()) {
      std::visit(
          [this](const auto& e) {
            using T = std::decay_t<decltype(e)>;
            if constexpr (std::is_same_v<T, EGP::WindowClosed>) {
              m_window->close();
            } else if constexpr (std::is_same_v<T, EGP::TextInput>) {
              if (is_ui_mode) {
                // TODO: 将 e.codepoint 传递给 UI 输入框组件
              }
            } else if constexpr (std::is_same_v<T, EGP::KeyPressed>) {
              if (e.key != EGP::KeyCode::Unknown) {
                dispatchKey(e.key);
              }
            }
          },
          *event);
    }
  }
}

void Engine::dispatchKey(EGP::KeyCode key) {
  auto uiIt = m_uiCallbacks.find(key);
  if (uiIt != m_uiCallbacks.end()) {
    for (const auto& callback : uiIt->second) {
      if (callback() == EventResult::Handled) {
        return;
      }
    }
  }

  auto viewportIt = m_viewportCallbacks.find(key);
  if (viewportIt != m_viewportCallbacks.end()) {
    for (const auto& callback : viewportIt->second) {
      if (callback() == EventResult::Handled) {
        return;
      }
    }
  }
}

}  // namespace EGP
