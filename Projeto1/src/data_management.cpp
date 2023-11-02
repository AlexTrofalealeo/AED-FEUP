//
// Created by alex_ on 23/10/2023.
//

#include "data_management.h"

void Data_management::createClasses() {
    std::ifstream in("../data_set/classes_per_uc.csv");
    std::vector<std::string> lineV(2);
    std::string ucCode, classCode;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        ucCode = lineV[0];
        classCode = lineV[1];

        classes.push_back(Class(ucCode, classCode));
    }
}

void Data_management::createSchedules(){
    std::ifstream in("../data_set/classes.csv");
    std::vector<std::string> lineV(6);
    std::string ucCode, classCode, weekday, type;
    float startHour, endHour, duration;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        classCode = lineV[0];
        ucCode = lineV[1];
        weekday = lineV[2];
        startHour = stof(lineV[3]);
        duration = stof(lineV[4]);
        type = lineV[5];
        endHour = startHour + duration;

        schedules.push_back(Schedule(weekday, startHour, endHour, type, duration, Class(ucCode, classCode)));
    }

    //-------------------order schedules by class-----------------//
    vector<Schedule> res;
    auto cmp = [](const Schedule &a_, const Schedule &b_) {
        Class a = a_.getClass();
        Class b = b_.getClass();
        if(a.getUcCode() > b.getUcCode()) return true;
        else if(a.getUcCode() == b.getUcCode()){
            if(a.getClassCode() > b.getClassCode()) return true;
        }
        return false;
    };

    std::priority_queue<Schedule, std::vector<Schedule>, decltype(cmp)> scheduleQueue(cmp);

    // Insert schedules into the priority_queue
    for (const Schedule &schedule: schedules) {
        scheduleQueue.push(schedule);
    }
    while (!scheduleQueue.empty()) {
        Schedule topSchedule = scheduleQueue.top();
        res.push_back(topSchedule);
        scheduleQueue.pop();
    }
    schedules=res;
}

void Data_management::createStudents(){
    std::ifstream in("../src/new_students_classes.csv");
    if(!in.good()){
        in.open("../data_set/students_classes.csv");
        cout<< "Reading from: students_classes.csv" << endl;
    }
    else{
        cout<< "Reading from: new_students_classes.csv" << endl;
    }
    std::vector<std::string> lineV(4);
    std::string name, ucCode, classCode;
    int up;

    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while(std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while(std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        up = std::stoi(lineV[0]);
        name = lineV[1];
        ucCode = lineV[2];
        classCode = lineV[3];
        Class aClass=Class(ucCode,classCode);
        bool found = false;

        for (auto& student : students) {
            if (student.getUp() == up && student.getName() == name) {
                student.addClass(aClass);
                found = true;
                break;
            }
        }

        if (!found) {
            Student student(up, name);
            student.addClass(aClass);
            students.push_back(student);
        }
        this->update(aClass,1);
    }
    students=orderStudentsUp();
}

void Data_management::loadChanges(){
    string file;
    std::ifstream in("../src/changes.csv");
    if(in.is_open()){
        std::vector<std::string> lineV(6);
        std::string type, up, uc1, class1, uc2, class2;

        std::string line_r, word;

        while(std::getline(in, line_r)) {
            lineV.clear();
            std::istringstream iss(line_r);
            while(std::getline(iss, word, ',')) {
                lineV.push_back(word);
            }
            type = lineV[0];
            up = lineV[1];
            uc1 = lineV[2];
            class1 = lineV[3];
            if(type=="switch"){
                uc2=lineV[4];
                class2=lineV[5];
                changes.push({type,up,uc1,class1,uc2,class2});
            }
            else{
                changes.push({type,up,uc1,class1});
            }
        }
    }
    in.close();
}

void Data_management::writeFiles() {
    //------------------Students------------------//
    std::ofstream out("../src/new_students_classes.csv", std::ios::out | std::ios::trunc); // Open the file
    if (out.is_open()) {
        out << "StudentCode,StudentName,UcCode,ClassCode\n";
        for (auto student : students) {
            for(auto c: student.getClasses()){
                out << student.getUp() << "," << student.getName() << "," << c.getUcCode() << "," << c.getClassCode() << "\n";
            }
        }
        out.close(); // Close the file
    } else {
        std::cout << "Unable to open file." << std::endl;
    }

    //------------------Changes----------------//
    vector<vector<string>> mods;
    out.open("../src/changes.csv", std::ios::out | std::ios::trunc); // Open the file
    if (out.is_open()) {
        while(!changes.empty()){
            mods.push_back(changes.top());
            changes.pop();
        }
        for(int i=mods.size()-1;i>=0;i--){
            for(int j=0;j<mods[i].size()-1;j++){
                out << mods[i][j] << ",";
            }
            out << mods[i][mods[i].size()-1] << "\n";
        }
        out.close(); // Close the file
    } else {
        std::cout << "Unable to open file." << std::endl;
    }
}

vector<Student> Data_management::orderStudentsName() {
    vector<Student> res;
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
        res.push_back(topStudent);
        studentQueue.pop();
    }
    return res;
}

