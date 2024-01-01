/*
 * Graph.h
 */
#ifndef GRAPH_H_
#define GRAPH_H_

#include <cstddef>
#include <vector>
#include <queue>
#include <stack>
#include <list>
#include <fstream>
#include <sstream>
#include <iostream>
#include <unordered_set>
#include "cmath"

using namespace std;

template <class T> class Edge;
template <class T> class Graph;
template <class T> class Vertex;
template <class T> class Airline;


/****************** Provided structures  ********************/

template <class T>
class Vertex {
    T info;                // contents
    string name;
    string city;
    string country;
    double latitude;
    double longitude;
    vector<Edge<T> > adj;  // list of outgoing edges
    bool visited;          // auxiliary field
    bool processing;       // auxiliary field
    int indegree;          // auxiliary field
    int num;               // auxiliary field
    int low;               // auxiliary field
    /**
     * @brief Adds a flight to the graph from the specified airport
     * @param dest The airport of destination
     * @param airline The airline of the new flight
     * @param w The weight of the flight
     */
    void addEdge(Vertex<T> *dest, Airline<T> airline, double w);
    /**
     * Removes a flight from the system
     * @param d The destination of the flight to be removed
     * @param airline The airline of the flight to be removed
     * @return Returns true if successful, false otherwise
     */
    bool removeEdgeTo(Vertex<T> *d, Airline<T> airline);
public:
    /**
     * Constructor for the Vertex class (airports)
     * @param in The code of the new airport
     * @param name The full name of the new airport
     * @param city The city of the new airport
     * @param country The country of the new airport
     * @param latitude The latitude of the new airport
     * @param longitude The longitude of the new airport
     */
    Vertex(T in, string name, string city, string country, float latitude, float longitude);
    /**
     * Getter for the code of the airport
     * @return Returns the code of the airport
     */
    T getInfo() const;
    /**
     * Setter for the code of the airport
     * @param in The new code of the airport
     */
    void setInfo(T in);
    /**
     * Getter for the name of the airport
     * @return Returns the name of the airport
     */
    string getName() const;
    /**
     * Setter for the name of the airport
     * @param name The new name of the airport
     */
    void setName(string name);
    /**
     * Getter for the city of the airport
     * @return Returns the city of the airport
     */
    string getCity() const;
    /**
     * Setter for the city of the airport
     * @param city The new city of the airport
     */
    void setCity(string city);
    /**
     * Getter for the country of the airport
     * @return Returns the country of the airport
     */
    string getCountry() const;
    /**
     * Setter for the country of the airport
     * @param country The new country of the airport
     */
    void setCountry(string country);
    /**
     * Getter for the latitude of the airport
     * @return Returns the latitude of the airport
     */
    float getLatitude() const;
    /**
     * Setter for the latitude of the airport
     * @param latitude The new name of the airport
     */
    void setLatitude(float latitude);
    /**
     * Getter for the longitude of the airport
     * @return Returns the longitude of the airport
     */
    float getLongitude() const;
    /**
     * Setter for the longitude of the airport
     * @param longitude The new name of the airport
     */
    void setLongitude(float longitude);
    /**
     * Getter for the visited status of an airport
     * @return Returns true if visited, false otherwise
     */
    bool isVisited() const;
    /**
     * Setter for the visited status of the airport
     * @param v The new status of the visited variable
     */
    void setVisited(bool v);
    /**
     * Getter for the processing status of an airport
     * @return Returns true if processing, false otherwise
     */
    bool isProcessing() const;
    /**
     * Setter for the processing status of the airport
     * @param p The new status of the processing variable
     */
    void setProcessing(bool p);
    /**
     * Getter of the vector of flights of an airport
     * @return The vector with all outgoing flights from the airport
     */
    const vector<Edge<T>> &getAdj() const;
    /**
     * Setter of the vector of flights of an airport
     * @param adj The new vector with all outgoing flights from the airport
     */
    void setAdj(const vector<Edge<T>> &adj);
    /**
     * Getter for the in degree of the airport
     * @return The in degree of the airport
     */
    int getIndegree() const;
    /**
     * Setter for the in degree of the airport
     * @param indegree The new in degree of the airport
     */
    void setIndegree(int indegree);
    /**
     * Getter for the num auxiliary field of the airport
     * @return The num of the airport
     */
    int getNum() const;
    /**
     * Setter for the num auxiliary field of the airport
     * @param num The new num of the airport
     */
    void setNum(int num);
    /**
     * Getter for the low auxiliary field of the airport
     * @return The low of the airport
     */
    int getLow() const;
    /**
     * Setter for the low auxiliary field of the airport
     * @param low The new low of the airport
     */
    void setLow(int low);
    /**
     * Function that calculates the number of different airlines with outgoing flights from an airport
     * @return The number of distinct airlines
     */
    int differentAirlines();
    /**
     * Updates a vector with all the countries with direct flights from the airport that are not already in the vector
     * @param countries The vector that will be updated
     */
    void differentCountries(vector<string> &countries);
    /**
     * Updates a vector with all the cities with direct flights from the airport that are not already in the vector
     * @param cities The vector that will be updated
     */
    void differentCities(vector<string> &cities);
    /**
     * Updates a vector with all the codes of the airports with direct flights from the airport that are not already in the vector
     * @param airports The vector that will be updated
     */
    void differentAirports(vector<string> &airports);

