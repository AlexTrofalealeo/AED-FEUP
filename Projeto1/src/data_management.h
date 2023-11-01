//
// Created by alex_ on 23/10/2023.
//
#include <utility>
#include <algorithm>
#include <string>
#include "vector"
#include "set"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include "class.h"
#include "student.h"
#include "schedule.h"
using namespace std;

#ifndef PROJETO1_DATA_MANAGEMENT_H
#define PROJETO1_DATA_MANAGEMENT_H


class Data_management {
public:
    std::vector<Schedule> schedules;
    std::vector<Student> students;
    std::vector<Class> classes;

    void createStudents();

    void createSchedules();

    void createClasses();

    vector<Student> orderStudentsName();

    vector<Student> orderStudentsUp();

    vector<Class> orderClasses();

    void printStudents(vector<Student> students);

    Student findName(string name);

    Student findUp(int up);

    int findPos(Student student);

    int findPos(Class class_);

    void update(Student student);

    void update(Class class_,int n);

    bool checkScheduleCompatibility(Class class_, Student student);

    bool checkClassBalance(Class class_);

    vector<Class> getAvailableClasses(string uc, Student student);

    vector<Schedule> orderSchedule(vector<Schedule> schedule);

    vector<Schedule> findClassSchedule(Class class_);

    vector<Schedule> findUcClassSchedule(Class class_);

    vector<vector<Schedule>> studentSchedule(Student student);

    void printClasses(vector<Class> classes);

    void printSchedules(vector<Schedule>  schedules);

    void printSchedule(vector<vector<Schedule>> schedule);

    Class findClass(string classCode);

    void printSchedule(vector<Schedule> schedule);

    vector<Student> studentsInClass(string className);

    vector<Student> studentsInUc(string ucName);

    vector<Student> studentsInYear(char year);
};
#endif //PROJETO1_DATA_MANAGEMENT_H