vector<Student> Data_management::orderStudentsUp() {
    vector<Student> res;
    auto cmp = [](const Student &a, const Student &b) {
        return a.getUp() > b.getUp();  // function to sort by name
    };

    std::priority_queue<Student, std::vector<Student>, decltype(cmp)> studentQueue(cmp);

    // Insert students into the priority_queue
    for (const Student &student: students) {
        studentQueue.push(student);
    }
    while (!studentQueue.empty()) {
        Student topStudent = studentQueue.top();
        res.push_back(topStudent);
        studentQueue.pop();
    }
    return res;
}

vector<Class> Data_management::orderClasses() {
    vector<Class> res;
    auto cmp = [](const Class &a, const Class &b) {
        if(a.getUcCode() > b.getUcCode()) return true;
        else if(a.getUcCode() == b.getUcCode()){
            if(a.getClassCode() > b.getClassCode()) return true;
        }
        return false;
    };

    std::priority_queue<Class, std::vector<Class>, decltype(cmp)> classQueue(cmp);

    // Insert classes into the priority_queue
    for (const Class &class_: classes) {
        classQueue.push(class_);
    }
    while (!classQueue.empty()) {
        Class topClass = classQueue.top();
        res.push_back(topClass);
        classQueue.pop();
    }
    return res;
}

void Data_management::printStudents(vector<Student> students) {
    for (Student student : students) {
        cout << "Name: " << student.getName() << "    UP: " << student.getUp() << endl;
        cout << "Classes:" << endl;
        list <Class> classes = student.getClasses();
        for (auto j = classes.begin(); j != classes.end(); j++) {
            cout << "    UcCode: " << j->getUcCode() << "    ClassCode: " << j->getClassCode() << endl;
        }
        cout << "------------------------------------------" << endl;
    }
}

void Data_management::printClasses(vector<Class> classes) {
    for (Class clas : classes) {
        cout << "UcCode: " << clas.getUcCode() << "    ClassCode: " << clas.getClassCode() << "    Number of students: " << clas.getNumOfStudents()<<endl;
        cout << "----------------------------------------------------------------" << endl;
    }
}

Student Data_management::findName(string name) {
    vector<Student> students = orderStudentsName();
    int min = 0;
    int max = (int)students.size() - 1;
    while (min <= max) {
        int mid = min + (max - min) / 2;
        if (students[mid].getName() == name) {
            return students[mid];
        }

        else if (students[mid].getName() < name) {
            min = mid + 1;
        }
        else {
            max = mid - 1;
        }
    }
    return Student(0,"");
}

Class Data_management::findClass(string classCode) {
    vector<Class> classes = orderClasses();
    int min = 0;
    int max = (int)classes.size() - 1;
    while (min <= max) {
        int mid = min + (max - min) / 2;
        if (classes[mid].getClassCode() == classCode) {
            return classes[mid];
        }

        else if (classes[mid].getClassCode() < classCode) {
            min = mid + 1;
        }
        else {
            max = mid - 1;
        }
    }
    return Class(0,"");
}

Student Data_management::findUp(int up) {
    vector<Student> students = orderStudentsUp();
    int min = 0;
    int max = (int)students.size() - 1;
    while (min <= max) {
        int mid = min + (max - min) / 2;
        if (students[mid].getUp() == up) {
            return students[mid];
        }

        else if (students[mid].getUp() < up) {
            min = mid + 1;
        }
        else {
            max = mid - 1;
        }
    }
    return Student(0,"");
}

