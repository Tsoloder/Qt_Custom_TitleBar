cmake_minimum_required(VERSION 3.16)

project(QtCustomTitleBar LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(Qt5 REQUIRED COMPONENTS Widgets)

set(PROJECT_HEADERS
    src/customtitlebar.h
    src/framelesswindow.h
    src/windowcontrols.h
)

set(PROJECT_SOURCES
    src/main.cpp
    src/customtitlebar.cpp
    src/framelesswindow.cpp
    src/windowcontrols.cpp
    src/titlebarconfig.cpp
)

qt5_wrap_cpp(PROJECT_MOC_SOURCES ${PROJECT_HEADERS})

if(WIN32)
    add_executable(QtCustomTitleBar WIN32 ${PROJECT_SOURCES} ${PROJECT_MOC_SOURCES})
else()
    add_executable(QtCustomTitleBar ${PROJECT_SOURCES} ${PROJECT_MOC_SOURCES})
endif()

target_link_libraries(QtCustomTitleBar PRIVATE Qt5::Widgets)

set_target_properties(QtCustomTitleBar PROPERTIES
    WIN32_EXECUTABLE TRUE
    MACOSX_BUNDLE TRUE
)