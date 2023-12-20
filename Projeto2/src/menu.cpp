//
// Created by alex_ on 24/10/2023.
//

#include <iostream>
#include <algorithm>
#include "menu.h"

void Menu::menu(){
    char input=1;
    graph.createAirports();
    graph.createAirlines();
    graph.createFlights();
    while (input!=0) {
        cout << "|========================================|" << endl;
        cout << "|                  MENU                  |" << endl;
        cout << "|========================================|" << endl;
        cout << "| 1. Airports                            |" << endl;
        cout << "| 2. Airlines                            |" << endl;
        cout << "| 3. Flights                             |" << endl;
        cout << "| 0. Quit                                |" << endl;
        cout << "|========================================|" << endl;
        cin >> input;
        if (input == '1') {
            for(auto a: graph.getVertexSet()){
                cout << "Code: " << a->getInfo();
                cout << "   Name: " << a->getName();
                cout << "   City: " << a->getCity();
                cout << "   Country: " << a->getCountry();
                cout << "   Latitude: " << a->getLatitude();
                cout << "   Longitude: " << a->getLongitude();
                cout << endl;
            }
        }
        else if (input == '2') {
            for(auto a: graph.getAirlines()){
                cout << "Code: " << a.getCode();
                cout << "   Name: " << a.getName();
                cout << "   Callsign: " << a.getCallsign();
                cout << "   Country: " << a.getCountry();
                cout << endl;
            }
        }
        else if (input == '3') {
            for(auto s: graph.getVertexSet()){
                for(auto f: s->getAdj()){
                    auto d = f.getDest();
                    cout << "Source: " << s->getInfo();
                    cout << "   Destination: " << d->getInfo();
                    cout << "   Airline: " << f.getAirline().getCode();
                    cout << endl;
                }
            }
        }
        else if (input == '0') {break;} // quit
        else { error();break;} // error message
    }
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
