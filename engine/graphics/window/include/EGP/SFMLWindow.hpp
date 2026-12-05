#pragma once
#include <EGP/Window.hpp>
#include <EGP/KeyCode.hpp>
#include <EGP/Event.hpp>
#include <SFML/Window/Event.hpp>
#include <SFML/Window/VideoMode.hpp>
#include <SFML/Window/Vulkan.hpp>
#include <SFML/Window/WindowBase.hpp>
#include <optional>
#include <utility>

namespace EGP::window {
class SFMLWindow : public impl::window::WindowBase<SFMLWindow> {
  std::optional<sf::WindowBase> m_window = std::nullopt;
  std::string m_applicationName = "Application";

 public:
  void createImpl();
  bool isOpenImpl() const;
  std::optional<EGP::Event> pollEventImpl();
  auto close() { m_window->close(); }
  VkSurfaceKHR createSurface(VkInstance instance);
  std::pair<uint32_t, uint32_t> getFramebufferSize();

  auto getNativeWindowHandleImpl() const;
  ~SFMLWindow() = default;

  SFMLWindow& setApplicationName(std::string applicationName);

  static KeyCode mapSFMLKeyToEGPKey(sf::Keyboard::Key key);
  static std::optional<EGP::Event> mapSFMLEventToEGPEvent(
      const sf::Event& event);
};

}  // namespace EGP::window
