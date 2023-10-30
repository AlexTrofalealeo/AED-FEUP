//
// Created by alex_ on 24/10/2023.
//

#include <iostream>
#include <limits>
#include "menu.h"

void Menu::menu(){
    char inputChar;
    std::string line;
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
    getline(std::cin, line);
    inputChar = line[0];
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
        getline(std::cin, line);
        inputChar = line[0];
        if (inputChar == '1') {
            cout << "|========================================|" << endl;
            cout << "|              ENTER NAME                |" << endl;
            cout << "|========================================|" << endl;
            string inputString;
            getline(cin >> ws, inputString);
            dataManagement.findName(inputString).print();
        } // search by name
        else if (inputChar == '2') {
            cout << "|========================================|" << endl;
            cout << "|                ENTER UP                |" << endl;
            cout << "|========================================|" << endl;
            int inputInt;
            cin >> inputInt;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            dataManagement.findUp(inputInt).print();
        } // search by up
        else if (inputChar == '3') {
            cout << "|========================================|" << endl;
            cout << "|               SORT BY                  |" << endl;
            cout << "|========================================|" << endl;
            cout << "| 1. UP                                  |" << endl;
            cout << "| 2. Name                                |" << endl;
            cout << "| 0. Go Back                             |" << endl;
            cout << "|========================================|" << endl;
            getline(std::cin, line);
            inputChar = line[0];

            if (inputChar == '1') {
                dataManagement.printStudents(dataManagement.orderStudentsUp());
            }
            if (inputChar == '2') {
                dataManagement.printStudents(dataManagement.orderStudentsName());
            }
            else if (inputChar == '0') {goto seeStudents;}
            } // order and filter
        else if (inputChar == '0') {goto start;} // go home
    }
    else if (inputChar == '2'){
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
            cout << "Time: " << schedules[i].getStartHour() << "h - " << schedules[i].getEndHour() << "h (" << schedules[i].getDuration() << "h)" << endl;
            cout << "Type: " << schedules[i].getType() << endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(inputChar == '0'){goto start;}
    else{cout << "Wrong input" << endl; goto start;}
}