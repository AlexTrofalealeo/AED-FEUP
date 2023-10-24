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
public:

    std::string getUcCode() const;

    void setUcCode(std::string ucCode);

    std::string getClassCode() const;

    void setClassCode(std::string classCode);

    Class(std::string ucCode, std::string classCode);

    bool operator==(const Class class_) const;

};


#endif //PROJETO1_CLASS_H
