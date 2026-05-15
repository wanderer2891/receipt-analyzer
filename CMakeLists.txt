cmake_minimum_required(VERSION 3.20)

project(ReceiptScanner LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)

find_package(Qt6 REQUIRED COMPONENTS Widgets)
find_package(Tesseract CONFIG REQUIRED)

add_executable(ReceiptScanner
    main.cpp
    MainWindow.hpp
    MainWindow.cpp
)

target_link_libraries(ReceiptScanner
    PRIVATE
        Qt6::Widgets
        Tesseract::libtesseract
)