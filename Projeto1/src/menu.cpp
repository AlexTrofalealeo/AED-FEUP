//
// Created by alex_ on 24/10/2023.
//

#include "menu.h"

void Menu::menu(){
    char input;
    Data_management dataManagement;
    dataManagement.createClasses();
    dataManagement.createSchedules();
    dataManagement.createStudents();
    cout << "|========================================|" << endl;
    cout << "|                  MENU                  |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. See students                        |" << endl;
    cout << "| 2. See classes                         |" << endl;
    cout << "| 3. See schedules                       |" << endl;
    cout << "| 0. quit                                |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;

    if(input=='1'){
        set<Student> students = dataManagement.students;
        for(auto i=students.begin(); i!=students.end(); i++){
            cout <<"Up: " << i->getUp() << "    Name: " << i->getName() << endl;
            cout<<"Classes:" << endl;
            list<Class> classes = i->getClasses();
            for(auto j=classes.begin(); j!=classes.end(); j++){
                cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode()<<endl;
            }
            cout << "------------------------------------------" << endl;
        }
    }
    else if(input=='2'){
        vector<Class> classes = dataManagement.classes;
        for(int i=0; i<classes.size();i++){
            cout << "UcCode: " << classes[i].getUcCode() << "    ClassCode: " << classes[i].getClassCode()<<endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(input=='3'){
        vector<Schedule> schedules = dataManagement.schedules;
        for(int i=0; i<schedules.size();i++){
            cout << "UcCode: " << schedules[i].getClass().getUcCode() << "    ClassCode: " << schedules[i].getClass().getClassCode() <<endl;
            cout << "Weekday: " << schedules[i].getWeekday() << endl;
            cout << "Time: " << schedules[i].getStartHour() << "-" << schedules[i].getEndHour() << " (" << schedules[i].getDuration() << ")" << endl;
            cout << "Type: " << schedules[i].getType() << endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(input=='0'){}
    else{
        cout << "Wrong input" << endl;
    }

}