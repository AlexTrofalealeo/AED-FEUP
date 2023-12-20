cmake_minimum_required(VERSION 3.23)
project(Projeto2)

set(CMAKE_CXX_STANDARD 14)

add_executable(Projeto2
        src/main.cpp
        data_set/airlines.csv
        data_set/airports.csv
        data_set/flights.csv
        src/Graph.h
        src/menu.cpp
        src/menu.h
        )
