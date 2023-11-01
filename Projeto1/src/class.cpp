//
// Created by alex_ on 23/10/2023.
//

#include "class.h"

std::string Class::getUcCode() const{
    return this->ucCode;
}

void Class::setUcCode(std::string &ucCode_){
    this->ucCode=ucCode_;
}

std::string Class::getClassCode() const{
    return this->classCode;
}

void Class::setClassCode(std::string &classCode_){
    this->classCode=classCode_;
}
void Class::addNumOfStudents(int num){
        this->numOfStudents+=num;
}

bool Class::checkVacancy() const{
    return this->numOfStudents<30;
}

int Class::getNumOfStudents() const {
    return this->numOfStudents;
}

Class::Class(std::string ucCode_, std::string classCode_) : ucCode(ucCode_), classCode(classCode_), numOfStudents(0){}

bool Class::operator==(const Class &class_) const{
    return (ucCode == class_.ucCode) && (classCode == class_.classCode);
}

bool Class::operator<(const Class &class_) const{
    if(class_.getUcCode() > this->getUcCode()) return true;
    else if(class_.getUcCode() == this->getUcCode()){
        if(class_.getClassCode() > this->getClassCode()) return true;
    }
    return false;
}