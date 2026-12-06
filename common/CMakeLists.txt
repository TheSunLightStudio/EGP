add_library(EGP_common INTERFACE)
add_library(EGP::common ALIAS EGP_common)
target_include_directories(
    EGP_common
    INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/include
)
