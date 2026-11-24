#############
# 收集源文件 #
#############

# 配置 app_defines 头文件。
configure_file(
    "${CMAKE_TEMPLATES_DIR}/app_defines.h.in"
    "${CMAKE_CURRENT_BINARY_DIR}/include/app_defines.h"
    @ONLY
)

# 头文件（可用于在 Visual Studio 等 IDE 的项目文件树中显示头文件）
set(
    HEADERS

    "${CMAKE_CURRENT_BINARY_DIR}/include/app_defines.h"

    ./app/about_card_widget.h
    ./app/app_configuration.h
    ./app/app_logo_icon.h
    ./app/block_attribute_text.h
    ./app/block_image_generator_page_widget.h
    ./app/block_image_generator_widget.h
    ./app/block_list_widget.h
    ./app/block_textures_extractor.h
    ./app/block_usage_widget.h
    ./app/extended_block_list_widget.h
    ./app/extended_block_usage_widget.h
    ./app/fallback_block_selector.h
    ./app/generator_common_option_widget.h
    ./app/generator_overlay_widget.h
    ./app/generator_page_widget_base.h
    ./app/mainwidget.h
    ./app/mcpack_generator_option_widget.h
    ./app/pixel_art_generator_page_widget.h
    ./app/pixel_art_generator_widget.h
    ./app/settings_widget.h

    ./components/adaptive_widget.h
    ./components/code_text_edit.h
    ./components/color_scheme_manager.h
    ./components/flow_grid_layout.h
    ./components/image_grid_progress_bar.h
    ./components/language_manager.h
    ./components/no_wheel_focus_filter.h
    ./components/output_file_selector.h
    ./components/sidebar_widget.h
    ./components/stylesheet_table.h
    ./components/tabbed_page_widget.h

    ./nbt_editor/nbt_editor_tab_page.h
    ./nbt_editor/nbt_editor_widget.h
    ./nbt_editor/nbt_row_editor.h
    ./nbt_editor/nbt_tree_item_delegate.h
    ./nbt_editor/nbt_tree_view.h
    ./nbt_editor/nbt_utils.h
    ./nbt_editor/snbt_syntax_highlighter.h

    ./utils/clamp.h
    ./utils/debug_output.h
    ./utils/directory_scope.h
    ./utils/file_io.h
    ./utils/format_string.h
    ./utils/qstring_path.h
)

# 源文件
set(
    SRCS

    ./app/about_card_widget.cpp
    ./app/app_configuration.cpp
    ./app/app_logo_icon.cpp
    ./app/block_attribute_text.cpp
    ./app/block_image_generator_page_widget.cpp
    ./app/block_image_generator_widget.cpp
    ./app/block_list_widget.cpp
    ./app/block_textures_extractor.cpp
    ./app/block_usage_widget.cpp
    ./app/extended_block_list_widget.cpp
    ./app/extended_block_usage_widget.cpp
    ./app/fallback_block_selector.cpp
    ./app/generator_common_option_widget.cpp
    ./app/generator_overlay_widget.cpp
    ./app/generator_page_widget_base.cpp
    ./app/main.cpp
    ./app/mainwidget.cpp
    ./app/mcpack_generator_option_widget.cpp
    ./app/pixel_art_generator_page_widget.cpp
    ./app/pixel_art_generator_widget.cpp
    ./app/settings_widget.cpp

    ./components/adaptive_widget.cpp
    ./components/code_text_edit.cpp
    ./components/color_scheme_manager.cpp
    ./components/flow_grid_layout.cpp
    ./components/image_grid_progress_bar.cpp
    ./components/language_manager.cpp
    ./components/no_wheel_focus_filter.cpp
    ./components/output_file_selector.cpp
    ./components/sidebar_widget.cpp
    ./components/stylesheet_table.cpp
    ./components/tabbed_page_widget.cpp

    ./nbt_editor/nbt_editor_tab_page.cpp
    ./nbt_editor/nbt_editor_widget.cpp
    ./nbt_editor/nbt_row_editor.cpp
    ./nbt_editor/nbt_tree_item_delegate.cpp
    ./nbt_editor/nbt_tree_view.cpp
    ./nbt_editor/nbt_utils.cpp
    ./nbt_editor/snbt_syntax_highlighter.cpp
)

# UI 文件
set(UIS)

# QRC 文件
set(QRC "${RESOURCES_DIR}/app.qrc" "${RESOURCES_DIR}/nbt_editor.qrc" "${RESOURCES_DIR}/data.qrc")

set(PROJECT_SOURCES ${HEADERS} ${SRCS} ${UIS} "${QRC}")

###########
# 构建程序 #
###########

if(QT_VERSION_MAJOR GREATER_EQUAL 6)
    qt_standard_project_setup()
    set(CMAKE_AUTORCC ON)
    qt_add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})
else()
    set(CMAKE_AUTOMOC ON)
    set(CMAKE_AUTOUIC ON)
    set(CMAKE_AUTORCC ON)
    add_executable(${PROJECT_NAME} ${PROJECT_SOURCES})
endif()

###########
# 配置依赖 #
###########