    friend class Graph<T>;
};

template <class T>
class Airline {
    T code;
    string name;
    string callsign;
    string  country;
public:
    /**
     * Constructor for the Airline Class
     * @param code The code of the airline
     * @param name The name of the airline
     * @param callsign The call sign of the airline
     * @param country The country of the airline
     */
    Airline(T code, string name, string callsign, string country);
    /**
     * Getter for the code of the airline
     * @return The code of the airline
     */
    T getCode() const;
    /**
     * Setter for the code of the airline
     * @param in The new code of the airline
     */
    void setCode(T in);
    /**
     * Getter for the name of the airline
     * @return The name of the airline
     */
    string getName() const;
    /**
     * Setter for the name of the airline
     * @param name The new name of the airline
     */
    void setName(string name);
    /**
     * Getter for the call sign of the airline
     * @return The call sign of the airline
     */
    string getCallsign() const;
    /**
     * Setter for the call sign of the airline
     * @param callsign The new call sign of the airline
     */
    void setCallSign(string callsign);
    /**
     * Getter for the country of the airline
     * @return The country of the airline
     */
    string getCountry() const;
    /**
     * Setter for the country of the airline
     * @param country The new country of the airline
     */
    void setCountry(string country);
    friend class Graph<T>;
    friend class Edge<T>;
};

template <class T>
class Edge {
    Vertex<T> * dest;      // destination vertex
    double weight;         // edge weight
    Airline<T> airline;
public:
    /**
     * Constructor for the Edge class (flights)
     * @param d The airport of destination for the flight
     * @param a The airline that operates the flight
     * @param w The weight of the flight
     */
    Edge(Vertex<T> *d, Airline<T> a, double w);
    /**
     * Getter for the destination of the flight
     * @return The destination of the flight
     */
    Vertex<T> *getDest() const;
    /**
     * Setter for the destination of the flight
     * @param dest The new destination of the flight
     */
    void setDest(Vertex<T> *dest);
    /**
     * Getter for the airline of the flight
     * @return The airline of the flight
     */
    Airline<T> getAirline() const;
    /**
     * Setter for the airline of the flight
     * @param airline The new airline of the flight
     */
    void setAirline(Airline<T> airline);
    /**
     * Getter for the weight of the flight
     * @return The weight of the flight
     */
    double getWeight() const;
    /**
     * Setter for the weight of the flight
     * @param weight The new weight of the flight
     */
    void setWeight(double weight);
    friend class Graph<T>;
    friend class Vertex<T>;
};

