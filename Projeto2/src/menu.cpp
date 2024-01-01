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
    graph.createFlights({});
    while (input!=0) {
        if(filtered==true){
            graph.createFlights({});
            filtered=false;
        }
        cout << "|========================================|" << endl;
        cout << "|                  MENU                  |" << endl;
        cout << "|========================================|" << endl;
        cout << "| 1. Airports                            |" << endl;
        cout << "| 2. Airlines                            |" << endl;
        cout << "| 3. Flights                             |" << endl;
        cout << "| 4. Statistics                          |" << endl;
        cout << "| 5. Best Flight Options                 |" << endl;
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
                cout << "   Call Sign: " << a.getCallsign();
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
        else if(input == '5') {bestFlightOptions();}
        else if (input == '0') {break;} // quit
        else { error();} // error message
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
        if (input == '1') {
            int airports = 0;
            int flights = 0;
            for (auto airport : graph.getVertexSet()){
                airports++;
                for (auto flight : airport->getAdj()) {
                    flights++;
                }
            }
            cout << "Number of airports: " << airports << endl;
            cout << "Number of flights: " << flights << endl;
        } // nº flights/airports
        else if (input == '2') {
            string k;
            cout << "Input the code or name of the airport." << endl;
            cin.ignore();  // To clear the input buffer
            getline(cin, k);
            int count = 0, numA = 0;
            string name;
            if (k.length() == 3) {
                for (auto airport : graph.getVertexSet()) {
                    if (airport->getInfo() == k) {
                        numA = airport->differentAirlines();
                        name = airport->getName();
                        for (auto flight : airport->getAdj()) {
                            count++;
                        }
                    }
                }
            }
            else {
                k.erase(std::remove_if(k.begin(), k.end(), ::isspace), k.end());
                transform(k.begin(), k.end(), k.begin(), ::tolower);
                for (auto airport : graph.getVertexSet()) {
                    string airportName = airport->getName();
                    airportName.erase(std::remove_if(airportName.begin(), airportName.end(), ::isspace), airportName.end());
                    transform(airportName.begin(), airportName.end(), airportName.begin(), ::tolower);
                    if (airportName == k) {
                        numA = airport->differentAirlines();
                        name = airport->getName();
                        for (auto flight : airport->getAdj()) {
                            count++;
                        }
                    }
                }
            }
            if (count != 0) {
                cout << name << " has " << count << " outgoing flights from " << numA << " different airlines."<<  endl;
            }
            else {
                error();
            }
        } // nº flights out of an airport
        else if (input == '3') {
            string k;
            cout << "Input the name of the airline or city." << endl;
            cin.ignore();  // To clear the input buffer
            getline(cin, k);
            int ci = 0, co = 0, ct = 0;
            for (auto airport : graph.getVertexSet()) {
                if (k == airport->getCity()) {
                    ci += airport->getIndegree();
                    co += airport->getAdj().size();
                }
                else {
                    for (auto flight : airport->getAdj()) {
                        if (k == flight.getAirline().getCode() || k == flight.getAirline().getCallsign() || k == flight.getAirline().getName()) {
                            ct++;
                        }
                    }
                }
            }
            if (ct == 0 && ci == 0 && co == 0) {
                error();
            }
            else if (ct == 0) {
                cout << k << " has " << ci << " ingoing flights and " << co << " outgoing flights (" << ci+co << " total)." << endl;
            }
            else if (ci == 0 && co == 0) {
                cout << k << " has " << ct << " total flights" << endl;
            }
        } // nº flights of city/airline
        else if (input == '4') {
            string k;
            cout << "Input the name of the airport or city." << endl;
            cin.ignore();  // To clear the input buffer
            getline(cin, k);
            int ct = 0, at = 0;
            vector<string> countries;
            for (auto airport : graph.getVertexSet()) {
                if (k == airport->getCity()) {
                    airport->differentCountries(countries);
                    ct = countries.size();
                }
                else if (k == airport->getName() || k == airport->getInfo()){
                    airport->differentCountries(countries);
                    at = countries.size();
                }
            }
            if (ct == 0 && at == 0) {
                error();
            }
            else if (at == 0) {
                cout << k << " flies directly to " << ct << " different countries." << endl;
            }
            else if (ct == 0) {
                cout << k << " flies directly to " << at << " different countries." << endl;
            }
        } // nº countries from an airport/city
        else if (input == '5') {
            string k;
            cout << "Input the name or code of the airport." << endl;
            cin.ignore();  // To clear the input buffer
            getline(cin, k);
            vector<string> countries, cities, airports;
            string airName = "";
            for (auto airport : graph.getVertexSet()) {
                if (k == airport->getInfo() || k == airport->getName()) {
                    airName = airport->getName();
                    airport->differentCountries(countries);
                    airport->differentCities(cities);
                    airport->differentAirports(airports);
                }
            }
            if (airName == "") {
                error();
            }
            else {
                cout << airName << " has direct flights to " << airports.size() << " airports, located in " << cities.size() << " cities from " << countries.size() << " different countries." << endl;
            }
        } // nº destinations from airport
        else if (input == '6') {
            string k;
            cout << "Input the name or code of the airport." << endl;
            cin.ignore();  // To clear the input buffer
            getline(cin, k);
            int x;
            cout << "Input the maximum number of lay-overs." << endl;
            cin >> x;
            cin.ignore();  // To clear the input buffer
            string name;
            vector<string> airports, cities, countries;
            for (auto airport : graph.getVertexSet()) {
                airport->setVisited(false);
            }
            for (auto airport : graph.getVertexSet()) {
                if (k == airport->getInfo() || k == airport->getName()) {
                    name = airport->getName();
                    if (x == 0) {
                        airport->differentAirports(airports);
                        airport->differentCities(cities);
                        airport->differentCountries(countries);
                    }
                    else {
                        graph.airportsAtDistance(airport, x, airports, cities, countries);
                    }
                    break;
                }
            }
            if (airports.empty()) {
                error();
            }
            else {
                cout << "From " << name << " and with no more than " << x << " lay-overs you can reach " << airports.size() << " airports, " << cities.size() << " cities and " << countries.size() << " countries." << endl;
            }
        }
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
        } // error message
    }
}

