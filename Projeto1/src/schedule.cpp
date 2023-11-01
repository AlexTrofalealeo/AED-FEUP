//
// Created by alex_ on 23/10/2023.
//

#include "schedule.h"

std::string Schedule::getWeekday() const{
    return this->weekday;
}

void Schedule::setWeekday(std::string &weekday_){
    this->weekday=weekday_;
}

float Schedule::getStartHour() const{
    return this->startHour;
}

void Schedule::setStartHour(float startHour_){
    this->startHour=startHour_;
}

float Schedule::getEndHour() const{
    return this->endHour;
}

void Schedule::setEndHour(float endHour_){
    this->endHour=endHour_;
}

float Schedule::getDuration() const{
    return this->duration;
}

void Schedule::setDuration(float duration_){
    this->duration=duration_;
}

Class Schedule::getClass()const{
    return this->class_;
}

void Schedule::setClass(Class &clas){
    this->class_=clas;
}

std::string Schedule::getType() const{
    return this->type;
}

void Schedule::setType(std::string &type_){
    this->type=type_;
}

Schedule::Schedule(std::string &weekday, float startHour, float endHour, std::string &type, float duration, Class &class_) : weekday(weekday), startHour(startHour), endHour(endHour), type(type), duration(duration),
                                                                                                                          class_(class_){}

int Schedule::getWeekdayValue() const {
    if (this->weekday == "Monday") {
        return 1;
    }
    if (this->weekday == "Tuesday") {
        return 2;
    }
    if (this->weekday == "Wednesday") {
        return 3;
    }
    if (this->weekday == "Thursday") {
        return 4;
    }
    if (this->weekday == "Friday") {
        return 5;
    }
    else {
        return -1;
    }
}
