//
// Created by alex_ on 23/10/2023.
//

#include "student.h"
#include "class.h"
#include "data_management.h"
#include <iostream>
#include <ostream>
#include <list>

Student::Student(int up_, std::string &name_){
    this->up=up_;
    this->name=name_;
}

int Student::getUp() const{
    return this->up;
}

void Student::setUp(int up_){
    this->up=up_;
}

std::string Student::getName() const{
    return this->name;
}

void Student::setName(std::string &name_){
    this->name=name_;
}

std::list<Class> Student::getClasses() const{
    return this->classes;
}

void Student::addClass(Class& class_){
    this->classes.push_back(class_);
}

void Student::removeClass(Class& class_){
    for(auto i=this->classes.begin();i!= this->classes.end(); i++){
        if(i->operator==(class_)){
            this->classes.erase(i);
        }
    }
}

Class Student::searchByUc(const std::string& uc) const {
    for (const Class& class_ : this->classes) {
        if (class_.getUcCode() == uc) {
            return class_;
        }
    }
    return {Class("","")};
}

bool Student::operator==(const Student& student) const{
    return up == student.up;
}

bool Student::operator<(const Student& other) const {
    return up < other.up;
}

Student::Student(int up_, std::string &name_, std::list<Class> &classes_) {
    this->up=up_;
    this->name=name_;
    this->classes=classes_;
}

void Student::print() {
    std::cout << "Name: " << getName() << "    UP: " << getUp() << std::endl;
    std::cout << "Classes:" << std::endl;
    for (const Class& class_ : this->getClasses()) {
        std::cout << "    UcCode: " << class_.getUcCode() << "    ClassCode: " << class_.getClassCode() << std::endl;
    }
    std::cout << "------------------------------------------" << std::endl;
}

int Student::numberUcs() {
    return static_cast<int>(classes.size());
}
