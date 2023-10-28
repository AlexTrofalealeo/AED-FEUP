//
// Created by alex_ on 24/10/2023.
//

#include <iostream>
#include <limits>
#include "menu.h"

void Menu::menu(){
    char inputChar;
    Data_management dataManagement;
    dataManagement.createClasses();
    dataManagement.createSchedules();
    dataManagement.createStudents();
    start:
    cout << "|========================================|" << endl;
    cout << "|                  MENU                  |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. See students                        |" << endl;
    cout << "| 2. See classes                         |" << endl;
    cout << "| 3. See schedules                       |" << endl;
    cout << "| 0. quit                                |" << endl;
    cout << "|========================================|" << endl;
    cin >> inputChar;

    if (inputChar == '1') {
        vector<Student> students = dataManagement.students;
        seeStudents:
        cout << "|========================================|" << endl;
        cout << "|              SEE STUDENTS              |" << endl;
        cout << "|========================================|" << endl;
        cout << "| 1. Search by Name                      |" << endl;
        cout << "| 2. Search by UP                        |" << endl;
        cout << "| 3. Order and Filter                    |" << endl;
        cout << "| 0. Go Home                             |" << endl;
        cout << "|========================================|" << endl;
        cin >> inputChar;
        if (inputChar == '1') {
            string inputString;
            cout << "|========================================|" << endl;
            cout << "|              ENTER NAME                |" << endl;
            cout << "|========================================|" << endl;
            cin.clear();  // Clear the error flags
            cin.sync();   // Synchronize the stream

            getline(cin, inputString);
            int min = 0;
            int max = students.size() - 1;
            while (min <= max) {
                int mid = min + (max - min) / 2;
                if (students[mid].getName() == inputString) {
                    cout << "UP: " << students[mid].getUp() << "    Name: " << students[mid].getName() << endl;
                    cout << "Classes:" << endl;
                    list <Class> classes = students[mid].getClasses();
                    for (auto j = classes.begin(); j != classes.end(); j++) {
                        cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << endl;
                    }
                    break;
                }
                else if (students[mid].getName() < inputString) {
                    max = mid + 1;
                }
                else {
                    min = mid - 1;
                }
            }
        }// search by name
        else if (inputChar == '2') {
            int inputInt;
            cout << "|========================================|" << endl;
            cout << "|                ENTER UP                |" << endl;
            cout << "|========================================|" << endl;
            cin >> inputInt;
            int min = 0;
            int max = students.size() - 1;
            while (min <= max) {
                int mid = min + (max - min) / 2;
                if (students[mid].getUp() == inputInt) {
                    cout << "UP: " << students[mid].getUp() << "    Name: " << students[mid].getName() << endl;
                    cout << "Classes:" << endl;
                    list <Class> classes = students[mid].getClasses();
                    for (auto j = classes.begin(); j != classes.end(); j++) {
                        cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << endl;
                    }
                    break;
                }
                else if (students[mid].getUp() < inputInt) {
                    max = mid + 1;
                }
                else {
                    min = mid - 1;
                }
            }
        }// search by name
        else if (inputChar == '3') {
            cout << "|========================================|" << endl;
            cout << "|               SORT BY                  |" << endl;
            cout << "|========================================|" << endl;
            cout << "| 1. UP                                  |" << endl;
            cout << "| 2. Name                                |" << endl;
            cout << "| 0. Go Back                             |" << endl;
            cout << "|========================================|" << endl;
            cin >> inputChar;

            if (inputChar == '1') {
                auto cmp = [](const Student &a, const Student &b) {
                    return a.getUp() > b.getUp();  // function to sort by up
                };

                std::priority_queue<Student, std::vector<Student>, decltype(cmp)> studentQueue(cmp);

                // Insert students into the priority_queue
                for (const Student &student: students) {
                    studentQueue.push(student);
                }
                while (!studentQueue.empty()) {
                    Student topStudent = studentQueue.top();
                    cout << "UP: " << topStudent.getUp() << "    Name: " << topStudent.getName() << endl;
                    cout << "Classes:" << endl;
                    list <Class> classes = topStudent.getClasses();
                    for (auto j = classes.begin(); j != classes.end(); j++) {
                        cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << endl;
                    }
                    cout << "------------------------------------------" << endl;
                    studentQueue.pop();
                }
            }
            if (inputChar == '2') {
                auto cmp = [](const Student &a, const Student &b) {
                    return a.getName() > b.getName();  // function to sort by name
                };

                std::priority_queue<Student, std::vector<Student>, decltype(cmp)> studentQueue(cmp);

                // Insert students into the priority_queue
                for (const Student &student: students) {
                    studentQueue.push(student);
                }
                while (!studentQueue.empty()) {
                    Student topStudent = studentQueue.top();
                    cout << "Name: " << topStudent.getName() << "    UP: " << topStudent.getUp() << endl;
                    cout << "Classes:" << endl;
                    list <Class> classes = topStudent.getClasses();
                    for (auto j = classes.begin(); j != classes.end(); j++) {
                        cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << endl;
                    }
                    cout << "------------------------------------------" << endl;
                    studentQueue.pop();
                }
            }
            else if (inputChar == '0') {goto seeStudents;}
        } // sort by options
        else if (inputChar == '0') {goto start;}
    }
    else if(inputChar == '2'){
        vector<Class> classes = dataManagement.classes;
        for(int i=0; i<classes.size();i++){
            cout << "UcCode: " << classes[i].getUcCode() << "    ClassCode: " << classes[i].getClassCode()<<endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(inputChar == '3'){
        vector<Schedule> schedules = dataManagement.schedules;
        for(int i=0; i<schedules.size();i++){
            cout << "UcCode: " << schedules[i].getClass().getUcCode() << "    ClassCode: " << schedules[i].getClass().getClassCode() <<endl;
            cout << "Weekday: " << schedules[i].getWeekday() << endl;
            cout << "Time: " << schedules[i].getStartHour() << "-" << schedules[i].getEndHour() << " (" << schedules[i].getDuration() << ")" << endl;
            cout << "Type: " << schedules[i].getType() << endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(inputChar == '0'){}
    else{
        cout << "Wrong input" << endl;
    }

}