cmake_minimum_required(VERSION 3.16)
project(CMakeIncludeSrcDemo)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# logging 模块
add_subdirectory(third_party/logging)

# 业务源码
set(SRC_FILES
    src/main.cpp
)

# 导出 compile_commands.json
set(CMAKE_EXPORT_COMPILE_COMMANDS ON)

add_executable(app ${SRC_FILES})

# 业务自己的头文件
target_include_directories(app
    PRIVATE
        ${CMAKE_CURRENT_SOURCE_DIR}/include
)

# 链接 logging（它自己会处理 pthread）
target_link_libraries(app
    PRIVATE
        logging
)
