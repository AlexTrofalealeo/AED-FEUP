cmake_minimum_required(VERSION 3.23)
project(Projeto1)

set(CMAKE_CXX_STANDARD 14)

add_executable(Projeto1
        src/main.cpp
        data_set/classes.csv
        data_set/classes_per_uc.csv
        data_set/students_classes.csv
        src/student.cpp
        src/student.h
        src/class.cpp
        src/class.h
        src/class_schedule.cpp
        src/class_schedule.h
        src/schedule.cpp
        src/schedule.h
        src/data_management.cpp
        src/data_management.h src/menu.cpp src/menu.h
)
