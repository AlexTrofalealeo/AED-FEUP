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
    /**
     * @brief Constructor for Class
     * @param ucCode The uc code the Class will have
     * @param classCode The class code the Class will have
     */
    Class(std::string ucCode, std::string classCode);
    /**
     * @brief Getter for the uc code of the Class
     * @return The uc code of the Class
     */
    std::string getUcCode() const;
    /**
     * @brief Setter for the uc code of the Class
     * @param ucCode The uc code that the Class will be set to
     */
    void setUcCode(std::string &ucCode);
    /**
     * @brief Getter for the class code of the Class
     * @return The class code of the Class
     */
    std::string getClassCode() const;
    /**
     * @brief Setter for the class code of the Class
     * @param classCode The class code that the Class will be set to
     */
    void setClassCode(std::string &classCode);
    /**
     * @brief Adds n students to the numOfStudents
     * @param num Number of students being added to Class
     */
    void addNumOfStudents(int num);
    /**
     * @brief Checks if Class is available for new students
     * @return True if numOfStudents lower than 30, else true
     */
    bool checkVacancy() const;
    /**
     * @brief Getter for the number of students code enrolled in Class
     * @return The number of students enrolled in Class
     */
    int getNumOfStudents() const;
    /**
     * @brief Overloaded operator for equality comparison of Students
     * @details Compares Students based on their up numbers
     * @param other The student being compared to
     * @return True if the Classes' uc code and class code are equal, false otherwise
     */
    bool operator==(const Class &class_) const;
    /**
     * @brief Overloaded operator for comparison of Class
     * @details Compares Classes based on their uc codes first, and by class codes second
     * @param class_ The class being compared to
     * @return True if the uc code is lower, if equal returns true of the class code, false otherwise
     */
    bool operator<(const Class &class_) const;

};
#endif //PROJETO1_CLASS_H