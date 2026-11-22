#pragma once
#include <EGP/Window.hpp>
#include <optional>
#include <SFML/Window/WindowBase.hpp>

namespace EGP::window {
  class SFMLWindow : public impl::window::WindowBase<SFMLWindow> {
    std::optional<sf::WindowBase> m_window = std::nullopt;
  public:
    void createImpl();
    void destroyImpl();
    void pollEventsImpl();
    bool shouldCloseImpl() const;
    auto getNativeWindowHandleImpl() const;
  };

}
