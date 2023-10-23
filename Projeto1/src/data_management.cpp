//
// Created by alex_ on 23/10/2023.
//

#include "data_management.h"

void Data_management::createClasses() {
    std::ifstream in("../data_set/classes_per_uc.csv");
    std::vector<std::string> lineV(2);
    std::string ucCode, classCode;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        ucCode = lineV[0];
        classCode = lineV[1];

        classes.push_back(Class(ucCode, classCode));
    }
}

void Data_management::createSchedules(){
    std::ifstream in("../data_set/classes.csv");
    std::vector<std::string> lineV(6);
    std::string ucCode, classCode, weekday, type;
    float startHour, endHour, duration;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        classCode = lineV[0];
        ucCode = lineV[1];
        weekday = lineV[2];
        startHour = stof(lineV[3]);
        duration = stof(lineV[4]);
        type = lineV[5];
        endHour = startHour + duration;

        schedules.push_back(Schedule(weekday, startHour, endHour, type, duration, Class(ucCode, classCode)));
    }
}

void Data_management::createStudents(){
    std::ifstream in("../data_set/students_classes.csv");
    std::vector<std::string> lineV(4);
    std::string name, ucCode, classCode;
    int up;
    int last_up=0;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while(std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while(std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        up = stoi(lineV[0]);
        name = lineV[1];
        ucCode = lineV[2];
        classCode = lineV[3];

        if(up==last_up){
            auto pos=students.find(Student(up,name));
            if(pos!=students.end()){
                Student student=*pos;
                student.addClass(Class(ucCode,classCode));
                students.erase(pos);
                students.insert(student);
            }
            else{
                Student student(up, name);
                student.addClass(Class(ucCode,classCode));
                students.insert(student);
            }
        }
        else{
            Student student(up, name);
            student.addClass(Class(ucCode,classCode));
            students.insert(student);
        }

        last_up=up;
    }
}