void Menu::bestFlightOptions(){
    char input=1;
    string i1, i2;
    vector<string> s, d;
    while (input!=0) {
        while (input != 0) {
            cout << "|========================================|" << endl;
            cout << "|           BEST FLIGHT OPTIONS          |" << endl;
            cout << "|========================================|" << endl;
            cout << "|                 SOURCE                 |" << endl;
            cout << "|----------------------------------------|" << endl;
            cout << "| 1. Airport code or name                |" << endl;
            cout << "| 2. City                                |" << endl;
            cout << "| 3. Geographical coordinates            |" << endl;
            cout << "| 0. Back                                |" << endl;
            cout << "|========================================|" << endl;
            cin >> input;
            cin.ignore();
            if (input == '1') {
                cout << "Source airport:" << endl;
                getline(cin,i1);
                s = graph.findAirportByName(i1);
                if(!s.empty()) break;
            }
            else if (input == '2') {
                cout << "Source city:" << endl;
                getline(cin,i1);
                s = graph.findAirportByCity(i1);
                if(!s.empty()) break;
            }
            else if (input == '3') {
                cout << "Source Latitude:" << endl;
                getline(cin, i1);
                cout << "Source Longitude:" << endl;
                getline(cin, i2);
                if(i1!="" && i2!="") {
                    s = graph.findAirportByCoordinates(i1, i2);
                    if (!s.empty()) break;
                }
            }
            else if (input == '0') {break;}
            else {
                error();
                continue;
            } // error message
            cout << "No source available!" << endl;
        }
        if (input == '0') {break;}
        while (input != 0) {
            cout << "|========================================|" << endl;
            cout << "|           BEST FLIGHT OPTIONS          |" << endl;
            cout << "|========================================|" << endl;
            cout << "|              DESTINATION               |" << endl;
            cout << "|----------------------------------------|" << endl;
            cout << "| 1. Airport code or name                |" << endl;
            cout << "| 2. City                                |" << endl;
            cout << "| 3. Geographical coordinates            |" << endl;
            cout << "| 0. Back                                |" << endl;
            cout << "|========================================|" << endl;
            cin >> input;
            cin.ignore();
            if (input == '1') {
                cout << "Destination airport:" << endl;
                getline(cin,i1);
                d = graph.findAirportByName(i1);
                if(!d.empty()) break;
            }
            else if (input == '2') {
                cout << "Destination city:" << endl;
                getline(cin,i1);
                d = graph.findAirportByCity(i1);
                if(!d.empty()) break;
            }
            else if (input == '3') {
                cout << "Destination Latitude:" << endl;
                getline(cin, i1);
                cout << "Destination Longitude:" << endl;
                getline(cin, i2);
                if(i1!="" && i2!="") {
                    d = graph.findAirportByCoordinates(i1, i2);
                    if (!d.empty()) break;
                }
            }
            else if (input == '0') {break;}
            else {
                error();
                continue;
            } // error message
            cout << "No destination available!" << endl;
        }
        if (input == '0') {break;}
        int n = filter();
        cout << "Finding best option..." << endl;
        auto options = graph.bestOption(s,d);
        if(options.empty()) cout << "Trip not possible." << endl;
        else {
            for (int i = 0;i<options.size();i++) {
                unordered_set<string> air__;
                for (auto x: options[i]) {
                    air__.insert(x[2]);
                }
                if(air__.size()<=n){
                    cout << "Option " << i + 1 << ": (" << options[i].size() << " stops)" << endl;
                    for (auto x: options[i]) {
                        cout << x[0] << " -> " << x[1] << " (" << x[2] << ")\n";
                    }
                }
            }
        }
    }
}

int Menu::filter(){
    char input=0;
    int num=9999;
    string airline="empty";
    vector<string> airlines;
    cout << "|========================================|" << endl;
    cout << "|                 FILTER                 |" << endl;
    cout << "|========================================|" << endl;
    cout << "| 1. Filter by airlines                  |" << endl;
    cout << "| 2. Filter by number of airlines        |" << endl;
    cout << "| 0. No filter                           |" << endl;
    cout << "|========================================|" << endl;
    cin >> input;
    cin.ignore();
    if (input == '1') {
        while(airline!=""){
            cout << "Select Airline:" << endl;
            getline(cin, airline);
            if(airline=="")break;
            airlines.push_back(airline);
        }
        if(!airlines.empty()) {
            cout << "Filtering flights..." << endl;
            graph.createFlights(airlines);
            filtered=true;
        }
    }
    else if (input == '2') {
        if(filtered==true){
            graph.createFlights({});
            filtered=false;
        }
        cout << "Maximum Number of Airlines:" << endl;
        cin >> num;
    }
    else if (input == '0') {
        if(filtered==true){
            graph.createFlights({});
            filtered=false;
        }
    }
    else {
        error();
    } // error message
    return num;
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
