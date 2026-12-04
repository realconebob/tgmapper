add_library(tgmap STATIC
    ChannelGraph.cpp        headers/ChannelGraph.hpp
    ChannelNode.cpp         headers/ChannelNode.hpp
    ChannelConnection.cpp   headers/ChannelConnection.hpp
    
    headers/Helpers.hpp
)
target_include_directories(tgmap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/headers)
target_link_libraries(tgmap
    PUBLIC
    Td::TdStatic
    PRIVATE
    tgmapper::options
)
tgmapper_enable_clang_tidy(tgmap)

add_executable(mapper main.cpp)
target_link_libraries(mapper
    PRIVATE
    tgmap
    tgmapper::options
)
tgmapper_enable_clang_tidy(mapper)
