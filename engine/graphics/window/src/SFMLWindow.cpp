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

/// \brief 轮询并转换为 EGP 事件
/// \return 如果存在事件返回对应的 EGP::Event，否则返回 std::nullopt
std::optional<EGP::Event> SFMLWindow::pollEventImpl() {
  const std::optional<sf::Event> event = m_window->pollEvent();
  return event.has_value() ? mapSFMLEventToEGPEvent(*event) : std::nullopt;
}

/// \brief 将 SFML 事件映射到 EGP 事件
/// \param event SFML 事件
/// \return 对应的 EGP 事件，若不关心该事件则返回 std::nullopt
std::optional<EGP::Event> SFMLWindow::mapSFMLEventToEGPEvent(
    const sf::Event& event) {
  if (event.is<sf::Event::Closed>()) {
    return EGP::WindowClosed{};
  }
  if (const auto* resized = event.getIf<sf::Event::Resized>()) {
    return EGP::WindowResized{resized->size.x, resized->size.y};
  }
  if (const auto* textEntered = event.getIf<sf::Event::TextEntered>()) {
    return EGP::TextInput{static_cast<char32_t>(textEntered->unicode)};
  }
  if (const auto* keyPress = event.getIf<sf::Event::KeyPressed>()) {
    return EGP::KeyPressed{mapSFMLKeyToEGPKey(keyPress->code), false};
  }
  return std::nullopt;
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
EGP::KeyCode SFMLWindow::mapSFMLKeyToEGPKey(sf::Keyboard::Key key) {
  switch (key) {
    // 字母键
    case sf::Keyboard::Key::A:
      return EGP::KeyCode::A;
    case sf::Keyboard::Key::B:
      return EGP::KeyCode::B;
    case sf::Keyboard::Key::C:
      return EGP::KeyCode::C;
    case sf::Keyboard::Key::D:
      return EGP::KeyCode::D;
    case sf::Keyboard::Key::E:
      return EGP::KeyCode::E;
    case sf::Keyboard::Key::F:
      return EGP::KeyCode::F;
    case sf::Keyboard::Key::G:
      return EGP::KeyCode::G;
    case sf::Keyboard::Key::H:
      return EGP::KeyCode::H;
    case sf::Keyboard::Key::I:
      return EGP::KeyCode::I;
    case sf::Keyboard::Key::J:
      return EGP::KeyCode::J;
    case sf::Keyboard::Key::K:
      return EGP::KeyCode::K;
    case sf::Keyboard::Key::L:
      return EGP::KeyCode::L;
    case sf::Keyboard::Key::M:
      return EGP::KeyCode::M;
    case sf::Keyboard::Key::N:
      return EGP::KeyCode::N;
    case sf::Keyboard::Key::O:
      return EGP::KeyCode::O;
    case sf::Keyboard::Key::P:
      return EGP::KeyCode::P;
    case sf::Keyboard::Key::Q:
      return EGP::KeyCode::Q;
    case sf::Keyboard::Key::R:
      return EGP::KeyCode::R;
    case sf::Keyboard::Key::S:
      return EGP::KeyCode::S;
    case sf::Keyboard::Key::T:
      return EGP::KeyCode::T;
    case sf::Keyboard::Key::U:
      return EGP::KeyCode::U;
    case sf::Keyboard::Key::V:
      return EGP::KeyCode::V;
    case sf::Keyboard::Key::W:
      return EGP::KeyCode::W;
    case sf::Keyboard::Key::X:
      return EGP::KeyCode::X;
    case sf::Keyboard::Key::Y:
      return EGP::KeyCode::Y;
    case sf::Keyboard::Key::Z:
      return EGP::KeyCode::Z;

    // 数字键
    case sf::Keyboard::Key::Num0:
      return EGP::KeyCode::Num0;
    case sf::Keyboard::Key::Num1:
      return EGP::KeyCode::Num1;
    case sf::Keyboard::Key::Num2:
      return EGP::KeyCode::Num2;
    case sf::Keyboard::Key::Num3:
      return EGP::KeyCode::Num3;
    case sf::Keyboard::Key::Num4:
      return EGP::KeyCode::Num4;
    case sf::Keyboard::Key::Num5:
      return EGP::KeyCode::Num5;
    case sf::Keyboard::Key::Num6:
      return EGP::KeyCode::Num6;
    case sf::Keyboard::Key::Num7:
      return EGP::KeyCode::Num7;
    case sf::Keyboard::Key::Num8:
      return EGP::KeyCode::Num8;
    case sf::Keyboard::Key::Num9:
      return EGP::KeyCode::Num9;

    // 功能键与特殊键
    case sf::Keyboard::Key::Escape:
      return EGP::KeyCode::Escape;
    case sf::Keyboard::Key::Space:
      return EGP::KeyCode::Space;
    case sf::Keyboard::Key::Enter:
      return EGP::KeyCode::Enter;
    case sf::Keyboard::Key::Backspace:
      return EGP::KeyCode::Backspace;
    case sf::Keyboard::Key::Tab:
      return EGP::KeyCode::Tab;

    // 方向键
    case sf::Keyboard::Key::Left:
      return EGP::KeyCode::Left;
    case sf::Keyboard::Key::Right:
      return EGP::KeyCode::Right;
    case sf::Keyboard::Key::Up:
      return EGP::KeyCode::Up;
    case sf::Keyboard::Key::Down:
      return EGP::KeyCode::Down;

    // F1-F12
    case sf::Keyboard::Key::F1:
      return EGP::KeyCode::F1;
    case sf::Keyboard::Key::F2:
      return EGP::KeyCode::F2;
    case sf::Keyboard::Key::F3:
      return EGP::KeyCode::F3;
    case sf::Keyboard::Key::F4:
      return EGP::KeyCode::F4;
    case sf::Keyboard::Key::F5:
      return EGP::KeyCode::F5;
    case sf::Keyboard::Key::F6:
      return EGP::KeyCode::F6;
    case sf::Keyboard::Key::F7:
      return EGP::KeyCode::F7;
    case sf::Keyboard::Key::F8:
      return EGP::KeyCode::F8;
    case sf::Keyboard::Key::F9:
      return EGP::KeyCode::F9;
    case sf::Keyboard::Key::F10:
      return EGP::KeyCode::F10;
    case sf::Keyboard::Key::F11:
      return EGP::KeyCode::F11;
    case sf::Keyboard::Key::F12:
      return EGP::KeyCode::F12;

    // 默认情况
    default:
      return EGP::KeyCode::Unknown;
  }
}

}  // namespace EGP::window
