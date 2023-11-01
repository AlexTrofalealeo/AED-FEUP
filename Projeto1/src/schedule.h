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
    /**
     * @brief Constructor for Schedule variables
     * @param weekday The weekday of Schedule
     * @param startHour The starting hour of Schedule
     * @param endHour The ending hour of Schedule
     * @param type The type of Schedule
     * @param duration The duration of Schedule
     * @param class_ The class of Schedule
     */
    Schedule(std::string &weekday, float startHour, float endHour, std::string &type, float duration, Class &class_);
    /**
     * @brief Getter for the weekday of Schedule
     * @return The weekday of Schedule
     */
    std::string getWeekday() const;
    /**
     * @brief Function to return a value accordingly to the Schedule's weekday
     * @return The value of the weekday of Schedule
     */
    int getWeekdayValue() const;
    /**
     * @brief Setter for the weekday hour of Schedule
     * @param weekday The weekday that Schedule will be set to
     */
    void setWeekday(std::string &weekday);
    /**
     * @brief Getter for the starting hour of Schedule
     * @return The starting hour of Schedule
     */
    float getStartHour() const;
    /**
     * @brief Setter for the starting hour of Schedule
     * @param startHour The starting hour that Schedule will be set to
     */
    void setStartHour(float startHour);
    /**
     * @brief Getter for the ending hour of Schedule
     * @return The ending hour of Schedule
     */
    float getEndHour() const;
    /**
     * @brief Setter for the ending hour of Schedule
     * @param endHour The ending hour that Schedule will be set to
     */
    void setEndHour(float endHour);
    /**
     * @brief Getter for the duration of Schedule
     * @return The duration of Schedule
     */
    float getDuration() const;
    /**
     * @brief Setter for the duration of Schedule
     * @param duration The duration that Schedule will be set to
     */
    void setDuration(float duration);
    /**
     * @brief Getter for the class of Schedule
     * @return The class of Schedule
     */
    Class getClass()const;
    /**
     * @brief Setter for the class of Schedule
     * @param class_ The class that Schedule will be set to
     */
    void setClass(Class &class_);
    /**
     * @brief Getter for the type of Schedule
     * @return The type of Schedule
     */
    std::string getType() const;
    /**
     * @brief Setter for the type of Schedule
     * @param type The type that Schedule will be set to
     */
    void setType(std::string &type);
};


#endif //PROJETO1_SCHEDULE_H
