# 查找 Qt 库
find_package(QT NAMES Qt5 Qt6 REQUIRED COMPONENTS Widgets)
find_package(Qt${QT_VERSION_MAJOR} 6.5.0 REQUIRED COMPONENTS Widgets)

###############
# 设置程序信息 #
###############

set(APP_ORGANIZATION        "JaderoChan")
set(APP_ORGANIZATION_DOMAIN "io.github.jaderochan")
set(APP_PACKAGE_NAME        "${APP_ORGANIZATION_DOMAIN}.${PROJECT_NAME}")
set(APP_TITLE               "MCBE Toolbox")
set(APP_VERSION_MAJOR       ${PROJECT_VERSION_MAJOR})
set(APP_VERSION_MINOR       ${PROJECT_VERSION_MINOR})
set(APP_VERSION_PATCH       ${PROJECT_VERSION_PATCH})
set(APP_VERSION             "${APP_VERSION_MAJOR}.${APP_VERSION_MINOR}.${APP_VERSION_PATCH}")
set(APP_AUTHOR              "頔珞JaderoChan")
set(APP_CONTACT_EMAIL       "c_dl_cn@outlook.com")
set(APP_COPYRIGHT_TEXT      "Copyright (c) 2026 JaderoChan")
set(APP_GITHUB_REPO_URL     "https://github.com/JaderoChan/MCBEToolbox")
set(APP_UPDATE_JSON_URL     "https://jaderochan.github.io/app_updates/MCBEToolbox/default_updates.json")
set(APP_AUTHOR_PAYPAL_URL   "https://www.paypal.com/paypalme/JaderoChan")

###############
# 定义常用路径 #
###############

# CMake 文件夹
set(CMAKE_DIR               "${CMAKE_CURRENT_SOURCE_DIR}/cmake")
# CMake 模板文件夹
set(CMAKE_TEMPLATES_DIR     "${CMAKE_DIR}/templates")
# 脚本文件夹路径
set(SCRIPTS_DIR             "${CMAKE_CURRENT_SOURCE_DIR}/scripts")
# 资源文件夹路径
set(RESOURCES_DIR           "${CMAKE_CURRENT_SOURCE_DIR}/resources")
# 应用图标文件夹路径
set(APP_ICON_DIR            "${CMAKE_CURRENT_SOURCE_DIR}/icon")

# 重定向目标文件输出目录
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY "${CMAKE_CURRENT_BINARY_DIR}/bin")

#############
# 添加子目录 #
#############

add_subdirectory("./src")
