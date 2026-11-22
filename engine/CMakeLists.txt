add_subdirectory(graphics)

egp_collect_source(EGP_ENGINE_SOURCE)
add_library(EGP_engine ${EGP_ENGINE_SOURCE})
add_library(EGP::engine ALIAS EGP_engine)

target_link_libraries(EGP_engine PUBLIC EGP::core EGP::graphics)
target_include_directories(
    EGP_engine
    PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/include
)
