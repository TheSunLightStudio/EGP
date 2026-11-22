set(EGP_GRAPHICS_API_CHOICE "Vulkan" CACHE STRING "Graphics API choices")

egp_collect_source(EGP_VULKAN_RENDERER_SOURCE)
add_library(EGP_VulkanRenderer ${EGP_VULKAN_RENDERER_SOURCE})
add_library(EGP::VulkanRenderer ALIAS EGP_VulkanRenderer)

target_link_libraries(
    EGP_VulkanRenderer
    PUBLIC EGP::core EGP::Vulkan EGP::common
)
target_include_directories(
    EGP_VulkanRenderer
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)
