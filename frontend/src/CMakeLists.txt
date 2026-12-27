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
set(HEADERS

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
    ./app/dev_widget.h
    ./app/donate_card_widget.h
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
    ./app/update_installer.h

    ./components/adaptive_widget.h
    ./components/card_widget.h
    ./components/code_text_edit.h
    ./components/color_scheme_manager.h
    ./components/file_drop_line_edit.h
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

    ./world_editor/spike/world_data_dumper.h
    ./world_editor/spike/world_data_dumper_widget.h
)

# 源文件
set(SRCS

    ./app/about_card_widget.cpp
    ./app/app_configuration.cpp
    ./app/app_logo_icon.cpp
    ./app/block_attribute_text.cpp
    ./app/block_image_generator_page_widget.cpp
    ./app/block_image_generator_widget.cpp
    ./app/block_list_widget.cpp
    ./app/block_textures_extractor.cpp
    ./app/block_usage_widget.cpp
    ./app/dev_widget.cpp
    ./app/donate_card_widget.cpp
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
    ./app/update_installer.cpp

    ./components/adaptive_widget.cpp
    ./components/card_widget.cpp
    ./components/code_text_edit.cpp
    ./components/color_scheme_manager.cpp
    ./components/file_drop_line_edit.cpp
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

    ./world_editor/spike/world_data_dumper.cpp
    ./world_editor/spike/world_data_dumper_widget.cpp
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
target_include_directories(${PROJECT_NAME}
    PRIVATE
        "${CMAKE_CURRENT_SOURCE_DIR}"
        "${CMAKE_CURRENT_BINARY_DIR}/include"
)

# 链接依赖库。
target_link_libraries(${PROJECT_NAME}
    PRIVATE
        Qt${QT_VERSION_MAJOR}::Widgets
        easy_translate::easy_translate
        MCBEToolboxBackend
        QSimpleUpdater
        leveldb
)
if(WIN32)
    target_link_libraries(${PROJECT_NAME} PRIVATE shell32)
endif()

###############
# 配置生成目标 #
###############

# 如果为 MSVC 编译器，显式指定编码，防止乱码情况。
if(MSVC)
    target_compile_options(${PROJECT_NAME} PRIVATE /utf-8)
endif()

# 指定为 GUI 应用程序。
if(WIN32)
    option(KEEP_TERMINAL "Keep terminal window" OFF)
    set_target_properties(${PROJECT_NAME}
        PROPERTIES
            WIN32_EXECUTABLE $<NOT:$<BOOL:${KEEP_TERMINAL}>>
    )
endif()

# 程序退出时是否提取翻译ID列表。
option(ENABLE_DUMP_TRANSLATION_ID "Dump all translation IDs to temp file." OFF)
target_compile_definitions(${PROJECT_NAME}
    PRIVATE
        $<$<BOOL:${ENABLE_DUMP_TRANSLATION_ID}>:EASY_TRANSLATE_COLLECT_TRANSLATION_ID>
        $<$<BOOL:${ENABLE_DUMP_TRANSLATION_ID}>:DUMP_TRANSLATION_ID_ENABLED>
)

option(
    ENABLE_DEV_WIDGET
    "If enabled, a new entry will be displayed in the sidebar, and the page corresponding to the new entry contain widgets related to development and testing"
    OFF
)
target_compile_definitions(${PROJECT_NAME} PRIVATE $<$<BOOL:${ENABLE_DEV_WIDGET}>:DEV_WIDGET_ENABLED>)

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
        set_source_files_properties("${INFO_PLIST_STRINGS_FILE}"
            PROPERTIES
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
    set_source_files_properties("${APP_ICON}"
        PROPERTIES
            MACOSX_PACKAGE_LOCATION "Resources"
    )
    target_sources(${PROJECT_NAME} PRIVATE "${APP_ICON}")

    set_target_properties(${PROJECT_NAME}
        PROPERTIES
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
else()
    message(FATAL_ERROR "Unsupported platform.")
endif()

#################
# 生成后额外命令 #
#################

# 复制运行时依赖文件至目标目录
copy_runtime_dependencies(${PROJECT_NAME})

# Qt 部署（需要保证 *deployqt 可用）
option(DEPLOYQT_AFTER_BUILD "Execute *deployqt program to install Qt dependencies after build." ON)
if(DEPLOYQT_AFTER_BUILD)
    get_filename_component(QT_PREFIX_DIR "${Qt${QT_VERSION_MAJOR}_DIR}/../../.." ABSOLUTE)
    if(WIN32)
        find_program(
            WINDEPLOYQT_EXECUTABLE
            NAMES windeployqt windeployqt6
            HINTS "$ENV{QTDIR}/bin" "${QT_PREFIX_DIR}/bin"
        )
        if(NOT WINDEPLOYQT_EXECUTABLE)
            message(FATAL_ERROR "windeployqt not found. Add it to PATH, or pass -DWINDEPLOYQT_EXECUTABLE=<path to windeployqt>.")
        endif()

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${WINDEPLOYQT_EXECUTABLE}"
                "$<TARGET_FILE:${PROJECT_NAME}>"
                $<$<CONFIG:Debug>:--debug>$<$<NOT:$<CONFIG:Debug>>:--release>
        )
    elseif(APPLE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
        find_program(
            MACDEPLOYQT_EXECUTABLE
            NAMES macdeployqt
            HINTS "$ENV{QTDIR}/bin" "${QT_PREFIX_DIR}/bin"
        )
        if(NOT MACDEPLOYQT_EXECUTABLE)
            message(FATAL_ERROR "macdeployqt not found. Add it to PATH, or pass -DMACDEPLOYQT_EXECUTABLE=<path to macdeployqt>.")
        endif()

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${MACDEPLOYQT_EXECUTABLE}"
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
                -codesign=-
        )
    elseif(LINUX)
        find_program(
            LINUXDEPLOYQT_EXECUTABLE
            NAMES linuxdeployqt linuxdeployqt-continuous-x86_64
            HINTS "$ENV{LINUXDEPLOYQT_DIR}" "/opt" "/usr/local/bin"
            PATH_SUFFIXES bin
        )
        if(NOT LINUXDEPLOYQT_EXECUTABLE)
            message(FATAL_ERROR "linuxdeployqt not found. Add it to PATH, or pass -DLINUXDEPLOYQT_EXECUTABLE=<path to linuxdeployqt>.")
        endif()

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${LINUXDEPLOYQT_EXECUTABLE}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.desktop"
                -always-overwrite
        )
    else()
        message(FATAL_ERROR "Unsupported platform.")
    endif()
endif()

# Windows Inno Setup 打包（需要保证 ISCC.exe 可用）
if(WIN32)
    option(CREATE_INSTALLER "Create a Windows installer with Inno Setup." OFF)
    if(CREATE_INSTALLER)
        find_program(
            ISCC_EXECUTABLE
            NAMES ISCC
            HINTS
                "$ENV{INNO_SETUP_DIR}"
                "C:/Program Files (x86)/Inno Setup 7"
                "C:/Program Files (x86)/Inno Setup 6"
                "C:/Program Files/Inno Setup 7"
                "C:/Program Files/Inno Setup 6"
                "$ENV{LOCALAPPDATA}/Programs/Inno Setup 7"
                "$ENV{LOCALAPPDATA}/Programs/Inno Setup 6"
        )
        if(NOT ISCC_EXECUTABLE)
            message(FATAL_ERROR "ISCC.exe (Inno Setup compiler) not found. Install Inno Setup, add it to PATH, or pass -DISCC_EXECUTABLE=<path to ISCC.exe>.")
        endif()
        if(NOT DEPLOYQT_AFTER_BUILD)
            message(WARNING "CREATE_INSTALLER is enabled while DEPLOYQT_AFTER_BUILD is disabled; the installer may not contain the Qt runtime files.")
        endif()
        string(TOUPPER "${CMAKE_CXX_COMPILER_ARCHITECTURE_ID} ${CMAKE_SYSTEM_PROCESSOR}" _INSTALLER_ARCH_ID)
        if(_INSTALLER_ARCH_ID MATCHES "ARM64|AARCH64")
            set(INSTALLER_ARCH "arm64")
        elseif(_INSTALLER_ARCH_ID MATCHES "ARM")
            set(INSTALLER_ARCH "arm")
        elseif(CMAKE_SIZEOF_VOID_P EQUAL 8)
            set(INSTALLER_ARCH "x64")
        else()
            set(INSTALLER_ARCH "x32")
        endif()
        set(INSTALLER_SCRIPT     "${CMAKE_CURRENT_SOURCE_DIR}/../installer/installer.iss")
        set(INSTALLER_OUTPUT_DIR "${CMAKE_SOURCE_DIR}/dist")
        set(INSTALLER_APP_ID     "99eb691c-9b80-4a8b-8ad9-acb182f6b0af")

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND "${CMAKE_COMMAND}" -E make_directory "${INSTALLER_OUTPUT_DIR}"
            COMMAND "${ISCC_EXECUTABLE}"
                "/DAppName=${APP_TITLE}"
                "/DAppVersion=${APP_VERSION}"
                "/DAppExeName=${PROJECT_NAME}.exe"
                "/DAppPublisher=${APP_ORGANIZATION}"
                "/DAppURL=${APP_GITHUB_REPO_URL}"
                "/DSourceDir=$<TARGET_FILE_DIR:${PROJECT_NAME}>"
                "/DOutputDir=${INSTALLER_OUTPUT_DIR}"
                "/DAppIcon=${APP_ICON}"
                "/DOutputBaseFilename=${PROJECT_NAME}-${APP_VERSION}-windows-${INSTALLER_ARCH}-setup"
                "/DAppId=${INSTALLER_APP_ID}"
                "${INSTALLER_SCRIPT}"
            WORKING_DIRECTORY "${CMAKE_CURRENT_SOURCE_DIR}/../installer"
            COMMENT "Creating Windows installer with Inno Setup"
            VERBATIM
        )
    endif()