int Data_management::findPos(Student student) {
    vector<Student> students = orderStudentsUp();
    int min = 0;
    int max = (int)students.size() - 1;
    while (min <= max) {
        int mid = min + (max - min) / 2;
        if (students[mid].getUp() == student.getUp()) {
            return mid;
        }

        else if (students[mid].getUp() < student.getUp()) {
            min = mid + 1;
        }
        else {
            max = mid - 1;
        }
    }
    return -1;
}

int Data_management::findPos(Class class_) {
    vector<Class> classes = orderClasses();
    int min = 0;
    int max = (int)classes.size() - 1;
    while (min <= max) {
        int mid = min + (max - min) / 2;
        if (classes[mid].getUcCode() == class_.getUcCode()) {
            if (classes[mid].getClassCode() == class_.getClassCode()) {
                return mid;
            }

            else if (classes[mid].getClassCode() < class_.getClassCode()) {
                min = mid + 1;
            }
            else {
                max = mid - 1;
            }
        }

        else if (classes[mid].getUcCode() < class_.getUcCode()) {
            min = mid + 1;
        }
        else {
            max = mid - 1;
        }
    }
    return -1;
}

void Data_management::update(Student student){
    int i = findPos(student);
    if(i>=0) {
        this->students[i] = student;
    }
}

void Data_management::update(Class class_,int n){
    int i = findPos(class_);
    if(i>=0){
        this->classes[i].addNumOfStudents(n);
    }
}

bool Data_management::checkScheduleCompatibility(Class class_, Student student){
    vector<vector<Schedule>> studentS = studentSchedule(student);
    vector<Schedule> classS = findUcClassSchedule(class_);
    for(auto c: classS){
        for(auto s:studentS[c.getWeekdayValue()-1]){
            if(c.getType()=="T"||s.getType()=="T") break;
            else{
                if(c.getStartHour()==s.getStartHour()) return false;
                else if(c.getStartHour()>s.getStartHour() && c.getStartHour()<s.getEndHour()) return false;
                else if(c.getStartHour()<s.getStartHour() && c.getEndHour()>s.getStartHour()) return false;
            }
        }
    }
    return true;
}

bool Data_management::checkClassBalance(Class class_) {
    for(auto c:classes){
        if(c.getUcCode()==class_.getUcCode()){
            if((class_.getNumOfStudents()-c.getNumOfStudents())>3 || (c.getNumOfStudents()-class_.getNumOfStudents())>3) return false;
        }
        else if(c.getUcCode()>class_.getUcCode()) break;
    }
    return true;
}

vector<Class> Data_management::getAvailableClasses(std::string uc,Student student) {
    vector<Class> classes = orderClasses();
    vector<Class> res;
    for(auto c:classes){
        if(c.getUcCode()==uc){
            if(c.checkVacancy()){
                if(checkClassBalance(c)) {
                    if (checkScheduleCompatibility(c, student)) {
                        res.push_back(c);
                    }
                }
            }
        }
        else if(c.getUcCode()>uc) break;
    }
    return res;
}

vector<Schedule> Data_management::orderSchedule(vector<Schedule> schedules) {
    auto cmp = [](const Schedule &a, const Schedule &b) {
        if (a.getWeekday() != b.getWeekday()) {
            return a.getWeekdayValue() < b.getWeekdayValue();
        }
        return a.getStartHour() < b.getStartHour();
    };

    sort(schedules.begin(), schedules.end(), cmp);

    return schedules;
}

vector<Schedule> Data_management::findClassSchedule(Class class_){
    vector<Schedule> classSchedule;
    for(auto schedule: schedules){
        if(schedule.getClass().getClassCode() == class_.getClassCode()){
            classSchedule.push_back(schedule);
        }
    }
    return orderSchedule(classSchedule);
}

vector<Schedule> Data_management::findUcClassSchedule(Class class_){
    vector<Schedule> classSchedule;
    for(auto schedule: schedules){
        if(schedule.getClass().operator==(class_)){
            classSchedule.push_back(schedule);
        }
        else if(class_.operator<(schedule.getClass())) break;
    }
    return classSchedule;
}


vector<vector<Schedule>> Data_management::studentSchedule(Student student){
    vector<Schedule> temp;
    for (Class clas : student.getClasses()) {
        for(auto x: findUcClassSchedule(clas)){
            temp.push_back(x);
        }
    }
    temp=orderSchedule(temp);
    vector<vector<Schedule>> res(5);
    for(auto x:temp){
                res[x.getWeekdayValue()-1].push_back(x);
    }
    return res;
}

