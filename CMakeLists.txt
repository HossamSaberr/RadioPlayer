cmake_minimum_required(VERSION 3.16)
project(RadioPlayer VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

# Find Qt6 packages
find_package(Qt6 REQUIRED COMPONENTS Widgets Multimedia Network)

# Source files
set(SOURCES
    src/main.cpp
    src/radioplayer.cpp
    src/audiostreamer.cpp
    src/stationmanager.cpp
    src/configmanager.cpp
    src/apiclient.cpp
    src/stationbrowser.cpp
)

set(HEADERS
    src/radioplayer.h
    src/audiostreamer.h
    src/stationmanager.h
    src/configmanager.h
    src/apiclient.h
    src/stationbrowser.h
)

# Create executable
add_executable(RadioPlayer ${SOURCES} ${HEADERS})

# Link Qt libraries
target_link_libraries(RadioPlayer 
    Qt6::Widgets 
    Qt6::Multimedia 
    Qt6::Network
)

# Include directories
target_include_directories(RadioPlayer PRIVATE src)

# Install targets
install(TARGETS RadioPlayer RUNTIME DESTINATION bin)
install(FILES assets/icon.png DESTINATION share/radioplayer)
install(FILES assets/stations.json DESTINATION share/radioplayer)

# CPack configuration for .deb package
set(CPACK_GENERATOR "DEB")
set(CPACK_DEBIAN_PACKAGE_MAINTAINER "RadioPlayer Developer")
set(CPACK_PACKAGE_DESCRIPTION_SUMMARY "System-Tray Online Radio Player")
set(CPACK_PACKAGE_VERSION ${PROJECT_VERSION})
set(CPACK_DEBIAN_PACKAGE_DEPENDS "qt6-base-dev, qt6-multimedia-dev, gstreamer1.0-plugins-good, gstreamer1.0-plugins-bad")

include(CPack)
