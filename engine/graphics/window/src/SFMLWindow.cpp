#include <EGP/SFMLWindow.hpp>

namespace EGP::window {

/// \brief 创建SFML窗口
void SFMLWindow::createImpl() {
  m_window = sf::WindowBase(sf::VideoMode({800, 600}), m_applicationName,
                            sf::Style::Default);
}

/// \brief 检查窗口是否打开
/// \return 如果窗口打开则返回 true，否则返回 false。
bool SFMLWindow::isOpenImpl() const {
  return m_window.has_value() ? m_window->isOpen() : false;
}

/// \brief 获取原生窗口句柄
/// \return 原生窗口句柄
auto SFMLWindow::getNativeWindowHandleImpl() const {
  return m_window.has_value() ? m_window->getNativeHandle()
                              : sf::WindowHandle{};
}

/// \brief 获取帧缓冲区的大小
/// \return 一个包含帧缓冲区宽度和高度的 `std::pair<uint32_t, uint32_t>` 对象
std::pair<uint32_t, uint32_t> SFMLWindow::getFramebufferSize() {
  if (!m_window.has_value()) {
    throw std::runtime_error("SFMLWindow: window is not created");
  }
  return std::make_pair(m_window->getSize().x, m_window->getSize().y);
}

/// \brief 创建 Vulkan 表面
/// \param instance Vulkan 实例
/// \return 创建的 Vulkan 表面
VkSurfaceKHR SFMLWindow::createSurface(VkInstance instance) {
  if (!m_window.has_value()) {
    throw std::runtime_error("SFMLWindow: window is not created");
  }
  VkSurfaceKHR surface = nullptr;
  if (!m_window->createVulkanSurface(instance, surface)) {
    throw std::runtime_error("SFMLWindow: failed to create Vulkan surface");
  }
  return surface;
}

/// \brief 设置应用程序名称
/// \param applicationName 要设置的应用程序名称
/// \return SFMLWindow对象的左值引用
SFMLWindow& SFMLWindow::setApplicationName(std::string applicationName) {
  m_applicationName = std::move(applicationName);
  return *this;
}

/// \brief 将 SFML 键映射到 EGP 键
/// \param key SFML 键
/// \return 对应的 EGP 键
EGP::KeyEvent SFMLWindow::mapSFMLKeyToEGPKey(sf::Keyboard::Key key) {
  switch (key) {
    // 字母键
    case sf::Keyboard::Key::A:
      return EGP::KeyEvent::A;
    case sf::Keyboard::Key::B:
      return EGP::KeyEvent::B;
    case sf::Keyboard::Key::C:
      return EGP::KeyEvent::C;
    case sf::Keyboard::Key::D:
      return EGP::KeyEvent::D;
    case sf::Keyboard::Key::E:
      return EGP::KeyEvent::E;
    case sf::Keyboard::Key::F:
      return EGP::KeyEvent::F;
    case sf::Keyboard::Key::G:
      return EGP::KeyEvent::G;
    case sf::Keyboard::Key::H:
      return EGP::KeyEvent::H;
    case sf::Keyboard::Key::I:
      return EGP::KeyEvent::I;
    case sf::Keyboard::Key::J:
      return EGP::KeyEvent::J;
    case sf::Keyboard::Key::K:
      return EGP::KeyEvent::K;
    case sf::Keyboard::Key::L:
      return EGP::KeyEvent::L;
    case sf::Keyboard::Key::M:
      return EGP::KeyEvent::M;
    case sf::Keyboard::Key::N:
      return EGP::KeyEvent::N;
    case sf::Keyboard::Key::O:
      return EGP::KeyEvent::O;
    case sf::Keyboard::Key::P:
      return EGP::KeyEvent::P;
    case sf::Keyboard::Key::Q:
      return EGP::KeyEvent::Q;
    case sf::Keyboard::Key::R:
      return EGP::KeyEvent::R;
    case sf::Keyboard::Key::S:
      return EGP::KeyEvent::S;
    case sf::Keyboard::Key::T:
      return EGP::KeyEvent::T;
    case sf::Keyboard::Key::U:
      return EGP::KeyEvent::U;
    case sf::Keyboard::Key::V:
      return EGP::KeyEvent::V;
    case sf::Keyboard::Key::W:
      return EGP::KeyEvent::W;
    case sf::Keyboard::Key::X:
      return EGP::KeyEvent::X;
    case sf::Keyboard::Key::Y:
      return EGP::KeyEvent::Y;
    case sf::Keyboard::Key::Z:
      return EGP::KeyEvent::Z;

    // 数字键
    case sf::Keyboard::Key::Num0:
      return EGP::KeyEvent::Num0;
    case sf::Keyboard::Key::Num1:
      return EGP::KeyEvent::Num1;
    case sf::Keyboard::Key::Num2:
      return EGP::KeyEvent::Num2;
    case sf::Keyboard::Key::Num3:
      return EGP::KeyEvent::Num3;
    case sf::Keyboard::Key::Num4:
      return EGP::KeyEvent::Num4;
    case sf::Keyboard::Key::Num5:
      return EGP::KeyEvent::Num5;
    case sf::Keyboard::Key::Num6:
      return EGP::KeyEvent::Num6;
    case sf::Keyboard::Key::Num7:
      return EGP::KeyEvent::Num7;
    case sf::Keyboard::Key::Num8:
      return EGP::KeyEvent::Num8;
    case sf::Keyboard::Key::Num9:
      return EGP::KeyEvent::Num9;

    // 功能键与特殊键
    case sf::Keyboard::Key::Escape:
      return EGP::KeyEvent::Escape;
    case sf::Keyboard::Key::Space:
      return EGP::KeyEvent::Space;
    case sf::Keyboard::Key::Enter:
      return EGP::KeyEvent::Enter;
    case sf::Keyboard::Key::Backspace:
      return EGP::KeyEvent::Backspace;
    case sf::Keyboard::Key::Tab:
      return EGP::KeyEvent::Tab;

    // 方向键
    case sf::Keyboard::Key::Left:
      return EGP::KeyEvent::Left;
    case sf::Keyboard::Key::Right:
      return EGP::KeyEvent::Right;
    case sf::Keyboard::Key::Up:
      return EGP::KeyEvent::Up;
    case sf::Keyboard::Key::Down:
      return EGP::KeyEvent::Down;

    // F1-F12
    case sf::Keyboard::Key::F1:
      return EGP::KeyEvent::F1;
    case sf::Keyboard::Key::F2:
      return EGP::KeyEvent::F2;
    case sf::Keyboard::Key::F3:
      return EGP::KeyEvent::F3;
    case sf::Keyboard::Key::F4:
      return EGP::KeyEvent::F4;
    case sf::Keyboard::Key::F5:
      return EGP::KeyEvent::F5;
    case sf::Keyboard::Key::F6:
      return EGP::KeyEvent::F6;
    case sf::Keyboard::Key::F7:
      return EGP::KeyEvent::F7;
    case sf::Keyboard::Key::F8:
      return EGP::KeyEvent::F8;
    case sf::Keyboard::Key::F9:
      return EGP::KeyEvent::F9;
    case sf::Keyboard::Key::F10:
      return EGP::KeyEvent::F10;
    case sf::Keyboard::Key::F11:
      return EGP::KeyEvent::F11;
    case sf::Keyboard::Key::F12:
      return EGP::KeyEvent::F12;

    // 默认情况
    default:
      return EGP::KeyEvent::Unknown;
  }
}

}  // namespace EGP::window