void Data_management::printSchedules(vector<Schedule> schedules) {
    for(int i=0; i<schedules.size();i++){
        cout << "UcCode: " << schedules[i].getClass().getUcCode() << "    ClassCode: " << schedules[i].getClass().getClassCode() <<endl;
        cout << "Weekday: " << schedules[i].getWeekday() << endl;
        cout << "Time: " << schedules[i].getStartHour() << "h - " << schedules[i].getEndHour() << "h (" << schedules[i].getDuration() << "h)" << endl;
        cout << "Type: " << schedules[i].getType() << endl;
        cout << "--------------------------------------" << endl;
    }
}

void Data_management::printSchedule(vector<vector<Schedule>> schedule) {
    for (vector<Schedule> day : schedule) {
        if (day.size() == 0) {
            continue;
        }
        else {
            vector<Schedule> orderedDay = orderSchedule(day);
            cout << "Weekday: " << orderedDay[0].getWeekday() << endl;
            for (Schedule clas : orderedDay) {
                cout << "UcCode: " << clas.getClass().getUcCode() << "    ClassCode: " << clas.getClass().getClassCode() <<endl;
                cout << "Time: " << clas.getStartHour() << "h - " << clas.getEndHour() << "h (" << clas.getDuration() << "h)" << endl;
                cout << "Type: " << clas.getType() << endl;
            }
            cout << "--------------------------------------" << endl;
        }
    }
}

void Data_management::printSchedule(vector<Schedule> schedule) {
    string lastWeekday = "";
    for (Schedule clas: schedule) {
        if (lastWeekday != clas.getWeekday()) {
            cout << "--------------------------------------" << endl;
            cout << "Weekday: " << clas.getWeekday() << endl;
            lastWeekday = clas.getWeekday();
        }
        cout << "UcCode: " << clas.getClass().getUcCode() << "    ClassCode: " << clas.getClass().getClassCode() << endl;
        cout << "Time: " << clas.getStartHour() << "h - " << clas.getEndHour() << "h (" << clas.getDuration() << "h)" << endl;
        cout << "Type: " << clas.getType() << endl;
    }
}

vector<Student> Data_management::studentsInClass(string className) {
    vector<Student> students = orderStudentsName();
    vector<Student> uniqueStudents;
    for (Student student : students) {
        bool found = false;
        for (Student uniqueStudent : uniqueStudents) {
            if (uniqueStudent.getUp() == student.getUp() && uniqueStudent.getName() == student.getName()) {
                found = true;
                break;
            }
        }
        if (!found) {
            list<Class> classes = student.getClasses();
            for (Class clas : classes) {
                if (clas.getClassCode() == className) {
                    uniqueStudents.push_back(student);
                    break;
                }
            }
        }
    }
    return uniqueStudents;
}

vector<Student> Data_management::studentsInUc(string ucName) {
    vector<Student> students = orderStudentsName();
    vector<Student> uniqueStudents;
    for (Student student : students) {
        bool found = false;
        for (Student uniqueStudent : uniqueStudents) {
            if (uniqueStudent.getUp() == student.getUp() && uniqueStudent.getName() == student.getName()) {
                found = true;
                break;
            }
        }
        if (!found) {
            list<Class> classes = student.getClasses();
            for (Class clas : classes) {
                if (clas.getUcCode() == ucName) {
                    uniqueStudents.push_back(student);
                    break;
                }
            }
        }
    }
    return uniqueStudents;
}

vector<Student> Data_management::studentsInYear(char year) {
    vector<Student> students = orderStudentsName();
    vector<Student> uniqueStudents;
    for (Student student : students) {
        bool found = false;
        for (Student uniqueStudent : uniqueStudents) {
            if (uniqueStudent.getUp() == student.getUp() && uniqueStudent.getName() == student.getName()) {
                found = true;
                break;
            }
        }
        if (!found) {
            list<Class> classes = student.getClasses();
            for (Class clas : classes) {
                if (clas.getClassCode()[0] == year) {
                    uniqueStudents.push_back(student);
                    break;
                }
            }
        }
    }
    return uniqueStudents;
}
