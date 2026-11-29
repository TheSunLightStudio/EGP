#include <EGP/SFMLWindow.hpp>

namespace EGP::window {
void SFMLWindow::createImpl() {
  m_window = sf::WindowBase(sf::VideoMode({800, 600}), m_applicationName,
                            sf::Style::Default);
}

bool SFMLWindow::isOpenImpl() const {
  return m_window.has_value() ? m_window->isOpen() : true;
}

auto SFMLWindow::getNativeWindowHandleImpl() const {
  return m_window.has_value() ? m_window->getNativeHandle()
                              : sf::WindowHandle{};
}

std::pair<uint32_t, uint32_t> EGP::window::SFMLWindow::getFramebufferSize() {
  if (!m_window.has_value()) {
    throw std::runtime_error("SFMLWindow: window is not created");
  }
  return std::make_pair(m_window->getSize().x, m_window->getSize().y);
}

VkSurfaceKHR EGP::window::SFMLWindow::createSurface(VkInstance instance) {
  if (!m_window.has_value()) {
    throw std::runtime_error("SFMLWindow: window is not created");
  }
  VkSurfaceKHR surface = nullptr;
  if (!m_window->createVulkanSurface(instance, surface)) {
    throw std::runtime_error("SFMLWindow: failed to create Vulkan surface");
  }
  return surface;
}

EGP::window::SFMLWindow& EGP::window::SFMLWindow::setApplicationName(
    std::string applicationName)  {
      m_applicationName = std::move(applicationName);
      return *this;
    }

}  // namespace EGP::window
