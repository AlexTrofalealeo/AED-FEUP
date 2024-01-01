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

    void addEdge(Vertex<T> *dest, Airline<T> airline, double w);
    bool removeEdgeTo(Vertex<T> *d, Airline<T> airline);
public:
    Vertex(T in, string name, string city, string country, float latitude, float longitude);
    T getInfo() const;
    void setInfo(T in);
    string getName() const;
    void setName(string name);
    string getCity() const;
    void setCity(string city);
    string getCountry() const;
    void setCountry(string country);
    float getLatitude() const;
    void setLatitude(float latitude);
    float getLongitude() const;
    void setLongitude(float longitude);
    bool isVisited() const;
    void setVisited(bool v);
    bool isProcessing() const;
    void setProcessing(bool p);
    const vector<Edge<T>> &getAdj() const;
    void setAdj(const vector<Edge<T>> &adj);

    int getIndegree() const;

    void setIndegree(int indegree);

    int getNum() const;

    void setNum(int num);

    int getLow() const;

    void setLow(int low);

    int differentAirlines();

    void differentCountries(vector<string> &countries);

    void differentCities(vector<string> &cities);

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
    Airline(T code, string name, string callsign, string country);
    T getCode() const;
    void setCode(T in);
    string getName() const;
    void setName(string name);
    string getCallsign() const;
    void setCallSign(string callsign);
    string getCountry() const;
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
    Edge(Vertex<T> *d, Airline<T> a, double w);
    Vertex<T> *getDest() const;
    void setDest(Vertex<T> *dest);
    Airline<T> getAirline() const;
    void setAirline(Airline<T> airline);
    double getWeight() const;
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

    void dfsVisit(Vertex<T> *v,  vector<T> & res) const;
    bool dfsIsDAG(Vertex<T> *v) const;
public:
    Vertex<T> *findVertex(const T &in) const;
    int getNumVertex() const;
    bool addVertex(const T &in, const string &name, const string &city, const string &country, const float &latitude, const float &longitude);
    bool removeVertex(const T &in);
    bool addEdge(const T &sourc, const T &dest, const T &airline, double w);
    bool removeEdge(const T &sourc, const T &dest, const T &airline);
    vector<Vertex<T> * > getVertexSet() const;
    vector<Airline<T>> getAirlines() const;
    vector<T> dfs() const;
    vector<T> dfs(const T & source) const;
    vector<T> bfs(const T &source) const;
    vector<T> topsort() const;
    bool isDAG() const;
    Airline<T> findAirline(const T &a) const;
    void createAirports();
    void createAirlines();
    void createFlights(vector<T> airlines);
    vector<pair<T,T>> maxTrip(int &max);
    void maxTrip_rec(Vertex<T> *v, int stops, int &max, vector<T> & res) const;
    void topAirTraffic(int k);
    void dfs_art(Vertex<T> *v, stack<T> &s, unordered_set<T> &res, int &i);
    void airportsAtDistance(Vertex<string> *vert, int k, vector<string> &airports, vector<string> &cities, vector<string> &countries);
    unordered_set<T> articulationPoints();
    vector<T> findAirportByName(T name);
    vector<T> findAirportByCity(T city);
    vector<T> findAirportByCoordinates(T latitude, T longitude);
    double haversine(double src_lat, double src_long, double dest_lat, double dest_long);
    vector<vector<vector<T>>> bestOption(vector<T> s, vector<T> d);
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
vector<T> Graph<T>::bfs(const T & source) const {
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
// TODO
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
/**
     * @brief Creates flights between airports
     * @param airlines Airlines to be filtered
*/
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