template <class T>
class Graph {
    vector<Vertex<T> *> vertexSet;      // vertex set
    int _index_;                        // auxiliary field
    stack<Vertex<T>> _stack_;           // auxiliary field
    list<list<T>> _list_sccs_;        // auxiliary field
    vector<Airline<T>> airlines;
    /**
     * Auxiliary function that visits a vertex and its adjacent, recursively, and updates a vector with the visited vertex
     * @param v The vertex to be visited
     * @param res The vector to be updated
     */
    void dfsVisit(Vertex<T> *v, vector<T> & res) const;
    /**
     * Auxiliary function that visits a vertex and its adjacent, recursively, and checks if the graph is acyclic
     * @param v The vertex to be searched
     * @return Returns true if there is no cycle, false otherwise
     */
    bool dfsIsDAG(Vertex<T> *v) const;
public:
    /**
     * Function that finds an airport with a certain code
     * @param in The code to be searched
     * @return The airport (Vertex) if found, null otherwise
     */
    Vertex<T> *findVertex(const T &in) const;
    /**
     * Getter for the number of airports in the graph
     * @return The number of airports
     */
    int getNumVertex() const;
    /**
     * Function that adds a airport to the system
     * @param in The code of the new airport
     * @param name The name of the new airport
     * @param city The city of the new airport
     * @param country The country of the new airport
     * @param latitude The latitude of the new airport
     * @param longitude The longitude of the new airport
     * @return Returns false if there was already an airport with that code, true otherwise
     */
    bool addVertex(const T &in, const string &name, const string &city, const string &country, const float &latitude, const float &longitude);
    /**
     * Function to remove a airport from the system
     * @param in The code of the airport to be removed
     * @return Returns true if there was an airport with the desired code, false otherwise
     */
    bool removeVertex(const T &in);
    /**
     * Function to add a flight to the system
     * @param sourc The code of the source airport of the new flight
     * @param dest The code of the destination airport of the new flight
     * @param airline The airline of the new flight
     * @param w The weight of the new flight
     * @return Returns false if either one of the airports or the airline codes are not valid, true otherwise
     */
    bool addEdge(const T &sourc, const T &dest, const T &airline, double w);
    /**
     * Function to remove a flight from the system
     * @param sourc The code of the source airport of the flight to be removed
     * @param dest The code of the destination airport of the flight to be removed
     * @param airline The airline of the flight to be removed
     * @return Returns false if either one of the airports or the airline codes are not valid, true otherwise
     */
    bool removeEdge(const T &sourc, const T &dest, const T &airline);
    /**
     * Getter for the vector with all airports
     * @return Returns the vector with all airports in the system
     */
    vector<Vertex<T>*> getVertexSet() const;
    /**
     * Getter for the vector with all airlines
     * @return Returns the vector with all airlines in the system
     */
    vector<Airline<T>> getAirlines() const;
    /**
     * Function to perform a depth first search through all the airports
     * @return The vector with all the airports, in order of visit
     */
    vector<T> dfs() const;
    /**
     * Function to perform a depth first search with one specific airport as source
     * @param source The source airport for the dfs
     * @return The vector with all visited airports, in order of visit
     */
    vector<T> dfs(const T & source) const;
    /**
     * Function to perform a breadth first search with one specific airport as source
     * @param source The source airport for the bfs
     * @return The vector with all visited airports, in order of visit
     */
    vector<T> bfs(const T &source) const;
    /**
     * Function to perform a topological sorting in the airports of the system
     * @return The vector with the airports, ordered by topological sorting
     */
    vector<T> topsort() const;
    /**
     * Function to determine if the graph is acyclic
     * @return Returns true if the graph is acyclic, false otherwise
     */
    bool isDAG() const;
    /**
     * Function to find the airline with a specific code
     * @param a The code of the airline to be found
     * @return Returns the airline if successful, null otherwise
     */
    Airline<T> findAirline(const T &a) const;
    /**
     * Function to read the information from the data set and create the airports
     */
    void createAirports();
    /**
     * Function to read the information from the data set and create the airlines
     */
    void createAirlines();
    /**
     * @brief Creates flights between airports
     * @param airlines Airlines to be filtered
    */
    void createFlights(vector<T> airlines);
    /**
     * Function to discover the longest trip or trips if tied
     * @param max Auxiliary field to store the absolut max through the recursion
     * @return A vector with all the pairs of source and destination tied for longest trip
     */
    vector<pair<T,T>> maxTrip(int &max);
    /**
     * Auxiliary function to discover the longest trip from a specific airport
     * @param v The source airport
     * @param stops Auxiliary field to store the number of current stops
     * @param max The absolute max
     * @param res The vector with all the pairs of source and destination
     */
    void maxTrip_rec(Vertex<T> *v, int stops, int &max, vector<T> & res) const;
    /**
     * Function that prints the top k airports with the most flights
     * @param k The number of airports to be printed
     */
    void topAirTraffic(int k);
    /**
     * Auxiliary function to test for articulation points, using recursion
     * @param v The airport currently being tested
     * @param s Auxiliary stack for breadth first search
     * @param res Set for the articulation points
     * @param i Auxiliary field
     */
    void dfs_art(Vertex<T> *v, stack<T> &s, unordered_set<T> &res, int &i);
    /**
     * Function that helps calculate all the possible destinations from an airport with a maximum number of stops
     * @param vert The source airport
     * @param k The max number of stops
     * @param airports A vector with all the airports that are reachable with k stops
     * @param cities A vector with all the cities that are reachable with k stops
     * @param countries A vector with all the countries that are reachable with k stops
     */
    void airportsAtDistance(Vertex<string> *vert, int k, vector<string> &airports, vector<string> &cities, vector<string> &countries);
    /**
     * Function to calculate the essential airports of the graph
     * @return A set with all the airports that are an articulation point of the graph
     */
    unordered_set<T> articulationPoints();
    /**
     * Function to find an airport by name
     * @param name The name of the airport to search
     * @return A vector with the codes of airports that satisfy the search
     */
    vector<T> findAirportByName(T name);
    /**
     * Function to find an airport by city
     * @param name The name of the city to search
     * @return A vector with the codes of airports that satisfy the search
     */
    vector<T> findAirportByCity(T city);
    /**
     * Function to find an airport by coordinates
     * @param latitude The latitude to search
     * @param longitude The longitude to search
     * @return A vector with the closest airport to the given coordinates
     */
    vector<T> findAirportByCoordinates(T latitude, T longitude);
    /**
     * Function that calculates the distance between two pairs of coordinates
     * @param src_lat Latitude of source airport
     * @param src_long Longitude of source airport
     * @param dest_lat Latitude of destination airport
     * @param dest_long Longitude of destination airport
     * @return
     */
    double haversine(double src_lat, double src_long, double dest_lat, double dest_long);
    /**
     * Function to get the best option of combination of flights from one of the airports in s to one in d
     * @param s Vector with the codes of possible sources
     * @param d Vector with the codes of possible destinations
     * @return A vector with a vector for each source, and in that vector another one for each path
     */
    vector<vector<vector<T>>> bestOption(vector<T> s, vector<T> d);
    /**
     * Auxiliary function to calculate the best option of flight
     * @param v The source airport
     * @param dest The destination airport
     * @param path A vector to store the path, while in recursion
     * @param stops The number of stops already done
     * @param min The number of stops of the current best option
     * @param res The final vector to store all the best options
     */
    void dfsBestOption(Vertex<T> *v, Vertex<T> *dest, vector<vector<T>> &path, int stops, int &min, vector<vector<vector<T>>> &res);

    };

