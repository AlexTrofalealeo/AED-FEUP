//
// Created by alex_ on 24/10/2023.
//

#include <iostream>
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
    } // see students
    else if(input=='2'){
        data.printClasses(data.orderClasses());
    } // see classes
    else if(input=='3'){
        data.printSchedules(data.schedules);
    } // see schedules
    else if(input=='4'){
        consult();
        goto start;
    } // consult
    else if(input=='5'){
       requests();
       goto start;
    } // requests
    else if(input == '0') {goto end;}
    else{cout << "Wrong input" << endl;}
    goto start;
    end:;
}

void Menu::consult() {
    char input;
    consult:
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
    cout << "| 8. UC occupation                                    |" << endl;
    cout << "| 9. Year occupation                                  |" << endl;
    cout << "| a. UCs with the greatest number of students         |" << endl;
    cout << "| 0. Go back                                          |" << endl;
    cout << "|=====================================================|" << endl;
    cin >> input;
    if (input == '1') {
        cout << "|========================================|" << endl;
        cout << "|               SEARCH BY                |" << endl;
        cout << "|========================================|" << endl;
        cout << "| 1. Search by Name                      |" << endl;
        cout << "| 2. Search by UP                        |" << endl;
        cout << "| 0. Go Back                             |" << endl;
        cout << "|========================================|" << endl;
        cin >> input;
        if (input == '1') {
            cout << "|========================================|" << endl;
            cout << "|              ENTER NAME                |" << endl;
            cout << "|========================================|" << endl;
            string inputString;
            getline(cin >> ws, inputString);
            vector<vector<Schedule>> schedule = data.studentSchedule(data.findName(inputString));
            data.printSchedule(schedule);
        } else if (input == '2') {
            cout << "|========================================|" << endl;
            cout << "|                ENTER UP                |" << endl;
            cout << "|========================================|" << endl;
            int inputInt;
            cin >> inputInt;
            cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            vector<vector<Schedule>> schedule = data.studentSchedule(data.findUp(inputInt));
            data.printSchedule(schedule);
        } else if (input == '0') { goto consult; }
    } //schedule of student
    else if (input == '2') {
        cout << "|========================================|" << endl;
        cout << "|            ENTER CLASS CODE            |" << endl;
        cout << "|========================================|" << endl;
        string inputString;
        getline(cin >> ws, inputString);
        vector<Schedule> schedule = data.findClassSchedule(data.findClass(inputString));
        data.printSchedule(schedule);
    } // schedule of class
    else if (input == '3') {
        cout << "|========================================|" << endl;
        cout << "|            ENTER CLASS CODE            |" << endl;
        cout << "|========================================|" << endl;
        string inputString;
        getline(cin >> ws, inputString);
        cout << "     Students:" << endl;
        for (Student student : data.studentsInClass(inputString)) {
            cout << "Name:  " << student.getName() << "     UP:   " << student.getUp() << endl;
        }
    } // students of class
    else if (input == '4') {
        cout << "|========================================|" << endl;
        cout << "|              ENTER UC CODE             |" << endl;
        cout << "|========================================|" << endl;
        string inputString;
        getline(cin >> ws, inputString);
        cout << "     Students:" << endl;
        for (Student student : data.studentsInUc(inputString)) {
            cout << "Name:  " << student.getName() << "     UP:   " << student.getUp() << endl;
        }
    } // students of uc
    else if (input == '5') {
        cout << "|========================================|" << endl;
        cout << "|               ENTER YEAR               |" << endl;
        cout << "|========================================|" << endl;
        string inputString;
        getline(cin >> ws, inputString);
        cout << "     Students:" << endl;
        for (Student student : data.studentsInYear(inputString[0])) {
            cout << "Name:  " << student.getName() << "     UP:   " << student.getUp() << endl;
        }
    } // students of year
    else if (input == '6') {
        int inputInt;
        cout << "|========================================|" << endl;
        cout << "|             ENTER UC AMOUNT            |" << endl;
        cout << "|========================================|" << endl;
        cin >> inputInt;
        vector<Student> res;
        for (Student student : data.students) {
            if (student.numberUcs() >= inputInt) {
                res.push_back(student);
            }
        }
        cout << "   Number of Students:" << res.size() << endl;
        if (res.size() != 0) {
            cout << "     Students:" << endl;
        }
        for (Student student : res) {
            cout << "Name:  " << student.getName() << "     UP:   " << student.getUp() << endl;
        }
    }
    else if (input == '7') {

    }
    else if (input == '8') {

    }
    else if (input == '9') {

    }
    else if (input == 'a') {

    }
    else if (input == '0') { goto end; }
    else {
        cout << "Wrong input" << endl;
        goto consult;
    }
    end:;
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
    start:
    cin >> input;

    if(input=='1'){
        vector<Student> students = data.students;
        cout << "Enter the student number: (ex.: 202059487)" << endl;
        cin >> up;
        Student student = data.findUp(up);
        if(student.operator==(Student(0,""))){
            cout << "Student not found." << endl;
        }
        else{
            if(student.getClasses().size()<7){
                cout << "Enter a UC: (ex.: L.EIC001)" << endl;
                cin >> uc1;
                Class c = student.searchByUc(uc1);
                if(c.operator==(Class("",""))){
                    vector<Class> available = data.getAvailableClasses(uc1, student);
                    if(available.empty()){
                        cout << "Cannot register in the UC due to lack of places or incompatible schedules." << endl;
                    }
                    else{
                        bool done = false;
                        while(!done){
                            cout << "Select one of the following classes:";
                            for(auto x:available){
                                cout << "  " << x.getClassCode();
                            }
                            cout << endl;
                            cin >> class1;
                            for(auto x:available){
                                if(x.getClassCode()==class1){
                                    done=true;
                                    break;
                                }
                            }
                            if(done)break;
                            cout << "Class not found." <<endl;
                        }
                        c=Class(uc1,class1);
                        student.addClass(c);
                        data.update(student);
                        data.update(c,1);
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
    }
    else if(input=='2'){
        vector<Student> students = data.students;
        cout << "Enter the student number: (ex.: 202059487)" << endl;
        cin >> up;
        Student student = data.findUp(up);
        if(student.operator==(Student(0,""))){
            cout << "Student not found." << endl;
        }
        else{
            cout << "Enter a UC: (ex.: L.EIC013)" << endl;
            cin >> uc1;
            Class c = student.searchByUc(uc1);
            if(c.operator==(Class("",""))){
                cout << "UC not found." << endl;
            }
            else{
                student.removeClass(c);
                data.update(student);
                data.update(c,-1);
            }
        }
    }
    else if(input=='3'){

    }
    else if(input=='4'){

    }
    else if(input=='5'){

    }
    else if(input=='0'){goto end;}
    else{
        cout << "Wrong input" << endl;
        goto start;
    }
    end:;
}
