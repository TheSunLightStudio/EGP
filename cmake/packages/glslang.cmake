FetchContent_Declare(
    glslang
    GIT_REPOSITORY https://github.com/KhronosGroup/glslang.git
    GIT_TAG        vulkan-sdk-1.4.363.0
    GIT_SHALLOW    TRUE
)
set(ENABLE_OPT ON CACHE BOOL "" FORCE) # 启用 SPIRV-Tools 优化
FetchContent_MakeAvailable(glslang)