/****************** Provided constructors and functions ********************/

template <class T>
Vertex<T>::Vertex(T in, string name, string city, string country, float latitude, float longitude): info(in), name(name), city(city), country(country), latitude(latitude), longitude(longitude) {}

template <class T>
Edge<T>::Edge(Vertex<T> *d, Airline<T> a, double w): dest(d), airline(a) , weight(w) {}


template <class T>
int Graph<T>::getNumVertex() const {
    return vertexSet.size();
}

template <class T>
vector<Vertex<T> * > Graph<T>::getVertexSet() const {
    return vertexSet;
}

template <class T>
vector<Airline<T>> Graph<T>::getAirlines() const {
    return airlines;
}

template<class T>
T Vertex<T>::getInfo() const {
    return info;
}

template<class T>
void Vertex<T>::setInfo(T in) {
    Vertex::info = in;
}

template<class T>
string Vertex<T>::getName() const{
    return name;
}

template<class T>
void Vertex<T>::setName(string name){
    this->name=name;
}

template<class T>
string Vertex<T>::getCity() const {
    return city;
}

template<class T>
void Vertex<T>::setCity(std::string city) {
    this->city=city;
}

template<class T>
string Vertex<T>::getCountry() const {
    return country;
}

template<class T>
void Vertex<T>::setCountry(std::string country) {
    this->country=country;
}

template<class T>
float Vertex<T>::getLatitude() const{
    return latitude;
}

template<class T>
void Vertex<T>::setLatitude(float latitude){
    this->latitude=latitude;
}

template<class T>
float Vertex<T>::getLongitude() const {
    return longitude;
}

template<class T>
void Vertex<T>::setLongitude(float longitude) {
    this->longitude=longitude;
}

template<class T>
bool Vertex<T>::isProcessing() const {
    return processing;
}

template<class T>
void Vertex<T>::setProcessing(bool p) {
    Vertex::processing = p;
}

template<class T>
Vertex<T> *Edge<T>::getDest() const {
    return dest;
}

template<class T>
void Edge<T>::setDest(Vertex<T> *d) {
    Edge::dest = d;
}

template<class T>
Airline<T> Edge<T>::getAirline() const {
    return airline;
}

template<class T>
void Edge<T>::setAirline(Airline<T> airline) {
    Edge::airline = airline;
}

template<class T>
double Edge<T>::getWeight() const {
    return weight;
}

template<class T>
void Edge<T>::setWeight(double weight) {
    Edge::weight = weight;
}

/*
 * Auxiliary function to find a vertex with a given content.
 */
template <class T>
Vertex<T> * Graph<T>::findVertex(const T &in) const {
    for (auto v : vertexSet)
        if (v->info == in)
            return v;
    return NULL;
}

template <class T>
bool Vertex<T>::isVisited() const {
    return visited;
}

template<class T>
int Vertex<T>::getIndegree() const {
    return indegree;
}

template<class T>
void Vertex<T>::setIndegree(int indegree) {
    Vertex::indegree = indegree;
}

template<class T>
int Vertex<T>::getNum() const {
    return num;
}

template<class T>
void Vertex<T>::setNum(int num) {
    Vertex::num = num;
}

template<class T>
int Vertex<T>::getLow() const {
    return low;
}

template<class T>
void Vertex<T>::setLow(int low) {
    Vertex::low = low;
}

template <class T>
void Vertex<T>::setVisited(bool v) {
    Vertex::visited = v;
}

template<class T>
const vector<Edge<T>> &Vertex<T>::getAdj() const {
    return adj;
}

template <class T>
void Vertex<T>::setAdj(const vector<Edge<T>> &adj) {
    Vertex::adj = adj;
}


/*
 *  Adds a vertex with a given content or info (in) to a graph (this).
 *  Returns true if successful, and false if a vertex with that content already exists.
 */
