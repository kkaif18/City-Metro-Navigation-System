#include <iostream>
#include "MetroGraph.h"
#include <vector>
#include <unordered_map>
#include <list>
#include <queue>
#include <climits>
#include <algorithm>
#include <string>
#include <tuple>
#include <functional>
#include <fstream>
#include <sstream>

using namespace std;
//Structure to hold connection info
// ANSI Color Map Helper
string getColorCode(string colorName) {
    if (colorName == "Blue") return "\033[34m";
    if (colorName == "Yellow") return "\033[33m";
    if (colorName == "Magenta") return "\033[35m";
    if (colorName == "Red") return "\033[31m";
    if (colorName == "Green") return "\033[32m";
    return "\033[0m"; // Default Reset
}


//Function 1: adds a station(string s) to our map, if it is not yet added
void MetroGraph::addStation(string s){
    //searches through the map to find if the station we trying to add already exists or not
    if(adj.find(s) == adj.end()){
        //making a empty adjacency list of edges to our new staion
        list<Edge> l;
        adj[s] = l;
    }
}
//Function 2: Makes connection between two stations along mentioning the distance between the two
void MetroGraph::addEdge(string u, string v, int dist, string color){
    //this makes sure that the two staions we are trying to connect already exists or not, if either of them doesn't it also adds it as a new station
    addStation(u);
    addStation(v);

    //making the connection along with the distance
    adj[u].push_back({v,dist, color});
   
    adj[v].push_back({u,dist, color}); //bidrectional
    
}
//Function 3: Prints the Adjacency List for all the present Stations
void MetroGraph::printMap(){
    cout<<"\n----------------------------------------Metro Map------------------------------------------\n";
    for (auto i : adj) {
        cout << "Station: " << i.first << "\n";
        for (auto edge : i.second) {
            cout << "  -> " << edge.dest << " (" << edge.dist << "km, " << edge.color << " Line)\n";
        }
    }
    cout<<"---------------------------------------------------------------------------------------------\n";
}   
// The Data Loader
void MetroGraph::loadFromCSV(string filename) {
    ifstream file(filename);
    
    // Safety check: Did the file actually open?
    if (!file.is_open()) {
        cout << "Error: Could not open file " << filename << "\n";
        cout << "Make sure it is in the same folder as your .exe!\n";
        return;
    }

    string line;
    bool isFirstRow = true;

    // Read the file line by line
    while (getline(file, line)) {
        // Skip the header row (Source,Destination,Distance,Color)
        if (isFirstRow) {
            isFirstRow = false;
            continue;
        }

        // We use a stringstream to split the line by commas
        stringstream ss(line);
        string u, v, distStr, color;

        // Extract each piece of data, using ',' as the delimiter
        getline(ss, u, ',');
        getline(ss, v, ',');
        getline(ss, distStr, ',');
        getline(ss, color, ',');

        // Convert the distance string to an integer
        int dist = stoi(distStr);

        // Add it to our graph!
        addEdge(u, v, dist, color);
    }

    file.close();
    cout << "Successfully loaded metro data from " << filename << "!\n";
}
//Core Function of Dijkstra Algorithm
// optimizeForInterchange: If true, we prioritize fewer switches over distance
int MetroGraph::findPath(string src, string dest, bool optimizeForInterchange){
    //Stores the Distance from src to all Stations
    unordered_map<string, int> dist;
    //Stores the Parent Station while traversing the Path(helps to backtrack the path allowing us to take back the path we took while traversing the shortest path)
    unordered_map<string, string> parent;

    unordered_map<string, string> lineUsed; // Stores which line brought us here
    for(auto i : adj){
        //Initially Marking Infinity for all the stations as the distance is unknown yet
        dist[i.first] = INT_MAX;
    }
    //Making the distance from source to source as 0
    dist[src] = 0;
    //Marking the Parent of the Source as Source(as there is no parent of source or we can say the parent of the source is the source itself)
    parent[src] = src;

    //The Min Heap stores here {Cost, CurrentStation, LastLineColor}
    //We need LastLineColor to detect switches
    // we used a tuple because it can store different types of datatypes together unlike arrays or vectors
    priority_queue<tuple<int, string, string>, vector<tuple<int, string, string>>, greater<tuple<int, string, string>>> pq;

    // Start with our source vertex and empty line color
    pq.push({0, src, ""});

    while(pq.size() > 0){
        //gets the nearest station
        auto [d, u, lastColor] = pq.top();
        pq.pop();

        //If we found a shorter way to 'u' before, ignore the old path
        if(d > dist[u]) continue;
        //stopping when we reach our destination
        if(u == dest) break;

        //Exploring neighbors of u
        for(auto edge : adj[u]){
            string v = edge.dest;
            int weight = edge.dist;
            string currColor = edge.color;

            int cost = weight;
            
            // If the user wants Minimum Interchanges, we apply a "Penalty"
            if (optimizeForInterchange) {
                // If we are switching lines (and it's not the start), add huge penalty
                if (lastColor != "" && lastColor != currColor) {
                    cost += 10000; // Virtual high cost for switching
                }
            }
            //Relaxation, finding shorter distance
            //Likely the core principle of dijkstra Algorithm
            if (dist[u] + cost < dist[v]) {
                dist[v] = dist[u] + cost;
                parent[v] = u;
                lineUsed[v] = currColor; // Track the line used
                pq.push({dist[v], v, currColor});
            }
        }
    }
    //Printing the Results
    cout << "\n--- Route Results ---\n";
    //Edge case
    if (dist[dest] == INT_MAX) {
        cout << "No route exists between " << src << " and " << dest << endl;
        return -1;
    }
    
    // Path Reconstruction (Backtracking)
    // We start at Destination and go backwards to Source using 'parent' map
    vector<string> path;
    string curr = dest;
    while (curr != src) {
        path.push_back(curr);
        curr = parent[curr];
    }
    path.push_back(src);
    
    // Reverse to get Source -> Destination
    reverse(path.begin(), path.end());

    cout << "\n=== Best Route ===\n";
    string currentLine = "";
    
    for (int i = 0; i < path.size(); i++) {
        string l = lineUsed[path[i]];
        cout << getColorCode(l) <<path[i];
        // If there is a next station, print the connection info
        if (i < path.size() - 1) {
            string nextStation = path[i+1];
            string line = lineUsed[nextStation];
            
            // Get the ANSI color code for the line
            string colorAnsi = getColorCode(line);
            string colorAnsi2 = getColorCode(currentLine);
            string resetAnsi = "\033[0m";
                // Detect Interchange
            if (i > 0 && line != currentLine) {
                cout << "\n   [CHANGE from " << colorAnsi2 <<  currentLine << " to " << colorAnsi << line << resetAnsi << "]";
            }
            currentLine = line;
            
            // Print the colored arrow
            cout << colorAnsi << " --(" << line << ")--> " << resetAnsi;
        }
    }
    cout << "\n==================\n";
    return dist[dest];
}
