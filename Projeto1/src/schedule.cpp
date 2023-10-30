//
// Created by alex_ on 23/10/2023.
//

#include "schedule.h"

std::string Schedule::getWeekday() const{
    return this->weekday;
}

void Schedule::setWeekday(std::string weekday){
    this->weekday=weekday;
}

float Schedule::getStartHour() const{
    return this->startHour;
}

void Schedule::setStartHour(float startHour){
    this->startHour=startHour;
}

float Schedule::getEndHour() const{
    return this->endHour;
}

void Schedule::setEndHour(float endHour){
    this->endHour=endHour;
}

float Schedule::getDuration() const{
    return this->duration;
}

void Schedule::setDuration(float duration){
    this->duration=duration;
}

Class Schedule::getClass()const{
    return this->class_;
}

void Schedule::setClass(Class class_){
    this->class_=class_;
}

std::string Schedule::getType() const{
    return this->type;
}

void Schedule::setType(std::string type){
    this->type=type;
}

Schedule::Schedule(std::string weekday, float startHour, float endHour, std::string type, float duration, Class class_) : weekday(weekday), startHour(startHour), endHour(endHour), type(type), duration(duration),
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
}
