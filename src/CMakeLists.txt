add_library(tgmap INTERFACE)
target_include_directories(tgmap INTERFACE ${CMAKE_CURRENT_SOURCE_DIR}/headers)
target_link_libraries(tgmap INTERFACE Td::TdStatic)

add_executable(mapper main.cpp)
target_link_libraries(mapper
    PRIVATE
    tgmap
    tgmapper::options
)
tgmapper_enable_clang_tidy(mapper)