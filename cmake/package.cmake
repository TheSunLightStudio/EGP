include(FetchContent)

include(${CMAKE_CURRENT_LIST_DIR}/packages/nlohmann_json.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/sfml.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/googletest.cmake)

# 大型第三方库
include(${CMAKE_CURRENT_LIST_DIR}/packages/slang.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/vulkan.cmake)
include(${CMAKE_CURRENT_LIST_DIR}/packages/opencv.cmake)
