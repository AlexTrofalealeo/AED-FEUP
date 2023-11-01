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
    /**
     * @brief Constructor for Student
     * @param up The up code that the variable will have
     * @param name The name that the variable will have
    */
    Student(int up, std::string &name);
    /**
     * @brief Getter for the student's up
     * @return The up of the student
     */
    int getUp() const;
    /**
     * @brief Setter for the student's up
     * @param up The up that will be set
     */
    void setUp(int up);
    /**
     * @brief Getter for the student's name
     * @return The name of the student
     */
    std::string getName() const;
    /**
     * @brief Setter for the student's name
     * @param up The name that will be set
     */
    void setName(std::string &name);
    /**
     * @brief Getter for the student's class list
     * @return The list with all the classes of the student
     */
    std::list<Class> getClasses() const;
    /**
     * @brief Adds a class to the student's class list
     * @param class_ The class variable that will be added
     */
    void addClass(Class& class_);
    /**
     * @brief Removes a class to the student's class list
     * @param class_ The class variable that will be removed
     */
    void removeClass(Class& class_);
    /**
     * @brief Searches for the class of a uc where the Student is enrolled
     * @param uc The uc that we want to discover the class
     * @return The class of the uc in which the Student is enrolled
     */
    Class searchByUc(const std::string& uc) const;
    /**
     * @brief Overloaded operator for equality comparison of Students
     * @details Compares Students based on their up numbers
     * @param student The student being compared to
     * @return True if the ups are equal, false otherwise
     */
    bool operator==(const Student& student) const;
    /**
     * @brief Overloaded operator for comparison of Students
     * @details Compares Students based on their up numbers
     * @param other The student being compared to
     * @return True if the Student's up is lower than other's, false otherwise
     */
    bool operator<(const Student& other) const;
    /**
     * @brief Constructor for Student
     * @param up The up code that the variable will have
     * @param name The name that the variable will have
     * @param classes The list with the Classes of the Student
    */
    Student(int up, std::string &name, std::list<Class> &classes);
    /**
     * @brief Prints the Student's name, up and classes
     */
    void print();
    /**
     * @brief Number of ucs that Student is enrolled in
     * @return The number of ucs that Student is enrolled in
     */
    int numberUcs();
};
#endif //PROJETO1_STUDENT_H