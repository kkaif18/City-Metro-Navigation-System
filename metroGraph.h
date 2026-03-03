#pragma once // Prevents the file from being included multiple times
#include <iostream>
#include <vector>
#include <unordered_map>
#include <list>
#include <queue>
#include <string>

using namespace std;

// The struct declaration
struct Edge {
    string dest;
    int dist;
    string color;
};

// The class declaration
class MetroGraph {
private:
    //we are using a map of strings rather accessing through indexes of a vector because, unlike using graphs we won't be using numbers like 0,1,2,... to name our vertices/nodes(which are stations here)
    //To avoid hassle of assigning a code to each and every staion, we would just name the staion using string, which is far more convinient 

    //we would we adding names of the all the staions connected to Staion X, lets suppose Staion Y and Station Z along with the distances between X and them respectively.
    //It will be stored as X -> (Y, distance a km, line color m),(Z, distance b km, line color n)
    unordered_map<string, list<Edge>> adj;

    // Helper function used internally
    void addStation(string s);

public:
    // We only write the names of the functions here, not the code!
    void addEdge(string u, string v, int dist, string color);
    void printMap();
    void loadFromCSV(string filename);
    int findPath(string src, string dest, bool optimizeForInterchange);
};