//
// Created by alex_ on 23/10/2023.
//

#include "class.h"

std::string Class::getUcCode() const{
    return this->ucCode;
}

void Class::setUcCode(std::string ucCode){
    this->ucCode=ucCode;
}

std::string Class::getClassCode() const{
    return this->classCode;
}

void Class::setClassCode(std::string classCode){
    this->classCode=classCode;
}
void Class::addNumOfStudents(int num){
    this->numOfStudents++;
}

bool Class::checkVacancy(Class class_) const{
    return this->numOfStudents<30;
}

Class::Class(std::string ucCode, std::string classCode) : ucCode(ucCode), classCode(classCode){}

bool Class::operator==(const Class class_) const{
    return (ucCode == class_.ucCode) && (classCode == class_.classCode);
}
