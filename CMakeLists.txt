cmake_minimum_required(VERSION 3.16)

project(ArchiveViewer VERSION 0.1 LANGUAGES CXX)

# C++17 kullan
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Qt5 veya Qt6'yı bul
find_package(QT NAMES Qt6 Qt5 REQUIRED COMPONENTS Core Gui Widgets)
find_package(Qt${QT_VERSION_MAJOR} REQUIRED COMPONENTS Core Gui Widgets)

# Kaynak ve başlık dosyaları
set(SOURCES
    main.cpp
    mainwindow.cpp
)

set(HEADERS
    mainwindow.h
)

# UIC/MOC işlemleri
set(CMAKE_AUTOUIC ON)
set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)

# Uygulama oluştur
add_executable(${PROJECT_NAME} ${SOURCES} ${HEADERS})

# Qt kütüphaneleriyle bağla
target_link_libraries(${PROJECT_NAME} Qt${QT_VERSION_MAJOR}::Core Qt${QT_VERSION_MAJOR}::Gui Qt${QT_VERSION_MAJOR}::Widgets)