# 配置头文件路径。
target_include_directories(
    ${PROJECT_NAME} PRIVATE
    "${CMAKE_CURRENT_SOURCE_DIR}"
    "${CMAKE_CURRENT_BINARY_DIR}/include"
)

# 链接依赖库。
target_link_libraries(
    ${PROJECT_NAME} PRIVATE
    Qt${QT_VERSION_MAJOR}::Widgets
    easy_translate::easy_translate
    MCBEToolboxBackend
)

###############
# 配置生成目标 #
###############

# 如果为 MSVC 编译器，显式指定编码，防止乱码情况。
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

# 指定为 GUI 应用程序。
if(WIN32)
    option(KEEP_TERMINAL "Keep terminal window" ON)
    set_target_properties(
        ${PROJECT_NAME} PROPERTIES
        WIN32_EXECUTABLE $<NOT:$<BOOL:${KEEP_TERMINAL}>>
    )
endif()

# 程序退出时是否提取翻译ID列表。
option(DUMP_TRANSLATION_ID "Dump all translation IDs to temp file." OFF)
target_compile_definitions(
    ${PROJECT_NAME} PRIVATE
    $<$<BOOL:${DUMP_TRANSLATION_ID}>:EASY_TRANSLATE_COLLECT_TRANSLATION_ID>
    $<$<BOOL:${DUMP_TRANSLATION_ID}>:DUMP_TRANSLATION_ID>
)

# 配置应用资源/属性。
if(WIN32)
    # Windows
    set(APP_ICON "${APP_ICON_DIR}/app.ico")

    set(APP_MANIFEST "${CMAKE_CURRENT_BINARY_DIR}/app.manifest")
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/app.manifest.in"
        "${APP_MANIFEST}"
        @ONLY
    )

    # 是否将 app.manifest 文件加入到资源文件中。
    option(EMBED_APP_MANIFEST "Add the app.manifest file to the rc file." OFF)
    if(EMBED_APP_MANIFEST)
        # MSVC 默认会自动嵌入一个 manifest，禁用以避免与资源文件中的 RT_MANIFEST 冲突。
        target_link_options(${PROJECT_NAME} PRIVATE $<$<CXX_COMPILER_ID:MSVC>:/MANIFEST:NO>)
    endif()

    set(RC_FILE "${CMAKE_CURRENT_BINARY_DIR}/app.rc")
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/app.rc.in"
        "${RC_FILE}"
        @ONLY
    )
    target_sources(${PROJECT_NAME} PRIVATE "${RC_FILE}")
elseif(APPLE)
    if(NOT CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        message(FATAL_ERROR "Unsupported platform.")
    endif()

    # macOS
    set(APP_ICON "${APP_ICON_DIR}/app.icns")

    # Info Plist Strings
    set(
        INFO_PLIST_STRINGS_NAMES
        en.lproj
        zh-Hans.lproj
    )
    foreach(INFO_PLIST_STRINGS_NAME IN LISTS INFO_PLIST_STRINGS_NAMES)
        configure_file(
            "${CMAKE_TEMPLATES_DIR}/InfoPlistStrings/${INFO_PLIST_STRINGS_NAME}/InfoPlist.strings.in"
            "${CMAKE_CURRENT_BINARY_DIR}/${INFO_PLIST_STRINGS_NAME}/InfoPlist.strings"
            @ONLY
        )
    endforeach()
    foreach(INFO_PLIST_STRINGS_NAME IN LISTS INFO_PLIST_STRINGS_NAMES)
        set(INFO_PLIST_STRINGS_FILE "${CMAKE_CURRENT_BINARY_DIR}/${INFO_PLIST_STRINGS_NAME}/InfoPlist.strings")
        set_source_files_properties(
            "${INFO_PLIST_STRINGS_FILE}" PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources/${INFO_PLIST_STRINGS_NAME}"
        )
        target_sources(${PROJECT_NAME} PRIVATE "${INFO_PLIST_STRINGS_FILE}")
    endforeach()

    # Info Plist
    set(MACOSX_BUNDLE_INFO_PLIST "${CMAKE_CURRENT_BINARY_DIR}/Info.plist")
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/Info.plist.in"
        "${MACOSX_BUNDLE_INFO_PLIST}"
        @ONLY
    )

    # 应用图标
    set_source_files_properties(
        ${APP_ICON} PROPERTIES
        MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(${PROJECT_NAME} PRIVATE "${APP_ICON}")

    set_target_properties(
        ${PROJECT_NAME} PROPERTIES
        MACOSX_BUNDLE ON
        MACOSX_BUNDLE_INFO_PLIST "${MACOSX_BUNDLE_INFO_PLIST}"
    )
elseif(LINUX)
    # Linux
    set(APP_ICON "${APP_ICON_DIR}/app.png")

    # 配置桌面入口文件。
    set(APP_DESKTOP_FILE "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.desktop")
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/app.desktop.in"
        "${APP_DESKTOP_FILE}"
        @ONLY
    )

    # 复制桌面入口文件至目标目录。
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${APP_DESKTOP_FILE}" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.desktop"
    )

    # 复制图标至目标目录。
    configure_file("${APP_ICON}" "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.png" COPYONLY)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND ${CMAKE_COMMAND} -E copy_if_different
        "${CMAKE_CURRENT_BINARY_DIR}/${PROJECT_NAME}.png" "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.png"
    )

    # 按 hicolor 图标主题规范复制各分辨率图标。
    file(GLOB APP_ICON_PNGS CONFIGURE_DEPENDS "${RESOURCES_DIR}/icons/app/*.png")
    foreach(APP_ICON_PNG IN LISTS APP_ICON_PNGS)
        get_filename_component(APP_ICON_PNG_NAME_WE "${APP_ICON_PNG}" NAME_WE)
        string(REGEX MATCH "([0-9]+)$" APP_ICON_SIZE "${APP_ICON_PNG_NAME_WE}")
        if(APP_ICON_SIZE)
            set(APP_ICON_THEME_DIR "$<TARGET_FILE_DIR:${PROJECT_NAME}>/icons/hicolor/${APP_ICON_SIZE}x${APP_ICON_SIZE}/apps")
            add_custom_command(
                TARGET ${PROJECT_NAME} POST_BUILD
                COMMAND ${CMAKE_COMMAND} -E make_directory "${APP_ICON_THEME_DIR}"
                COMMAND ${CMAKE_COMMAND} -E copy_if_different "${APP_ICON_PNG}" "${APP_ICON_THEME_DIR}/${PROJECT_NAME}.png"
            )
        endif()
    endforeach()
