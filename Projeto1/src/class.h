//
// Created by alex_ on 23/10/2023.
//
#include <iostream>

#ifndef PROJETO1_CLASS_H
#define PROJETO1_CLASS_H


class Class {
private:
    std::string ucCode;
    std::string classCode;
    int numOfStudents;
public:

    std::string getUcCode() const;

    void setUcCode(std::string ucCode);

    std::string getClassCode() const;

    void setClassCode(std::string classCode);

    void addNumOfStudents(int num);

    bool checkVacancy() const;

    int getNumOfStudents() const;

    Class(std::string ucCode, std::string classCode);

    bool operator==(const Class class_) const;

    bool operator<(const Class class_) const;

};


#endif //PROJETO1_CLASS_H
