cmake_minimum_required(VERSION 3.30)
project(cashier_system)

# ==================== 编译器设置 ====================
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# ==================== Qt 路径配置 ====================
# 请根据您的 Qt 安装路径修改此配置
set(CMAKE_PREFIX_PATH "D:/application/QT/6.10.2/mingw_64")

# ==================== 查找 Qt 模块 ====================
find_package(Qt6 COMPONENTS
    Core
    Gui
    Widgets
    Sql
    REQUIRED
)

# ==================== 源文件列表 ====================

# Model 层源文件
set(MODEL_SOURCES
    models/DbModel.cpp
    models/Admin.h
    models/Customer.h
    models/Product.h
    models/Order.h
    models/OrderItem.h
)

# ViewModel 层源文件
set(VIEWMODEL_SOURCES
    viewmodels/CashierViewModel.cpp
)

# View 层源文件
set(VIEW_SOURCES
    views/LoginDialog.cpp
    views/MainWindow.cpp
    views/CustomerWidget.cpp
    views/ProductWidget.cpp
    views/OrderWidget.cpp
)

# 工具类源文件
set(UTIL_SOURCES
    utils/DbConfig.h
)

# 所有源文件
set(ALL_SOURCES
    main.cpp
    ${MODEL_SOURCES}
    ${VIEWMODEL_SOURCES}
    ${VIEW_SOURCES}
    ${UTIL_SOURCES}
)

# ==================== 创建可执行文件 ====================
add_executable(${PROJECT_NAME} ${ALL_SOURCES})

# ==================== 包含目录 ====================
target_include_directories(${PROJECT_NAME} PRIVATE
    ${CMAKE_CURRENT_SOURCE_DIR}
    ${CMAKE_CURRENT_SOURCE_DIR}/models
    ${CMAKE_CURRENT_SOURCE_DIR}/viewmodels
    ${CMAKE_CURRENT_SOURCE_DIR}/views
    ${CMAKE_CURRENT_SOURCE_DIR}/utils
)

# ==================== 链接 Qt 库 ====================
target_link_libraries(${PROJECT_NAME}
    Qt::Core
    Qt::Gui
    Qt::Widgets
    Qt::Sql
)

# ==================== Windows 平台配置 ====================
if(WIN32 AND NOT DEFINED CMAKE_TOOLCHAIN_FILE)
    # 调试后缀
    set(DEBUG_SUFFIX)
    if(MSVC AND CMAKE_BUILD_TYPE MATCHES "Debug")
        set(DEBUG_SUFFIX "d")
    endif()
    
    # 查找 Qt 安装路径
    set(QT_INSTALL_PATH "${CMAKE_PREFIX_PATH}")
    if(NOT EXISTS "${QT_INSTALL_PATH}/bin")
        set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        if(NOT EXISTS "${QT_INSTALL_PATH}/bin")
            set(QT_INSTALL_PATH "${QT_INSTALL_PATH}/..")
        endif()
    endif()
    
    # 复制 Qt 平台插件
    if(EXISTS "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
        )
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${QT_INSTALL_PATH}/plugins/platforms/qwindows${DEBUG_SUFFIX}.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/platforms/"
        )
    endif()
    
    # 复制 Qt 动态库
    foreach(QT_LIB Core Gui Widgets Sql)
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E copy
            "${QT_INSTALL_PATH}/bin/Qt6${QT_LIB}${DEBUG_SUFFIX}.dll"
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>"
        )
    endforeach()
    
    # 复制 SQL 驱动（SQLite、MySQL 等）
    if(EXISTS "${QT_INSTALL_PATH}/plugins/sqldrivers")
        add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND ${CMAKE_COMMAND} -E make_directory
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/sqldrivers/"
        )
        # 复制所有 SQL 驱动
        file(GLOB SQL_DRIVERS "${QT_INSTALL_PATH}/plugins/sqldrivers/*.dll")
        foreach(SQL_DRIVER ${SQL_DRIVERS})
            add_custom_command(TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E copy
                "${SQL_DRIVER}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/plugins/sqldrivers/"
            )
        endforeach()
        message(STATUS "找到 SQL 驱动: ${SQL_DRIVERS}")
    else()
        message(WARNING "未找到 SQL 驱动目录: ${QT_INSTALL_PATH}/plugins/sqldrivers")
    endif()
endif()

# ==================== 编译选项 ====================
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE
        /W3           # 警告级别
        /utf-8        # UTF-8 源码编码
    )
    target_compile_definitions(${PROJECT_NAME} PRIVATE
        _CRT_SECURE_NO_WARNINGS
    )
else()
    target_compile_options(${PROJECT_NAME} PRIVATE
        -Wall
        -Wextra
    )
endif()

# ==================== 输出构建信息 ====================
message(STATUS "========================================")
message(STATUS "收银管理系统构建配置")
message(STATUS "========================================")
message(STATUS "项目名称: ${PROJECT_NAME}")
message(STATUS "Qt 版本: ${Qt6_VERSION}")
message(STATUS "C++ 标准: ${CMAKE_CXX_STANDARD}")
message(STATUS "构建类型: ${CMAKE_BUILD_TYPE}")
message(STATUS "========================================")

# ==================== WebAssembly 配置 ====================
if(EMSCRIPTEN)
    message(STATUS "检测到 Emscripten 环境，配置 WebAssembly 构建")
    
    # 设置输出文件
    set_target_properties(${PROJECT_NAME} PROPERTIES
        OUTPUT_NAME "cashier_system"
    )
    
    # Emscripten 链接选项
    set_target_properties(${PROJECT_NAME} PROPERTIES
        COMPILE_FLAGS "-s USE_PTHREADS=1"
        LINK_FLAGS "-s USE_PTHREADS=1 -s PTHREAD_POOL_SIZE=4 --bind"
    )
    
    # 生成 HTML 文件
    set(CMAKE_EXECUTABLE_SUFFIX ".html")
    
    # 预加载 SQLite 数据库文件（如果存在）
    # 注意：WebAssembly 版本使用虚拟文件系统
    # 数据库文件会在浏览器中创建并存储在 IndexedDB
    
    message(STATUS "WebAssembly 构建配置完成")
    message(STATUS "注意：WebAssembly 版本使用浏览器 IndexedDB 存储数据")
endif()