elseif(ANDROID)
    # Android
    set(APP_ANDROID_MIN_SDK_VERSION    28 CACHE STRING "Android minimum SDK version.")
    set(APP_ANDROID_TARGET_SDK_VERSION 36 CACHE STRING "Android target SDK version.")

    math(EXPR APP_ANDROID_VERSION_CODE "${APP_VERSION_MAJOR} * 10000 + ${APP_VERSION_MINOR} * 100 + ${APP_VERSION_PATCH}")

    set(ANDROID_PACKAGE_SOURCE_DIR "${CMAKE_CURRENT_BINARY_DIR}/android")

    # 配置清单文件与应用名称字符串资源。
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/android/AndroidManifest.xml.in"
        "${ANDROID_PACKAGE_SOURCE_DIR}/AndroidManifest.xml"
        @ONLY
    )
    configure_file(
        "${CMAKE_TEMPLATES_DIR}/android/strings.xml.in"
        "${ANDROID_PACKAGE_SOURCE_DIR}/res/values/strings.xml"
        @ONLY
    )

    # 复制图标至各密度 mipmap 目录。
    set(APP_ANDROID_ICON_RES_DIR "${APP_ICON_DIR}/android/res")
    if(NOT EXISTS "${APP_ANDROID_ICON_RES_DIR}")
        message(FATAL_ERROR "Android icons not found: \"${APP_ANDROID_ICON_RES_DIR}\".")
    endif()
    file(COPY "${APP_ANDROID_ICON_RES_DIR}/" DESTINATION "${ANDROID_PACKAGE_SOURCE_DIR}/res")

    set_target_properties(
        ${PROJECT_NAME} PROPERTIES
        QT_ANDROID_PACKAGE_SOURCE_DIR "${ANDROID_PACKAGE_SOURCE_DIR}"
    )
else()
    message(FATAL_ERROR "Unsupported platform.")
endif()

#################
# 生成后额外命令 #
#################

# 复制运行时依赖文件至目标目录
copy_runtime_dependencies(${PROJECT_NAME})

# Qt 部署（需要保证 *deployqt 可见）
option(DEPLOYQT_AFTER_BUILD "Execute *deployqt program to install Qt dependencies after build." ON)
if(DEPLOYQT_AFTER_BUILD)
    if(WIN32)
        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND windeployqt
            "$<TARGET_FILE:${PROJECT_NAME}>"
            $<$<CONFIG:Debug>:--debug>$<$<NOT:$<CONFIG:Debug>>:--release>
        )
    elseif(APPLE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND macdeployqt
            "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
            -codesign=-
        )
    elseif(LINUX)
        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND linuxdeployqt
            "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.desktop"
            -always-overwrite
        )
    elseif(ANDROID)
        # Android 的 Qt 依赖部署由 Qt 的 CMake Android 集成在构建流程中自动完成。
    else()
        message(FATAL_ERROR "Unsupported platform.")
    endif()
endif()

# macOS DMG 打包
option(CREATE_DMG "Create DMG for macOS, create-dmg is required." OFF)
if(APPLE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin" AND CREATE_DMG)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND /bin/sh "${SCRIPTS_DIR}/create_dmg.sh"
        ${PROJECT_NAME}
        "${APP_ICON}"
        "$<PATH:GET_PARENT_PATH,$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>>"
    )
endif()

# Linux AppImage 打包
option(CREATE_APPIMAGE "Create AppImage for Linux, linuxdeployqt is required." OFF)
if(LINUX AND CREATE_APPIMAGE)
    add_custom_command(
        TARGET ${PROJECT_NAME} POST_BUILD
        COMMAND linuxdeployqt
        "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.desktop"
        -appimage
    )
endif()
