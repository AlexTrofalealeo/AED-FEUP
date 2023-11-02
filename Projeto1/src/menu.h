//
// Created by alex_ on 24/10/2023.
//
#include <stack>
#include "data_management.h"

#ifndef PROJETO1_MENU_H
#define PROJETO1_MENU_H


class Menu {
private:
    Data_management data;
public:
    /**
     * @brief Initializes the menu
     */
    void menu();
    /**
     * @brief Initializes the consult menu
     */
    void consult();
    /**
     * @brief Initializes the requests menu
     */
    void requests();
    /**
     * @brief Initializes the system changes menu
     */
    void systemChanges();
    /**
     * @brief Prints a system change
     * @param change The change to print
     */
    void printChange(vector<string>);
    /**
     * @brief Prints the error screen
     */
     static void error();
};


#endif //PROJETO1_MENU_H
