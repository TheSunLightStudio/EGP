#include <EGP/SFMLWindow.hpp>

namespace EGP::window {
  void SFMLWindow::createImpl() {
    // TODO
  }

  void SFMLWindow::destroyImpl() {
    // TODO
  }

  void SFMLWindow::pollEventsImpl() {
    // TODO
  }

  bool SFMLWindow::shouldCloseImpl() const {
    return m_window.has_value() ? m_window->isOpen() : true;
  }

  auto SFMLWindow::getNativeWindowHandleImpl() const {
    // TODO
  }
}