endif()

# macOS DMG 打包（需要保证 create-dmg 可用）
if(APPLE AND CMAKE_SYSTEM_NAME STREQUAL "Darwin")
    option(CREATE_DMG "Create a macOS DMG package with create-dmg." OFF)
    if(CREATE_DMG)
        find_program(
            CREATE_DMG_EXECUTABLE
            NAMES create-dmg
            HINTS
                "$ENV{CREATE_DMG_DIR}"
                "/opt/homebrew/bin"
                "/usr/local/bin"
        )
        if(NOT CREATE_DMG_EXECUTABLE)
            message(FATAL_ERROR "create-dmg not found. Install create-dmg, add it to PATH, or pass -DCREATE_DMG_EXECUTABLE=<path to create-dmg>.")
        endif()
        if(NOT DEPLOYQT_AFTER_BUILD)
            message(WARNING "CREATE_DMG is enabled while DEPLOYQT_AFTER_BUILD is disabled; the DMG may not contain the Qt runtime files.")
        endif()
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
            set(DMG_ARCH "arm64")
        else()
            set(DMG_ARCH "x64")
        endif()
        set(DMG_SCRIPT               "${SCRIPTS_DIR}/create_dmg.sh")
        set(DMG_OUTPUT_DIR           "${CMAKE_SOURCE_DIR}/dist")
        set(DMG_OUTPUT_BASE_FILENAME "${PROJECT_NAME}-${APP_VERSION}-macos-${DMG_ARCH}")

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND /bin/sh "${DMG_SCRIPT}"
                "${CREATE_DMG_EXECUTABLE}"
                "${PROJECT_NAME}"
                "${APP_ICON}"
                "$<TARGET_BUNDLE_DIR:${PROJECT_NAME}>"
                "${DMG_OUTPUT_DIR}"
                "${DMG_OUTPUT_BASE_FILENAME}"
            WORKING_DIRECTORY "${SCRIPTS_DIR}"
            COMMENT "Creating macOS DMG package with create-dmg"
            VERBATIM
        )
    endif()