template <class T>
bool Graph<T>::addVertex(const T &in, const string &name, const string &city, const string &country, const float &latitude, const float &longitude) {
    if ( findVertex(in) != NULL)
        return false;
    vertexSet.push_back(new Vertex<T>(in,name,city,country,latitude,longitude));
    return true;
}


/*
 * Adds an edge to a graph (this), given the contents of the source and
 * destination vertices and the edge weight (w).
 * Returns true if successful, and false if the source or destination vertex does not exist.
 */
template <class T>
bool Graph<T>::addEdge(const T &sourc, const T &dest, const T &airline, double w) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    auto a = findAirline(airline);
    if (v1 == NULL || v2 == NULL || a.code == "")
        return false;
    v2->indegree++;
    v1->addEdge(v2,a,w);
    return true;
}

/*
 * Auxiliary function to add an outgoing edge to a vertex (this),
 * with a given destination vertex (d) and edge weight (w).
 */
template <class T>
void Vertex<T>::addEdge(Vertex<T> *d, Airline<T> a,double w) {
    adj.push_back(Edge<T>(d, a, w));
}


/*
 * Removes an edge from a graph (this).
 * The edge is identified by the source (sourc) and destination (dest) contents.
 * Returns true if successful, and false if such edge does not exist.
 */
template <class T>
bool Graph<T>::removeEdge(const T &sourc, const T &dest, const T &airline) {
    auto v1 = findVertex(sourc);
    auto v2 = findVertex(dest);
    auto a = findAirline(airline);
    if (v1 == NULL || v2 == NULL || a.code == "")
        return false;
    return v1->removeEdgeTo(v2, a);
}

/*
 * Auxiliary function to remove an outgoing edge (with a given destination (d))
 * from a vertex (this).
 * Returns true if successful, and false if such edge does not exist.
 */
template <class T>
bool Vertex<T>::removeEdgeTo(Vertex<T> *d, Airline<T> a) {
    for (auto it = adj.begin(); it != adj.end(); it++)
        if (it->dest  == d && it->airline.getCode()==a.getCode()) {
            adj.erase(it);
            return true;
        }
    return false;
}

/*
 *  Removes a vertex with a given content (in) from a graph (this), and
 *  all outgoing and incoming edges.
 *  Returns true if successful, and false if such vertex does not exist.
 */
template <class T>
bool Graph<T>::removeVertex(const T &in) {
    for (auto it = vertexSet.begin(); it != vertexSet.end(); it++)
        if ((*it)->info  == in) {
            auto v = *it;
            vertexSet.erase(it);
            for (auto u : vertexSet)
                u->removeEdgeTo(v);
            delete v;
            return true;
        }
    return false;
}

template<class T>
Airline<T>::Airline(T code, std::string name, std::string callsign, std::string country) : code(code), name(name), callsign(callsign), country(country) {}

template <class T>
Airline<T> Graph<T>::findAirline(const T &a) const {
    for (auto v : airlines)
        if (v.code == a || v.name == a || v.callsign == a)
            return v;
    return Airline<T>("","","","");
}

template<class T>
T Airline<T>::getCode() const {
    return code;
}

template<class T>
void Airline<T>::setCode(T code) {
    this->code = code;
}

template<class T>
string Airline<T>::getName() const{
    return name;
}

template<class T>
void Airline<T>::setName(string name){
    this->name=name;
}

template<class T>
string Airline<T>::getCallsign() const {
    return callsign;
}

template<class T>
void Airline<T>::setCallSign(std::string callsign) {
    this->callsign=callsign;
}

template<class T>
string Airline<T>::getCountry() const {
    return country;
}

template<class T>
void Airline<T>::setCountry(std::string country) {
    this->country=country;
}


/****************** DFS ********************/
/*
 * Performs a depth-first search (dfs) traversal in a graph (this).
 * Returns a vector with the contents of the vertices by dfs order.
 * Follows the algorithm described in theoretical classes.
 */
template <class T>
vector<T> Graph<T>::dfs() const {
    vector<T> res;
    for (auto v : vertexSet)
        v->visited = false;
    for (auto v : vertexSet)
        if (! v->visited)
            dfsVisit(v, res);
    return res;
}

/*
 * Auxiliary function that visits a vertex (v) and its adjacent, recursively.
 * Updates a parameter with the list of visited node contents.
 */
template <class T>
void Graph<T>::dfsVisit(Vertex<T> *v, vector<T> & res) const {
    v->visited = true;
    res.push_back(v->info);
    for (auto & e : v->adj) {
        auto w = e.dest;
        if ( ! w->visited)
            dfsVisit(w, res);
    }
}


/****************** DFS ********************/
/*
 * Performs a depth-first search (dfs) in a graph (this).
 * Returns a vector with the contents of the vertices by dfs order,
 * from the source node.
 */
