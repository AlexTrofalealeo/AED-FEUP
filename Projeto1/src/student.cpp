//
// Created by alex_ on 23/10/2023.
//

#include "student.h"
#include "class.h"
#include "data_management.h"
#include <iostream>
#include <ostream>
#include <list>

Student::Student(int up, std::string name){
    this->up=up;
    this->name=name;
}

int Student::getUp() const{
    return this->up;
}

void Student::setUp(int up){
    this->up=up;
}

std::string Student::getName() const{
    return this->name;
}

void Student::setName(std::string name){
    this->name=name;
}

std::list<Class> Student::getClasses() const{
    return this->classes;
}

void Student::addClass(const Class class_){
    this->classes.push_back(class_);
}

void Student::removeClass(const Class &class_){
    for(auto i=this->classes.begin();i!= this->classes.end(); i++){
        if(i->operator==(class_)){
            this->classes.erase(i);
        }
    }
}

bool Student::operator==(const Student student) const{
    return up == student.up;
}

bool Student::operator<(const Student& other) const {
    return up < other.up;
}

Student::Student(int up, std::string name, std::list<Class> classes) {
    this->up=up;
    this->name=name;
    this->classes=classes;
}

void Student::print() {
    std::cout << "Name: " << getName() << "    UP: " << getUp() << std::endl;
    std::cout << "Classes:" << std::endl;
    list <Class> classes = getClasses();
    for (auto j = classes.begin(); j != classes.end(); j++) {
        std::cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << std::endl;
    }
    std::cout << "------------------------------------------" << std::endl;
}
