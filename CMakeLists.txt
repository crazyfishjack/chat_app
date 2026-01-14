cmake_minimum_required(VERSION 3.10)

# 项目名称和版本
project(ChatApp VERSION 1.0.0 LANGUAGES CXX)

# 设置C++标准
set(CMAKE_CXX_STANDARD 14)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# 查找Qt5组件（添加Qt5Sql支持）
find_package(Qt5 COMPONENTS Widgets Core Gui Sql REQUIRED)

# 设置自动处理MOC、UIC和RCC文件
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTORCC ON)

# 查找MySQL依赖
find_package(MySQL REQUIRED)

# 尝试使用pkg-config查找hiredis
find_package(PkgConfig QUIET)
if(PkgConfig_FOUND)
    pkg_check_modules(HIREDIS QUIET hiredis)
endif()

# 如果没有找到hiredis，使用ExternalProject下载和编译
if(NOT HIREDIS_FOUND)
    include(ExternalProject)
    
    # 设置hiredis的安装目录
    set(HIREDIS_INSTALL_DIR ${CMAKE_BINARY_DIR}/hiredis-install)
    set(HIREDIS_INCLUDE_DIRS ${HIREDIS_INSTALL_DIR}/include)
    set(HIREDIS_LIBRARIES ${HIREDIS_INSTALL_DIR}/lib/libhiredis.a)
    
    # 下载、编译和安装hiredis
    ExternalProject_Add(
        hiredis
        GIT_REPOSITORY https://github.com/redis/hiredis.git
        GIT_TAG v1.2.0
        GIT_SHALLOW TRUE
        CMAKE_ARGS
            -DCMAKE_INSTALL_PREFIX=${HIREDIS_INSTALL_DIR}
            -DCMAKE_BUILD_TYPE=${CMAKE_BUILD_TYPE}
        BUILD_BYPRODUCTS ${HIREDIS_LIBRARIES}
    )
    
    # 创建hiredis的导入目标
    add_library(hiredis::hiredis STATIC IMPORTED)
    set_target_properties(hiredis::hiredis PROPERTIES
        IMPORTED_LOCATION ${HIREDIS_LIBRARIES}
        INTERFACE_INCLUDE_DIRECTORIES ${HIREDIS_INCLUDE_DIRS}
    )
    
    # 确保hiredis在主项目之前编译
    add_dependencies(hiredis::hiredis hiredis)
endif()

# 设置源文件目录
set(SRC_DIR ${CMAKE_SOURCE_DIR}/src)
set(INCLUDE_DIR ${CMAKE_SOURCE_DIR}/include)
set(UI_DIR ${CMAKE_SOURCE_DIR}/ui)
set(RESOURCE_DIR ${CMAKE_SOURCE_DIR}/resources)

# 收集源文件
file(GLOB_RECURSE SOURCES "${SRC_DIR}/*.cpp")
file(GLOB_RECURSE HEADERS "${INCLUDE_DIR}/*.h")
file(GLOB_RECURSE UI_FILES "${UI_DIR}/*.ui")
file(GLOB_RECURSE RESOURCES "${RESOURCE_DIR}/*.qrc")

# 添加可执行文件
add_executable(chat_app
    ${SOURCES}
    ${HEADERS}
    ${UI_FILES}
    ${RESOURCES}
)

# 包含目录
target_include_directories(chat_app PRIVATE ${INCLUDE_DIR})

# 包含MySQL头文件
target_include_directories(chat_app PRIVATE ${MYSQL_INCLUDE_DIR})

# 包含hiredis头文件
target_include_directories(chat_app PRIVATE ${HIREDIS_INCLUDE_DIRS})

# 链接Qt5库、MySQL库和hiredis库
target_link_libraries(chat_app PRIVATE 
    Qt5::Widgets 
    Qt5::Core 
    Qt5::Gui 
    Qt5::Sql
    ${MYSQL_LIBRARIES}
)

# 链接hiredis库
if(HIREDIS_FOUND)
    target_link_libraries(chat_app PRIVATE ${HIREDIS_LIBRARIES})
else()
    target_link_libraries(chat_app PRIVATE hiredis::hiredis)
    add_dependencies(chat_app hiredis)
endif()

# 设置输出目录
set_target_properties(chat_app PROPERTIES
    RUNTIME_OUTPUT_DIRECTORY ${CMAKE_SOURCE_DIR}/build
    RUNTIME_OUTPUT_DIRECTORY_DEBUG ${CMAKE_SOURCE_DIR}/build
    RUNTIME_OUTPUT_DIRECTORY_RELEASE ${CMAKE_SOURCE_DIR}/build
)

# 在Windows下，确保Qt DLL被复制到可执行文件目录
if(WIN32)
    # 为Release构建添加Qt DLL复制命令
    add_custom_command(TARGET chat_app POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        $<TARGET_FILE:Qt5::Widgets>
        $<TARGET_FILE:Qt5::Core>
        $<TARGET_FILE:Qt5::Gui>
        $<TARGET_FILE_DIR:chat_app>
    )
endif()