template <class T>
vector<T> Graph<T>::dfs(const T & source) const {
    vector<T> res;
    auto s = findVertex(source);
    if (s == nullptr)
        return res;

    for (auto v : vertexSet)
        v->visited = false;

    dfsVisit(s, res);
    return res;
}


/****************** BFS ********************/
/*
 * Performs a breadth-first search (bfs) in a graph (this), starting
 * from the vertex with the given source contents (source).
 * Returns a vector with the contents of the vertices by bfs order.
 */
template <class T>
vector<T> Graph<T>::bfs(const T &source) const {
    vector<T> res;
    auto s = findVertex(source);
    if (s == NULL)
        return res;
    queue<Vertex<T> *> q;
    for (auto v : vertexSet)
        v->visited = false;
    q.push(s);
    s->visited = true;
    while (!q.empty()) {
        auto v = q.front();
        q.pop();
        res.push_back(v->info);
        for (auto & e : v->adj) {
            auto w = e.dest;
            if ( ! w->visited ) {
                q.push(w);
                w->visited = true;
            }
        }
    }
    return res;
}


/****************** isDAG  ********************/
/*
 * Performs a depth-first search in a graph (this), to determine if the graph
 * is acyclic (acyclic directed graph or DAG).
 * During the search, a cycle is found if an edge connects to a vertex
 * that is being processed in the stack of recursive calls (see theoretical classes).
 * Returns true if the graph is acyclic, and false otherwise.
 */

template <class T>
bool Graph<T>::isDAG() const {
    for (auto v : vertexSet) {
        v->visited = false;
        v->processing = false;
    }
    for (auto v : vertexSet)
        if (! v->visited)
            if ( ! dfsIsDAG(v) )
                return false;
    return true;
}

/**
 * Auxiliary function that visits a vertex (v) and its adjacent, recursively.
 * Returns false (not acyclic) if an edge to a vertex in the stack is found.
 */
template <class T>
bool Graph<T>::dfsIsDAG(Vertex<T> *v) const {
    v->visited = true;
    v->processing = true;
    for (auto & e : v->adj) {
        auto w = e.dest;
        if (w->processing)
            return false;
        if (! w->visited)
            if (! dfsIsDAG(w))
                return false;
    }
    v->processing = false;
    return true;
}


/****************** toposort ********************/
//=============================================================================
// Exercise 1: Topological Sorting
//=============================================================================
/*
 * Performs a topological sorting of the vertices of a graph (this).
 * Returns a vector with the contents of the vertices by topological order.
 * If the graph has cycles, returns an empty vector.
 * Follows the algorithm described in theoretical classes.
 */

template<class T>
vector<T> Graph<T>::topsort() const {
    vector<T> res;
    queue<Vertex<T> *> q;
    if(isDAG()==false){
        return res;
    }
    for(auto &v:vertexSet){
        v->indegree=0;
    }
    for(auto &v:vertexSet){
        for(auto &e: v->adj){
            e.dest->indegree++;
        }
    }
    //search for starting vertex
    for(auto &v: vertexSet){
        if(v->indegree==0){
            q.push(v);
        }
    }
    while(!q.empty()){
        auto u = q.front();
        q.pop();
        res.push_back(u->getInfo());
        for(auto &e:u->adj){
            auto w = e.dest;
            w->indegree--;
            if(w->indegree==0) q.push(w);
        }
    }
    return res;
}

/**************************Data Management**********************/

template<class T>
void Graph<T>::createAirports() {
    std::ifstream in("../data_set/airports.csv");
    std::vector<std::string> lineV(6);
    std::string code, name, city, country;
    double latitude, longitude;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        code = lineV[0];
        name = lineV[1];
        city = lineV[2];
        country = lineV[3];
        latitude = stod(lineV[4]);
        longitude = stod(lineV[5]);

        addVertex(code, name, city, country, latitude, longitude);
    }
}

template<class T>
void Graph<T>::createAirlines() {
    std::ifstream in("../data_set/airlines.csv");
    std::vector<std::string> lineV(4);
    std::string code, name, callsign, country;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        code = lineV[0];
        name = lineV[1];
        callsign = lineV[2];
        country = lineV[3];

        airlines.push_back(Airline<T>(code,name,callsign,country));
    }
}


template<class T>
void Graph<T>::createFlights(vector<T> airlines){
    vector<T> air__;
    for(auto x: airlines){
        Airline<T> air_ = findAirline(x);
        if(air_.code!="") air__.push_back(air_.code);
    }

    std::ifstream in("../data_set/flights.csv");
    std::vector<std::string> lineV(3);
    std::string source, target, airline;
    std::string line_r, word;

    std::getline(in, line_r); // skip header
    while (std::getline(in, line_r)) {
        lineV.clear();
        std::istringstream iss(line_r);
        while (std::getline(iss, word, ',')) {
            lineV.push_back(word);
        }
        source = lineV[0];
        target = lineV[1];
        airline = lineV[2];

        double dist = 0;
        if(!air__.empty()){
            if(find(air__.begin(), air__.end(),airline) != air__.end()) {
                removeEdge(source,target,airline);
                addEdge(source, target, airline, dist);
            }
            else removeEdge(source,target,airline);
        }
        else{
            removeEdge(source,target,airline);
            addEdge(source, target, airline, dist);
        }
    }
}

