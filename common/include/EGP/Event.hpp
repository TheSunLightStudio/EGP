#pragma once
#include <EGP/KeyCode.hpp>
#include <cstdint>
#include <variant>

namespace EGP {
struct WindowClosed {};
struct WindowResized {
  uint32_t width, height;
};
struct KeyPressed {
  KeyCode key;
  bool repeat;
};
struct TextInput {
  char32_t codepoint;
};

using Event = std::variant<WindowClosed, WindowResized, KeyPressed, TextInput>;
enum class EventResult {
  Ignored,  // 继续传给下一个处理层
  Handled   // 已处理，停止向下传递
};
}  // namespace EGP
