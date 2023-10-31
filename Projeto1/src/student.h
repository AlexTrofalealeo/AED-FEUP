//
// Created by alex_ on 23/10/2023.
//
#include <list>
#include <queue>
#include "string"
#include "class.h"

#ifndef PROJETO1_STUDENT_H
#define PROJETO1_STUDENT_H


class Student {
    private:
    int up;
    std::string name;
    std::list<Class> classes;
    public:
    Student(int up, std::string name);

    int getUp() const;

    void setUp(int up);

    std::string getName() const;

    void setName(std::string name);

    std::list<Class> getClasses() const;

    void addClass(Class& class_);

    void removeClass(Class& class_);

    Class searchByUc(std::string uc) const;

    bool operator==(const Student student) const;

    bool operator<(const Student& other) const;

    Student(int up, std::string name, std::list<Class> classes);

    void print();

    int numberUcs();
};


#endif //PROJETO1_STUDENT_H
