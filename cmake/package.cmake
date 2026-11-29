include(FetchContent)

include(${CMAKE_CURRENT_LIST_DIR}/packages/nlohmann_json.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/sfml.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/googletest.cmake)

# 大型第三方库
include(${CMAKE_CURRENT_LIST_DIR}/packages/opencv.cmake)

# Graphics libraries
set(ENABLE_GLSLANG_BINARIES OFF)
set(SHADERC_SKIP_EXECUTABLES ON)
set(SPIRV_SKIP_EXECUTABLES ON)
include(${CMAKE_CURRENT_LIST_DIR}/packages/spirv_headers.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/spirv_tools.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/glslang.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/shaderc.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/vulkan.cmake)
