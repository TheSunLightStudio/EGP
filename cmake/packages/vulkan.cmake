find_package(Vulkan QUIET)
add_library(EGP_Vulkan INTERFACE)
add_library(EGP::Vulkan ALIAS EGP_Vulkan)
if(NOT Vulkan_FOUND)
    FetchContent_Declare(
        Vulkan-Headers
        GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Headers.git
        GIT_TAG vulkan-sdk-1.4.363.0
        GIT_SHALLOW TRUE
    )
    FetchContent_Declare(
        Vulkan-Loader
        GIT_REPOSITORY https://github.com/KhronosGroup/Vulkan-Loader.git
        GIT_TAG vulkan-sdk-1.4.363.0
        GIT_SHALLOW TRUE
    )
    set(PROJECT_IS_TOP_LEVEL OFF)
    FetchContent_MakeAvailable(Vulkan-Headers Vulkan-Loader)
    target_link_libraries(EGP_Vulkan INTERFACE Vulkan::Headers Vulkan::Loader)
else()
    target_link_libraries(EGP_Vulkan INTERFACE Vulkan::Vulkan)
    target_compile_definitions(EGP_Vulkan INTERFACE EGP_VULKAN_FOUND)
endif()
