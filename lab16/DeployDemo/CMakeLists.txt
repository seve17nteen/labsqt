cmake_minimum_required(VERSION 3.21)
project(DeployDemo VERSION 1.0 LANGUAGES CXX)

find_package(Qt6 6.5 REQUIRED COMPONENTS Widgets Network Sql Svg)
qt_standard_project_setup()

qt_add_resources(deploy_resources resources.qrc)
qt_add_executable(DeployDemo
    main.cpp
    mainwindow.cpp
    mainwindow.h
    aboutdialog.ui
    ${deploy_resources}
)
target_compile_features(DeployDemo PRIVATE cxx_std_17)
target_link_libraries(DeployDemo PRIVATE Qt6::Widgets Qt6::Network Qt6::Sql Qt6::Svg)
set_target_properties(DeployDemo PROPERTIES WIN32_EXECUTABLE TRUE)
install(TARGETS DeployDemo RUNTIME DESTINATION bin)