endif()

# Linux AppImage 打包（需要保证 linuxdeployqt 可用）
if(LINUX)
    option(CREATE_APPIMAGE "Create a Linux AppImage with linuxdeployqt." OFF)
    if(CREATE_APPIMAGE)
        find_program(
            LINUXDEPLOYQT_EXECUTABLE
            NAMES linuxdeployqt linuxdeployqt-continuous-x86_64.AppImage linuxdeployqt-continuous-x86_64
            HINTS
                "$ENV{LINUXDEPLOYQT_DIR}"
                "/opt"
                "/usr/local/bin"
            PATH_SUFFIXES bin
        )
        if(NOT LINUXDEPLOYQT_EXECUTABLE)
            message(FATAL_ERROR "linuxdeployqt not found. Install linuxdeployqt, add it to PATH, or pass -DLINUXDEPLOYQT_EXECUTABLE=<path to linuxdeployqt>.")
        endif()
        if(NOT DEPLOYQT_AFTER_BUILD)
            message(WARNING "CREATE_APPIMAGE is enabled while DEPLOYQT_AFTER_BUILD is disabled; the AppImage may not contain the Qt runtime files.")
        endif()
        if(CMAKE_SYSTEM_PROCESSOR MATCHES "arm64|aarch64")
            set(APPIMAGE_ARCH "arm64")
        else()
            set(APPIMAGE_ARCH "x64")
        endif()
        set(APPIMAGE_SCRIPT               "${SCRIPTS_DIR}/create_appimage.sh")
        set(APPIMAGE_OUTPUT_DIR           "${CMAKE_SOURCE_DIR}/dist")
        set(APPIMAGE_OUTPUT_BASE_FILENAME "${PROJECT_NAME}-${APP_VERSION}-linux-${APPIMAGE_ARCH}")

        add_custom_command(
            TARGET ${PROJECT_NAME} POST_BUILD
            COMMAND /bin/sh "${APPIMAGE_SCRIPT}"
                "${LINUXDEPLOYQT_EXECUTABLE}"
                "$<TARGET_FILE_DIR:${PROJECT_NAME}>/${PROJECT_NAME}.desktop"
                "${APPIMAGE_OUTPUT_DIR}"
                "${APPIMAGE_OUTPUT_BASE_FILENAME}"
            WORKING_DIRECTORY "${SCRIPTS_DIR}"
            COMMENT "Creating Linux AppImage with linuxdeployqt"
            VERBATIM
        )
    endif()
endif()
