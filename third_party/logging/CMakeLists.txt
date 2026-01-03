add_library(logging
    src/Logger.cpp
    src/LogStream.cpp
    src/AsyncLogging.cpp
    src/LoggingManager.cpp
)

target_include_directories(logging
    PUBLIC
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(logging
    PUBLIC pthread
)