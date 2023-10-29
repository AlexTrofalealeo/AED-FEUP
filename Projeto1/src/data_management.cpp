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
}

void Data_management::createStudents(){
    std::ifstream in("../data_set/students_classes.csv");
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

    // Insert students into the priority_queue
    for (const Class &class_: classes) {
        classQueue.push(class_);
    }
    while (!classQueue.empty()) {
        Class topStudent = classQueue.top();
        res.push_back(topStudent);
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
