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
    data.loadChanges();
    start:
    cout << "|========================================|" << endl;
    cout << "|                  MENU                  |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. Consult                             |" << endl;
    cout << "| 2. Requests                            |" << endl;
    cout << "| 3. System changes                      |" << endl;
    cout << "| 0. Quit                                |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;
    if (input=='1'){
        consult();
        goto start;
    } // consult
    else if (input=='2'){
       requests();
       goto start;
    } // requests
    else if (input=='3'){
        systemChanges();
        goto start;
    } // system changes
    else if (input == '0') {goto end;} // quit
    else {error();} // error message
    goto start;
    end:
    if(!data.changes.empty()){
        cout << "|===========================================|" << endl;
        cout << "|  QUITTING - DO YOU WANT TO SAVE CHANGES?  |" << endl;
        cout << "|===========================================|" << endl;
        cout << "| 0. No                                     |" << endl;
        cout << "| 1. Yes                                    |" << endl;
        cout << "|===========================================|" << endl;
        char inputChar;
        cin >> inputChar;
        if(inputChar){
            data.writeFiles();
        }
    }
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
    cout << "| 8. UC occupation                                    |" << endl;//ADDED; TODO:Ascending or descending order, regular order
    cout << "| 9. Year occupation                                  |" << endl;
    cout << "| 0. Go back                                          |" << endl;
    cout << "|=====================================================|" << endl;
    cin >> input;
    if (input == '1') {
        scheduleOfStudent:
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
        else {error(); goto scheduleOfStudent;}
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
        for (const Student &student : data.studentsInClass(inputString)) {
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
        for (const Student &student : data.studentsInUc(inputString)) {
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
        for (const Student &student : data.studentsInYear(inputString[0])) {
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
        if (!res.empty()) {
            cout << "     Students:" << endl;
        }
        for (const Student &student : res) {
            cout << "Name:  " << student.getName() << "     UP:   " << student.getUp() << endl;
        }
    } // n of students in at least n ucs
    else if (input == '7') {
        //ADDED: shows nº of students in each class, now with 3 possible sorting options - Rals
        vector<Student> students = data.students;
        vector<std::string> classes;
        vector<int> studentsInClass;
        for(auto i=students.begin(); i!=students.end(); i++) {
            list<Class> temp = i->getClasses();
            set<std::string> blacklist;
            for (auto j = temp.begin(); j != temp.end(); j++) {
                std::string code = j->getClassCode();
                if(blacklist.find(code) == blacklist.end()) {
                    if (std::find(classes.begin(), classes.end(), code) == classes.end()){
                        classes.push_back(code);
                        studentsInClass.push_back(1);
                    } else {
                        auto it = find(classes.begin(), classes.end(), code);
                        int index = it - classes.begin();
                        studentsInClass[index] += 1;
                    }
                    blacklist.insert(code);
                }
            }
        }
        classOccupation:
        cout << "|=====================================================|" << endl;
        cout << "|                      SORT BY                        |" << endl;
        cout << "|=====================================================|" << endl;
        cout << "| 1. Class Code                                       |" << endl;
        cout << "| 2. Ascending number of students                     |" << endl;
        cout << "| 3. Descending number of students                    |" << endl;
        cout << "| 0. Go back                                          |" << endl;
        cout << "|=====================================================|" << endl;
        cin >> input;
        if (input == '1') {
            std::vector<std::pair<std::string, int>> vPair;
            for (int i = 0; i < classes.size(); ++i) vPair.push_back(make_pair(classes[i], studentsInClass[i]));
            sort(vPair.begin(), vPair.end());
            //Both vectors are linked, sort according to the first element of each pair(default)
            cout << "--------------------------------------" << endl;
            for (int i = 0; i < classes.size(); i++) {
                cout << vPair[i].first << ":" << vPair[i].second << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '2') {
            std::vector<std::pair<int, std::string>> vPair;
            for (int i = 0; i < classes.size(); ++i) vPair.push_back(make_pair(studentsInClass[i], classes[i]));
            sort(vPair.begin(), vPair.end());
            cout << "--------------------------------------" << endl;
            for (int i = 0; i < classes.size(); i++) {
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '3'){
            std::vector<std::pair<int, std::string>> vPair;
            for (int i = 0; i < classes.size(); ++i) vPair.push_back(make_pair(studentsInClass[i], classes[i]));
            sort(vPair.begin(), vPair.end());
            reverse(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for (int i = 0; i < classes.size(); i++) {
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }

        } else if (input == '0') {goto consult;}
        else{error(); goto classOccupation;}
    } // class occupation
    else if (input == '8') {
        //ADDED&UPDATED: shows nº of students in each uc, now with 3 possible sorting options - Rals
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
        ucOccupation:
        cout << "|=====================================================|" << endl;
        cout << "|                      SORT BY                        |" << endl;
        cout << "|=====================================================|" << endl;
        cout << "| 1. UC Code                                          |" << endl;
        cout << "| 2. Ascending number of students                     |" << endl;
        cout << "| 3. Descending number of students                    |" << endl;
        cout << "| 0. Go back                                          |" << endl;
        cout << "|=====================================================|" << endl;
        cin >> input;
        if (input == '1') {
            std::vector<std::pair<std::string, int>> vPair;
            for (int i = 0; i < ucs.size(); ++i) vPair.push_back(make_pair(ucs[i], studentsInUc[i]));
            sort(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < ucs.size(); i++){
                cout << vPair[i].first << ":" << vPair[i].second << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '2') {
            std::vector<std::pair<int, std::string>> vPair;
            for (int i = 0; i < ucs.size(); ++i) vPair.push_back(make_pair(studentsInUc[i], ucs[i]));
            sort(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < ucs.size(); i++){
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '3'){
            std::vector<std::pair<int, std::string>> vPair;
            for (int i = 0; i < ucs.size(); ++i) vPair.push_back(make_pair(studentsInUc[i], ucs[i]));
            sort(vPair.begin(),vPair.end());
            reverse(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < ucs.size(); i++){
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }

        } else if (input == '0') {goto consult;}
        else{error(); goto ucOccupation;}
    } // uc occupation
    else if (input == '9') {
        //ADDED: shows nº of students in each uc, with 3 possible sorting options - Rals
        vector<Student> students = data.students;
        vector<char> years;
        vector<int> studentsInYear;
        for(auto i=students.begin(); i!=students.end(); i++) {
            list<Class> temp = i->getClasses();
            set<char> blacklist;
            for (auto j = temp.begin(); j != temp.end(); j++) {
                std::string code = j->getClassCode();
                if(blacklist.find(code[0]) == blacklist.end()) {
                    if (std::find(years.begin(), years.end(), code[0]) == years.end()){
                        years.push_back(code[0]);
                        studentsInYear.push_back(0);
                    } else {
                        auto it = find(years.begin(), years.end(), code[0]);
                        int index = it - years.begin();
                        studentsInYear[index] += 1;
                    }
                    blacklist.insert(code[0]);
                }


            }
        }
        yearOccupation:
        cout << "|=====================================================|" << endl;
        cout << "|                      SORT BY                        |" << endl;
        cout << "|=====================================================|" << endl;
        cout << "| 1. Year                                             |" << endl;
        cout << "| 2. Ascending number of students                     |" << endl;
        cout << "| 3. Descending number of students                    |" << endl;
        cout << "| 0. Go back                                          |" << endl;
        cout << "|=====================================================|" << endl;
        cin >> input;
        if (input == '1') {
            std::vector<std::pair<char, int>> vPair;
            for (int i = 0; i < years.size(); ++i) vPair.push_back(make_pair(years[i], studentsInYear[i]));
            sort(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < years.size(); i++){
                cout << vPair[i].first << ":" << vPair[i].second << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '2') {
            std::vector<std::pair<int, char>> vPair;
            for (int i = 0; i < years.size(); ++i) vPair.push_back(make_pair(studentsInYear[i], years[i]));
            sort(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < years.size(); i++){
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }
        } else if (input == '3'){
            std::vector<std::pair<int, char>> vPair;
            for (int i = 0; i < years.size(); ++i) vPair.push_back(make_pair(studentsInYear[i], years[i]));
            sort(vPair.begin(),vPair.end());
            reverse(vPair.begin(),vPair.end());
            cout << "--------------------------------------" << endl;
            for(int i = 0; i < years.size(); i++){
                cout << vPair[i].second << ":" << vPair[i].first << '\n';
                cout << "--------------------------------------" << endl;
            }

        } else if (input == '0') {goto consult;}
        else{error(); goto yearOccupation;}
    } // year occupation
    else if (input == '0') {goto end;} // go back
    else {error(); goto consult;} // error message
    end:;
}

void Menu::requests() {
    char input;
    int up;
    string uc1;
    string uc2;
    string class1;
    string class2;
    start:
    cout << "|========================================|" << endl;
    cout << "|                REQUESTS                |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. Add UC                              |" << endl;
    cout << "| 2. Remove UC                           |" << endl;
    cout << "| 3. Switch UC                           |" << endl;
    cout << "| 4. Switch class                        |" << endl;
    cout << "| 0. Go back                             |" << endl;
    cout << "|========================================|" << endl;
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
                        data.changes.push({"add", to_string(up),uc1,class1});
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
    } // add uc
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
                data.changes.push({"remove", to_string(up),uc1,c.getClassCode()});
            }
        }
    } // remove uc
    else if(input=='3'){
        vector<Student> students = data.students;
        cout << "Enter the student number: (ex.: 202059487)" << endl;
        cin >> up;
        Student student = data.findUp(up);
        if(student.operator==(Student(0,""))){
            cout << "Student not found." << endl;
        }
        else{
            cout << "Enter a UC you want to switch: (ex.: L.EIC013)" << endl;
            cin >> uc1;
            Class c1 = student.searchByUc(uc1);
            if(c1.operator==(Class("",""))){
                cout << "UC not found." << endl;
            }
            else{
                cout << "Enter the UC you want to switch to: (ex.: L.EIC001)" << endl;
                cin >> uc2;
                Class c2 = student.searchByUc(uc2);
                if(c2.operator==(Class("",""))){
                    student.removeClass(c1);
                    data.update(student);
                    data.update(c1,-1);
                    vector<Class> available = data.getAvailableClasses(uc2, student);
                    if(available.empty()){
                        cout << "Cannot register in the UC due to lack of places or incompatible schedules." << endl;
                        student.addClass(c1);
                        data.update(student);
                        data.update(c1,1);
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
                        c2=Class(uc2,class1);
                        student.addClass(c2);
                        data.update(student);
                        data.update(c2,1);
                        data.changes.push({"switch", to_string(up),uc1,c1.getClassCode(),uc2,class1});
                    }
                }
                else{
                    cout << "Cannot register in a UC already registered." << endl;
                }
            }
        }
    } // switch uc
    else if(input=='4'){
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
            Class c1 = student.searchByUc(uc1);
            if(c1.operator==(Class("",""))){
                cout << "UC not found." << endl;
            }
            else{
                student.removeClass(c1);
                data.update(student);
                data.update(c1,-1);
                vector<Class> available = data.getAvailableClasses(uc1, student);
                if(available.empty()){
                    cout << "Cannot register in the UC due to lack of places or incompatible schedules." << endl;
                    student.addClass(c1);
                    data.update(student);
                    data.update(c1,1);
                }
                else{
                    bool done = false;
                    while(!done){
                        cout << "Select one of the following classes:";
                        for(auto x:available){
                            if(x.operator==(c1)) continue;
                            cout << "  " << x.getClassCode();
                        }
                        cout << endl;
                        cin >> class1;
                        if(class1==c1.getClassCode()){
                            cout << "Cannot switch to the same class." << endl;
                            continue;
                        }
                        for(auto x:available){
                            if(x.getClassCode()==class1){
                                done=true;
                                break;
                            }
                        }
                        if(done)break;
                        cout << "Class not found." <<endl;
                    }
                    Class c2=Class(uc1,class1);
                    student.addClass(c2);
                    data.update(student);
                    data.update(c2,1);
                    data.changes.push({"switch", to_string(up),uc1,c1.getClassCode(),uc1,class1});
                }
            }
        }
    } // switch class
    else if(input=='0'){goto end;} // go back
    else{error(); goto start;} // error message
    end:;
}

void Menu::systemChanges() {
    char input;
    start:
    cout << "|========================================|" << endl;
    cout << "|             SYSTEM CHANGES             |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. View changes                        |" << endl;
    cout << "| 2. Undo last change                    |" << endl;
    cout << "| 3. Undo all changes                    |" << endl;
    cout << "| 0. Go back                             |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;
    if(input=='1'){
        stack<vector<string>> temp = data.changes;
        vector<vector<string>> mods;
        while(!temp.empty()){
            mods.push_back(temp.top());
            temp.pop();
        }
        cout << "|==================================================================================================|" << endl;
        cout << "|                                             CHANGES                                              |" << endl;
        cout << "|==================================================================================================|" << endl;
        if(mods.empty()){
            cout << "| No changes made                                                                                  |" << endl;
            cout << "|==================================================================================================|" << endl;
        }
        for(int i=mods.size()-1;i>=0;i--){
            printChange(mods[i]);
        }
    } // print changes
    else if(input=='2'){
        vector<string> last = data.changes.top();
        Student student = data.findUp(stoi(last[1]));
        Class c1 = Class(last[2],last[3]);
        if(last[0]=="add"){
            student.removeClass(c1);
            data.update(student);
            data.update(c1,-1);
        }
        else if(last[0]=="remove"){
            student.addClass(c1);
            data.update(student);
            data.update(c1,1);
        }
        else if(last[0]=="switch"){
            Class c2 = Class(last[4],last[5]);
            student.removeClass(c2);
            student.addClass(c1);
            data.update(student);
            data.update(c2,-1);
            data.update(c1,1);
        }
        data.changes.pop();
    } // undo last change
    else if(input=='3'){
        stack<vector<string>> empty;
        remove("../src/new_students_classes.csv");
        remove("../src/changes.csv");
        data.changes.swap(empty);
        data.classes.clear();
        data.students.clear();
        data.createClasses();
        data.createStudents();
    } // undo all changes
    else if(input=='0'){goto end;} // go back
    else{error(); goto start;} // error message
    end:;
}

void Menu::printChange(vector<std::string> change) {
    if(change[0]=="add"){
        cout << "Student up" << change[1] << " added to Uc: " << change[2] << " in Class: " << change[3] << endl;
    }
    else if(change[0]=="remove"){
        cout << "Student up" << change[1] << " removed from Uc: " << change[2] << " in Class: " << change[3] << endl;
    }
    else if(change[0]=="switch"){
        cout << "Student up" << change[1] << " switched from Uc: " << change[2] << " and Class: " << change[3] << " to Uc: " << change[4] << " and Class: " << change[5] << endl;
    }
    cout << "----------------------------------------------------------------------------------------------------" << endl;
}

void Menu::error() {
    cout << "|========================================|" << endl;
    cout << "|          ERROR - INVALID INPUT         |" << endl;
    cout << "|========================================|" << endl;
    cout << "|             Press any key              |" << endl;
    cout << "|========================================|" << endl;
    char inputChar;
    cin >> inputChar;
}
