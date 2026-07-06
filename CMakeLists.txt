cmake_minimum_required(VERSION 3.13)

project(MyAwesomeMod)

find_package(Geode CONFIG REQUIRED)

add_geode_mod(
    ${PROJECT_NAME}
    SOURCES 
        src/main.cpp 
        src/MyMenu.cpp
)
