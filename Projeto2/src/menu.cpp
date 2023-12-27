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
        cout << "| 4. Statistics                          |" << endl;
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
        else if(input == '4') {statistics();}
        else if (input == '0') {break;} // quit
        else { error();break;} // error message
    }
}

void Menu::statistics(){
    char input=1;
    while (input!=0) {
        cout << "|======================================================================================|" << endl;
        cout << "|                                      STATISTICS                                      |" << endl;
        cout << "|======================================================================================|" << endl;
        cout << "| 1. Number of airports and available flights                                          |" << endl;
        cout << "| 2. Number of flights out of an airport                                               |" << endl;
        cout << "| 3. Number of flights per city/airline                                                |" << endl;
        cout << "| 4. Number of different countries that a given airport/city flies to                  |" << endl;
        cout << "| 5. Number of destinations available for an airport                                   |" << endl;
        cout << "| 6. Number of reachable destinations from an airport in a maximum number of X stops   |" << endl;
        cout << "| 7. Trip with more stops                                                              |" << endl;
        cout << "| 8. Top-k airport with the greatest air traffic capacity                              |" << endl;
        cout << "| 9. Essential airports                                                                |" << endl;
        cout << "| 0. Back                                                                              |" << endl;
        cout << "|======================================================================================|" << endl;
        cin >> input;
        if (input == '1') {}
        else if (input == '2') {}
        else if (input == '3') {}
        else if (input == '4') {}
        else if (input == '5') {}
        else if (input == '6') {}
        else if (input == '7') {
            int max = 0;
            vector<pair<string, string>> maxTrips = graph.maxTrip(max);
            cout << "Maximum number of stops: " << max << endl;
            for (auto t: maxTrips) {
                cout << "Source: " << t.first << "   Destination: " << t.second << endl;
            }
        } // max trip
        else if (input == '8') {
            int k;
            cout << "Input the number of airports to be printed." << endl;
            cin >> k;
            graph.topAirTraffic(k);
        } // top-k capacity airports
        else if (input == '9') {
            unordered_set<string> res = graph.articulationPoints();
            for (auto v: res) {
                cout << v << endl;
            }
        } // essential airports
        else if (input == '0') { break; } // go back
        else {
            error();
            break;
        } // error message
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
