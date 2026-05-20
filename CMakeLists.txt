cmake_minimum_required(VERSION 3.19)
project(hex_to_jpg LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Core Widgets LinguistTools)
set(CMAKE_RUNTIME_OUTPUT_DIRECTORY ${CMAKE_CURRENT_SOURCE_DIR}/bin)

qt_standard_project_setup()

qt_add_executable(hex_to_jpg
    WIN32 MACOSX_BUNDLE
    main.cpp
    mainwindow.cpp
    mainwindow.h
    mainwindow.ui
)

qt_add_translations(
    TARGETS hex_to_jpg
    TS_FILES hex_to_jpg_zh_CN.ts
)

target_link_libraries(hex_to_jpg
    PRIVATE
        Qt::Core
        Qt::Widgets
)

install(TARGETS hex_to_jpg
    BUNDLE  DESTINATION .
    RUNTIME DESTINATION ${CMAKE_INSTALL_BINDIR}
    LIBRARY DESTINATION ${CMAKE_INSTALL_LIBDIR}
)

qt_generate_deploy_app_script(
    TARGET hex_to_jpg
    OUTPUT_SCRIPT deploy_script
    NO_UNSUPPORTED_PLATFORM_ERROR
)
install(SCRIPT ${deploy_script})
