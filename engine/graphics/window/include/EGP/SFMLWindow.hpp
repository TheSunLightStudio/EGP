#pragma once
#include <EGP/Window.hpp>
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
  VkSurfaceKHR createSurface(VkInstance instance);
  std::pair<uint32_t, uint32_t> getFramebufferSize();
  bool shouldCloseImpl() const;
  auto getNativeWindowHandleImpl() const;
  ~SFMLWindow() = default;
};

}  // namespace EGP::window
