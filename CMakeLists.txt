cmake_minimum_required(VERSION 3.20)
project(MyOcrApp LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(Tesseract CONFIG REQUIRED)

add_executable(MyOcrApp main.cpp)
target_link_libraries(MyOcrApp PRIVATE Tesseract::libtesseract)