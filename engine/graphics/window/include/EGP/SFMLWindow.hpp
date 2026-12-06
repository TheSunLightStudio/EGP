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
  friend class WindowBase<SFMLWindow>;
  std::optional<sf::WindowBase> m_window = std::nullopt;
  std::string m_applicationName = "Application";

  // implementation of the CRTP collection

  void createImpl();
  bool isOpenImpl() const;
  std::optional<EGP::Event> pollEventImpl();
  auto getNativeWindowHandleImpl() const;

 public:
   /// @brief 关闭窗口
   auto close() { m_window->close(); }

   /// @brief 创建Vulkan表面
   /// @param instance Vulkan实例
   VkSurfaceKHR createSurface(VkInstance instance);

   /// @brief 获取帧缓冲区大小
   std::pair<uint32_t, uint32_t> getFramebufferSize();

   ~SFMLWindow() = default;

   // setters

   SFMLWindow& setApplicationName(std::string applicationName);

   static KeyCode mapSFMLKeyToEGPKey(sf::Keyboard::Key key);
   static std::optional<EGP::Event> mapSFMLEventToEGPEvent(
       const sf::Event& event);

};

}  // namespace EGP::window
