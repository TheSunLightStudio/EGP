#pragma once

namespace EGP::config {

#ifdef NDEBUG
inline constexpr bool is_debug = false;
#else
inline constexpr bool is_debug = true;
#endif

}  // namespace EGP::config
