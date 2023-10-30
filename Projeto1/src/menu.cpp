//
// Created by alex_ on 24/10/2023.
//

#include <iostream>
#include <algorithm>
#include <limits>
#include "menu.h"

void Menu::menu(){

    char input;
    data.createClasses();
    data.createSchedules();
    data.createStudents();
    start:

    cout << "|========================================|" << endl;
    cout << "|                  MENU                  |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. See students                        |" << endl;
    cout << "| 2. See classes                         |" << endl;
    cout << "| 3. See schedules                       |" << endl;
    //---------------------------To be removed---------------------------//
    cout << "| 4. Consult                             |" << endl;
    cout << "| 5. Requests                            |" << endl;
    cout << "| 0. Quit                                |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;
    /*if(input=='1'){
        sset<Student> students = data.students;
        for(auto i=students.begin(); i!=students.end(); i++){
            cout <<"Up: " << i->getUp() << "    Name: " << i->getName() << endl;
            cout<<"Classes:" << endl;
            list<Class> classes = i->getClasses();
            for(auto j=classes.begin(); j!=classes.end(); j++){
                cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode()<<endl;
            }
            cout << "------------------------------------------" << endl;
        }
    } */
    if (input == '1') {
        vector<Student> students = data.students; //SET
        seeStudents:
        cout << "|========================================|" << endl;
        cout << "|              SEE STUDENTS              |" << endl;
        cout << "|========================================|" << endl;
        cout << "| 1. Search by Name                      |" << endl;
        cout << "| 2. Search by UP                        |" << endl;
        cout << "| 3. Order and Filter                    |" << endl;
        cout << "| 0. Go Home                             |" << endl;
        cout << "|========================================|" << endl;
        cin >> input;
        if (input == '1') {
            cout << "|========================================|" << endl;
            cout << "|              ENTER NAME                |" << endl;
            cout << "|========================================|" << endl;
            string inputString;
            getline(cin >> ws, inputString);
            data.findName(inputString).print();
        } // search by name
        else if (input == '2') {
            cout << "|========================================|" << endl;
            cout << "|                ENTER UP                |" << endl;
            cout << "|========================================|" << endl;
            int inputInt;
            cin >> inputInt;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            data.findUp(inputInt).print();
        } // search by up
        else if (input == '3') {
            cout << "|========================================|" << endl;
            cout << "|               SORT BY                  |" << endl;
            cout << "|========================================|" << endl;
            cout << "| 1. UP                                  |" << endl;
            cout << "| 2. Name                                |" << endl;
            cout << "| 0. Go Back                             |" << endl;
            cout << "|========================================|" << endl;
            cin >> input;
            if (input == '1') {
                data.printStudents(data.orderStudentsUp());
            }
            if (input == '2') {
                data.printStudents(data.orderStudentsName());
            }
            else if (input == '0') {goto seeStudents;}
            } // order and filter
        else if (input == '0') {goto start;} // go home
    }
    else if(input=='2'){
        vector<Class> classes = data.classes;
        for(int i=0; i<classes.size();i++){
            cout << "UcCode: " << classes[i].getUcCode() << "    ClassCode: " << classes[i].getClassCode()<<endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(input=='3'){
        vector<Schedule> schedules = data.schedules;
        for(int i=0; i<schedules.size();i++){
            cout << "UcCode: " << schedules[i].getClass().getUcCode() << "    ClassCode: " << schedules[i].getClass().getClassCode() <<endl;
            cout << "Weekday: " << schedules[i].getWeekday() << endl;
            cout << "Time: " << schedules[i].getStartHour() << "-" << schedules[i].getEndHour() << " (" << schedules[i].getDuration() << ")" << endl;
            cout << "Type: " << schedules[i].getType() << endl;
            cout << "--------------------------------------" << endl;
        }
    }
    else if(input=='4'){
        consult();
    }
    else if(input=='5'){
        requests();
    }
    else if(input == '0'){}
    else{cout << "Wrong input" << endl; goto start;}
}

void Menu::consult(){
    char input;
    cout << "|=====================================================|" << endl;
    cout << "|                       CONSULT                       |" << endl;
    cout << "|=====================================================|" << endl;
    cout << "| 1. Schedule of student                              |" << endl;
    cout << "| 2. Schedule of class                                |" << endl;
    cout << "| 3. Students of class                                |" << endl;
    cout << "| 4. Students of uc                                   |" << endl;
    cout << "| 5. Students of year                                 |" << endl;
    cout << "| 6. Number of students registered in at least n UCs  |" << endl;
    cout << "| 7. Class occupation                                 |" << endl;//(sorting by UC, ascending or descending order, …)
    cout << "| 8. UC occupation                                    |" << endl;//ADDED; TODO:Ascending or descending order, regular order
    cout << "| 9. Year occupation                                  |" << endl;
    cout << "| a. UCs with the greatest number of students         |" << endl;
    cout << "| 0. Go back                                          |" << endl;
    cout << "|=====================================================|" << endl;
    cin >> input;

    if(input=='1'){

    }
    else if(input=='2'){

    }
    else if(input=='3'){

    }
    else if(input=='4'){

    }
    else if(input=='5'){

    }
    else if(input=='6'){

    }
    else if(input=='7'){

    }
    else if(input=='8'){
        //ADDED: shows nº of students in each uc, cannot be swapped between uc and class for now, because of name repetition - Rals
        vector<Student> students = data.students;
        vector<std::string> ucs;
        vector<int> studentsInUc;
        for(auto i=students.begin(); i!=students.end(); i++) {
            list<Class> temp = i->getClasses();
            for (auto j = temp.begin(); j != temp.end(); j++) {
                std::string code = j->getUcCode();
                if(std::find(ucs.begin(), ucs.end(), code) == ucs.end()) {
                    ucs.push_back(code);
                    studentsInUc.push_back(1);
                } else{
                    auto it = find(ucs.begin(), ucs.end(), code);
                    int index = it - ucs.begin();
                    studentsInUc[index] += 1;
                }

            }
        }
        //To do: add a way for both vectors to be linked, probably easier to sort, don't know...
        for(int i = 0; i < ucs.size(); i++){
            cout << ucs[i] << ":" << studentsInUc[i] << '\n';
            cout << "--------------------------------------" << endl;
        }
    }
    else if(input=='9'){

    }
    else if(input=='a'){

    }
    else if(input=='0'){}
    else{
        cout << "Wrong input" << endl;
    }
}

void Menu::requests() {
    char input;
    int up;
    string uc1;
    string uc2;
    string class1;
    string class2;
    cout << "|========================================|" << endl;
    cout << "|                REQUESTS                |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. Add UC                              |" << endl;
    cout << "| 2. Remove UC                           |" << endl;
    cout << "| 3. Switch UC                           |" << endl;
    cout << "| 4. Add class                           |" << endl;
    cout << "| 5. Switch class                        |" << endl;
    cout << "| 0. Go back                             |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;

    if(input=='1'){
        /*set<Student> students = data.students;
        cout << "Enter the student number: (ex.: 202059487)" << endl;
        cin >> up;
        auto it = students.find(Student(up,""));
        if(it!=students.end()){
            if(it->getClasses().size()<7){
                cout << "Enter a UC: (ex.: L.EIC001)" << endl;
                cin >> uc1;
                auto c = it->searchByUc(uc1);
                if(c.operator==(Class("",""))){
                    auto student = *it;
                    auto pos=students.find(student);
                    if(pos!=students.end()) {
                        student.addClass(Class(uc1, ""));
                        students.erase(pos);
                        students.insert(student);
                    }
                }
                else{
                    cout << "Cannot register in a UC already registered." << endl;
                }
            }
            else{
                cout << "Cannot register in more than 7 UCs." << endl;
            }
        }
        else{
            cout << "Student not found." << endl;
        }*/
    }
    else if(input=='2'){
        /*set<Student> students = data.students;
        cout << "Enter the student number: (ex.: 202059487)" << endl;
        cin >> up;
        auto it = students.find(Student(up,""));
        if(it!=students.end()){
            cout << "Enter a UC: (ex.: L.EIC001)" << endl;
            cin >> uc1;
            auto c = it->searchByUc(uc1);
            if(c.operator==(Class("",""))){
                cout << "UC not found." << endl;
            }
            else{
                auto student = *it;
                auto pos=students.find(student);
                if(pos!=students.end()) {
                    student.removeClass(c);
                    students.erase(pos);
                    students.insert(student);
                }
            }
        }
        else{
            cout << "Student not found." << endl;
        }*/
    }
    else if(input=='3'){

    }
    else if(input=='4'){

    }
    else if(input=='5'){

    }
    else if(input == '0'){}
    else{cout << "Wrong input" << endl;}
}