add_library(tgmap
    ChannelGraph.cpp        headers/ChannelGraph.hpp
    ChannelNode.cpp         headers/ChannelNode.hpp
    ChannelConnection.cpp   headers/ChannelConnection.hpp
)

target_include_directories(tgmap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR}/headers)
target_link_directories(tgmap PUBLIC ${CMAKE_CURRENT_SOURCE_DIR})

add_executable(mapper)
target_sources(mapper
    PRIVATE
    main.cpp
)
target_compile_features(mapper PUBLIC cxx_std_20)

add_subdirectory(td)

target_link_libraries(mapper
    PRIVATE
    tgmap
    Td::TdStatic
)