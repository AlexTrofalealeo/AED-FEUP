//
// Created by alex_ on 23/10/2023.
//
#include "class.h"

#ifndef PROJETO1_SCHEDULE_H
#define PROJETO1_SCHEDULE_H


class Schedule {
private:
    std::string weekday;
    float startHour;
    float endHour;
    std::string type;
    float duration;
    Class class_;
public:

    std::string getWeekday() const;

    int getWeekdayValue() const;

    void setWeekday(std::string weekday);

    float getStartHour() const;

    void setStartHour(float startHour);

    float getEndHour() const;

    void setEndHour(float endHour);

    float getDuration() const;

    void setDuration(float duration);

    Class getClass()const;

    void setClass(Class class_);

    std::string getType() const;

    void setType(std::string type);

    Schedule(std::string weekday, float startHour, float endHour, std::string type, float duration, Class class_);

};


#endif //PROJETO1_SCHEDULE_H
