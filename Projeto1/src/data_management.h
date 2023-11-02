//
// Created by alex_ on 23/10/2023.
//
#include <utility>
#include <algorithm>
#include <string>
#include "vector"
#include "set"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <filesystem>
#include <stack>
#include "class.h"
#include "student.h"
#include "schedule.h"
using namespace std;

#ifndef PROJETO1_DATA_MANAGEMENT_H
#define PROJETO1_DATA_MANAGEMENT_H


class Data_management {
public:
    std::vector<Schedule> schedules;
    std::vector<Student> students;
    std::vector<Class> classes;
    stack<vector<string>> changes;
    /**
     * @brief Adds all students to the corresponding vector
     * @details Reads all the students from the input files and adds them to students
     */
    void createStudents();
    /**
     * @brief Adds all schedules to the corresponding vector
     * @details Reads all the schedules from the input files and adds them to schedules
     */
    void createSchedules();
    /**
     * @brief Adds all classes to the corresponding vector
     * @details Reads all the classes from the input files and adds them to classes
     */
    void createClasses();
    /**
     * @brief Loads all system changes
     * @details Reads all the changes from a previously created file with all changes made to the system and stores in changes
     */
    void loadChanges();
    /**
     * @brief Writes all system changes
     * @details Writes all the changes made to the system in files
     */
    void writeFiles();
    /**
     * @brief Sorts students in alphabetical order
     * @return Vector with students ordered by name
     */
    vector<Student> orderStudentsName();
    /**
     * @brief Sorts students by up number
     * @return Vector with students ordered by up
     */
    vector<Student> orderStudentsUp();
    /**
     * @brief Sorts classes by uc code and class code
     * @return Vector with classes ordered by uc code first and class code after
     */
    vector<Class> orderClasses();
    /**
     * @brief Prints all students
     * @param students Vector with all students to print
     */
    void printStudents(vector<Student> students);
    /**
     * @brief Searches in students to find one with the desired name
     * @param name The name to be searched
     * @return The student with the desired name
     */
    Student findName(string name);
    /**
     * @brief Searches in students to find one with the desired up
     * @param up The up to be searched
     * @return The student with the desired up
     */
    Student findUp(int up);
    /**
     * @brief Finds the position of student in the vector students
     * @param student The student to be found
     * @return The position of student in students, -1 if not found
     */
    int findPos(Student student);
    /**
     * @brief Finds the position of class_ in the vector classes
     * @param class_ The class to be found
     * @return The position of class in classes, -1 if not found
     */
    int findPos(Class class_);
    /**
     * @brief Updates the Student in the vector students
     * @param student The Student to be updated
     */
    void update(Student student);
    /**
     * @brief Updates the number of students in a class
     * @param class_ The class to be updated
     * @param n The difference in number of students between after and before the update
     */
    void update(Class class_,int n);
    /**
     * @brief Checks availability for a Student in a Class
     * @param class_ The Class to be checked
     * @param student The Student to be checked
     * @return True if compatible, false otherwise
     */
    bool checkScheduleCompatibility(Class class_, Student student);
    /**
     * @brief Checks balance between all classes of the uc of class
     * @param class_ The class whose uc is being checked
     * @return True if the difference between class and others in the same uc is lower than 3, false otherwise
     */
    bool checkClassBalance(Class class_);
    /**
     * @brief Gives a vector with all compatible classes for student in a certain uc
     * @param uc The uc to be checked
     * @param student The student to be checked
     * @return The vector with all compatible classes
     */
    vector<Class> getAvailableClasses(string uc, Student student);
    /**
     * @brief Orders a vector of schedules based on weekday and then by starting hour
     * @param schedule The vector that will be ordered
     * @return The vector with the schedules ordered by weekday first and starting hour second
     */
    vector<Schedule> orderSchedule(vector<Schedule> schedule);
    /**
     * @brief Creates the schedule of a certain class
     * @param class_ The class whose schedule will be created
     * @return The vector with the schedules of the class
     */
    vector<Schedule> findClassSchedule(Class class_);
    /**
     * @brief Creates the schedule of a certain class
     * @param class_ The class whose schedule will be created
     * @return The vector with the schedules of the class
     */
    vector<Schedule> findUcClassSchedule(Class class_);
    /**
     * @brief Gives the schedule of a certain student
     * @param student The student whose schedule will be created
     * @return A vector with 5 vectors, 1 for each day of the week, with the respective Schedules
     */
    vector<vector<Schedule>> studentSchedule(Student student);
    /**
     * @brief Prints a vector of classes
     * @param classes The vector of classes that will be printed
     */
    void printClasses(vector<Class> classes);
    /**
     * @brief Prints a vector of schedules
     * @param schedules The vector of schedules that will be printed
     */
    void printSchedules(vector<Schedule>  schedules);
    /**
     * @brief Prints a Schedule of a student
     * @param schedule The vector of vectors of schedules that will be printed
     */
    void printSchedule(vector<vector<Schedule>> schedule);
    /**
     * @brief Finds a class based on the class code
     * @param classCode The class code which will be searched
     * @return The Class with the desired class code
     */
    Class findClass(string classCode);
    /**
     * @brief Prints a vector of schedules
     * @param schedule The vector of schedules to be printed
     */
    void printSchedule(vector<Schedule> schedule);
    /**
     * @brief Gives a vector with all students in a certain class
     * @param className The class code to be searched
     * @return The vector with all the students in the desired class
     */
    vector<Student> studentsInClass(string className);
    /**
     * @brief Gives a vector with all students in a certain uc
     * @param ucName The uc code to be searched
     * @return The vector with all the students in the desired uc
     */
    vector<Student> studentsInUc(string ucName);
    /**
     * @brief Gives a vector with all students in a certain year
     * @param year The class code to be searched
     * @return The vector with all the students in the desired year
     */
    vector<Student> studentsInYear(char year);
};
#endif //PROJETO1_DATA_MANAGEMENT_H