cmake_minimum_required(VERSION 3.10)
project(MyProject)

# 设置C和C++标准
set(CMAKE_C_STANDARD 23)
set(CMAKE_C_STANDARD_REQUIRED ON)
set(CMAKE_CXX_STANDARD 11)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# 设置输出目录
set(CMAKE_ARCHIVE_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/archive)
set(CMAKE_LIBRARY_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/library)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_BINARY_DIR}/runtime)

# 递归查找所有C和C++源文件
file(GLOB_RECURSE sources "*.c" "*.cpp")

# 排除 build 目录里的文件
list(FILTER sources EXCLUDE REGEX ".*/cmake-build-.*/.*")

foreach(source IN LISTS sources)
    # 提取无扩展名的文件名
    get_filename_component(exe_name ${source} NAME_WE)
    # 生成合法目标名：把空格、斜杠等非法字符替换成下划线
    string(REGEX REPLACE "[^A-Za-z0-9_]" "_" target_name ${exe_name})
    # 添加可执行目标
    add_executable(${target_name} ${source})
    # 输出提示信息
    message("-- Building ${source} -> runtime/${target_name}")
endforeach()