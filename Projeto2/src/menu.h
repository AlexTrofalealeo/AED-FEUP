//
// Created by alex_ on 24/10/2023.
//
#ifndef PROJETO2_MENU_H
#define PROJETO2_MENU_H

#include <stack>
#include "Graph.h"

class Menu {
private:
    Graph<string> graph;
    bool filtered=false;
public:
    /**
     * @brief Initializes the menu
     */
    void menu();
    /**
     * @brief Initializes the statistics menu
     */
    void statistics();
    /**
     * @brief Initializes the best flight options menu
     */
    void bestFlightOptions();
    /**
     * @brief Opens the filter menu
     * @return The maximum number of airlines
     */
    int filter();
    /**
     * @brief Prints the error screen
     */
     static void error();
};


#endif //PROJETO2_MENU_H