template<class T>
vector<pair<T,T>> Graph<T>::maxTrip(int &max){
    vector<pair<T,T>> maxTrips;
    vector<T> res;
    int aux_max=max;
    for (auto v : vertexSet){
        for (auto x : vertexSet) x->visited = false;
        res.clear();
        maxTrip_rec(v, 0, max, res);
        if(max>aux_max){
            maxTrips.clear();
        }
        aux_max=max;
        for(auto w : res){
            maxTrips.push_back({v->getInfo(),w});
        }
    }
    return maxTrips;
}

template <class T>
void Graph<T>::maxTrip_rec(Vertex<T> *v, int stops, int &max, vector<T> & res) const {
    v->visited = true;
    if(stops>max){
        max=stops;
        res.clear();
        res.push_back(v->info);
    }
    else if(stops==max){
        res.push_back(v->info);
    }
    for (auto & e : v->adj) {
        auto w = e.dest;
        if ( ! w->visited)
            maxTrip_rec(w, stops+1, max, res);
    }
}

template <class T>
void Graph<T>::topAirTraffic(int k){

    vector<Vertex<T> *> res;
    auto cmp = [](Vertex<T>* a, Vertex<T>* b) {
        if(a->getIndegree()+a->getAdj().size() < b->getIndegree()+b->getAdj().size()) return true;
        return false;
    };

    std::priority_queue<Vertex<T> *, std::vector<Vertex<T> *>, decltype(cmp)> airportsQueue(cmp);

    for (auto v: vertexSet) {
        airportsQueue.push(v);
    }
    while (!airportsQueue.empty()) {
        Vertex<T> * top = airportsQueue.top();
        res.push_back(top);
        airportsQueue.pop();
    }

    for(int i=0;i<min((int)res.size(),k);i++){
        cout << i+1 << ". " << res[i]->getInfo() << ": " << res[i]->getAdj().size()+res[i]->getIndegree() << " flights" << endl;
    }

}

template <class T>
unordered_set<T> Graph<T>::articulationPoints() {
    unordered_set<T> res;

    stack<T> s;
    int i = 1;
    for (auto &v : vertexSet) {
        v->setLow(9999);
        v->setNum(9999);
        v->setVisited(false);
        v->setProcessing(false);
    }

    for (auto &v : vertexSet) {
        if (!v->isVisited()) {
            dfs_art( v, s, res, i);
        }
    }

    return res;
}

template <class T>
void Graph<T>::dfs_art(Vertex<T> *v, stack<T> &s, unordered_set<T> &l, int &i){
    v->setLow(i);
    v->setNum(i);
    i++;
    s.push(v->getInfo());
    v->setProcessing(true);
    v->setVisited(true);
    int child=0;

    for (auto &e : v->getAdj()) {
        auto w = e.getDest();
        child++;
        if (!w->isVisited()) {
            dfs_art(w, s, l, i);
            v->setLow(min(v->getLow(), w->getLow()));
            if(w->getLow()>=v->getNum()){
                if(v->getNum()==1 && child>1) l.insert(v->getInfo());
                else if(v->getNum()!=1) l.insert(v->getInfo());
            }
        } else if (w->isProcessing()) {
            v->setLow(min(v->getLow(), w->getNum()));
        }
    }
    s.pop();
    v->setProcessing(false);
}
template <class T>
int Vertex<T>::differentAirlines() {
    bool check = false;
    vector<string> airlines;
    for (auto flight : getAdj()) {
        check = false;
        for (auto airline : airlines) {
            if (airline == flight.getAirline().getCode()) {
                check = true;
                break;
            }
        }
        if (!check) {
            airlines.push_back(flight.getAirline().getCode());
        }
    }
    return airlines.size();
}
template <class T>
void Vertex<T>::differentCountries(vector<string> &countries) {
    bool check = false;
    for (Edge<T> flight: getAdj()) {
        check = false;
        for (auto country: countries) {
            if (country == flight.getDest()->getCountry()) {
                check = true;
                break;
            }
        }
        if (!check) {
            countries.push_back(flight.getDest()->getCountry());
        }
    }
}
template <class T>
vector<T> Graph<T>::findAirportByName(T name){
    vector<T> res;
    if(name.size()==3 && isupper(name[0]) && isupper(name[1]) && isupper(name[2])){
        auto v = findVertex(name);
        if(v!=NULL) res.push_back(v->getInfo());
    }
    else{
        for(auto v: vertexSet){
            if(v->name==name){
                res.push_back(v->getInfo());
                break;
            }
        }
    }
    return res;
}

template <class T>
vector<T> Graph<T>::findAirportByCity(T city){
    vector<T> res;
    for(auto v:vertexSet){
        if(v->city==city){
            res.push_back(v->getInfo());
        }
    }
    return res;
}

template <class T>
vector<T> Graph<T>::findAirportByCoordinates(T latitude, T longitude){
    vector<T> res;
    double min = 999999999.9;
    double lat=stod(latitude);
    double lon=stod(longitude);
    for(auto v:vertexSet){
        double hvrsn = haversine(lat,lon,v->latitude,v->longitude);
        if(hvrsn<min){
            res.clear();
            res.push_back(v->getInfo());
            min = hvrsn;
        }
        else if(hvrsn==min){
            res.push_back(v->getInfo());
        }
    }
    return res;
}

template <class T>
double Graph<T>::haversine(double src_lat, double src_long, double dest_lat, double dest_long) {
    double lat1 = src_lat * M_PI / 180;
    double lon1 = src_long * M_PI / 180;
    double lat2 = dest_lat * M_PI / 180;
    double lon2 = dest_long * M_PI / 180;

    double delta_lat = lat2 - lat1;
    double delta_lon = lon2 - lon1;
    double aux = pow(sin(delta_lat/2), 2) + cos(lat1) * cos(lat2) * pow(sin(delta_lon/2), 2);
    double c = 2.0 * atan2(sqrt(aux), sqrt(1.0 - aux));
    double earth_radius = 6371.0;
    return c * earth_radius;
}

template <class T>
vector<vector<vector<T>>> Graph<T>::bestOption(vector<T> s, vector<T> d)
{
    vector<vector<vector<T>>> res;
    int minStops = INT_MAX;
    for (auto &source : s) {
        Vertex<T>* src = findVertex(source);
        for (auto &destination : d) {
            Vertex<T>* dest= findVertex(destination);
            for(auto &x :vertexSet) x->setVisited(false);
            vector<vector<T>> currentPath = {};

            std::queue<vector<vector<T>>> q;
            q.push({{"",src->getInfo(),""}});

            while (!q.empty()) {
                currentPath=q.front();
                q.pop();

                Vertex<T>* currentVertex = findVertex(currentPath.back()[1]);
                currentVertex->setVisited(true);

                if (currentVertex == dest) {
                    if (currentPath.size() < minStops) {
                        minStops = currentPath.size();
                        currentPath.erase(currentPath.begin());
                        res.clear();
                        res.push_back(currentPath);
                        dest->setVisited(false);
                    } else if (currentPath.size() == minStops) {
                        currentPath.erase(currentPath.begin());
                        res.push_back(currentPath);
                        dest->setVisited(false);
                    }
                }
                if (currentPath.size() < minStops) {
                    for (auto &edge: currentVertex->getAdj()) {
                        Vertex<T> *neighbor = edge.getDest();
                        if (!neighbor->isVisited()) {
                            vector<vector<T>> newPath = currentPath;
                            newPath.push_back({currentVertex->getInfo(), neighbor->getInfo(), edge.getAirline().getName()});
                            q.push(newPath);
                        }
                    }
                }

            }


        }
    }
    return res;
}

template <class T>
void Vertex<T>::differentCities(vector<string> &cities) {
    bool check = false;
    for (Edge<T> flight : getAdj()) {
        check = false;
        for (auto city : cities) {
            if (city == flight.getDest()->getCity()) {
                check = true;
                break;
            }
        }
        if (!check) {
            cities.push_back(flight.getDest()->getCity());
        }
    }
}

template <class T>
void Vertex<T>::differentAirports(vector<std::string> &airports) {
    bool check = false;
    for (Edge<T> flight : getAdj()) {
        check = false;
        for (auto airport : airports) {
            if (airport == flight.getDest()->getInfo()) {
                check = true;
                break;
            }
        }
        if (!check) {
            airports.push_back(flight.getDest()->getInfo());
        }
    }
}

template <class T>
void Graph<T>::airportsAtDistance(Vertex<string> *vert, int k, vector<string> &airports, vector<string> &cities, vector<string> &countries) {
    vert->setVisited(true);
    if (k == 0) {
        vert->differentAirports(airports);
        vert->differentCities(cities);
        vert->differentCountries(countries);
        return;
    }
    else {
        vert->differentAirports(airports);
        vert->differentCities(cities);
        vert->differentCountries(countries);
        for (auto flight : vert->getAdj()) {
            if (!flight.getDest()->isVisited()) {
                airportsAtDistance(flight.getDest(), k - 1, airports, cities, countries);
            }
        }
    }
}
#endif /* GRAPH_H_ */
