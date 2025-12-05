//copy the contents of this file into a C++ compiler 
// Tested in: Microsoft Visual Studio Community 2019 Version 16.11.13
// and https://www.onlinegdb.com/online_c++_compiler 

#include <iostream>
#include <vector>
#include <queue>
#include <climits>
#include <string>
#include <list>

using namespace std;

// Define a structure to represent an edge (destination, weight)
struct Edge {
    int destination;
    int weight;
};

// Graph class that represents a directed weighted graph
class Graph {
public:
    vector<string> cities;  // List of city names
    vector<vector<Edge>> adjList;  // Adjacency list to represent the graph

    // Function to add a city and return its index
    int addCity(const string& city) {
        for (int i = 0; i < cities.size(); ++i) {
            if (cities[i] == city) {
                return i;  // City already exists, return its index
            }
        }
        cities.push_back(city);  // Add the city to the list
        adjList.push_back(vector<Edge>());  // Add an empty adjacency list for this city
        return cities.size() - 1;  // Return the index of the newly added city
    }

    // Add an edge to the graph (directed, weighted edge)
    void addEdge(const string& source, const string& destination, int weight) {
        int sourceIndex = addCity(source);
        int destIndex = addCity(destination);
        adjList[sourceIndex].push_back(Edge{ destIndex, weight });
    }

    // Dijkstra's algorithm to find the shortest path from a source city
    vector<int> dijkstra(const string& source) {
        int sourceIndex = -1;
        for (int i = 0; i < cities.size(); ++i) {
            if (cities[i] == source) {
                sourceIndex = i;
                break;
            }
        }

        if (sourceIndex == -1) {
            cerr << "Source city not found!" << endl;
            return vector<int>(); // Return empty vector on error
        }

        vector<int> dist(cities.size(), INT_MAX);  // Distance vector (size, initial values)
        dist[sourceIndex] = 0;

        // Priority queue to process cities with the currently known smallest distance
        priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
        pq.push({ 0, sourceIndex });  // (distance, city index)

        while (!pq.empty()) {
            int currentDist = pq.top().first;
            int currentCityIndex = pq.top().second;
            pq.pop();

            if (currentDist > dist[currentCityIndex]) continue;

            // Explore neighbors (adjacent cities)
            for (const auto& edge : adjList[currentCityIndex]) { //iterate through edges of adjacent cities
                int newDist = currentDist + edge.weight; // Calculate the new possible distance to the destination city
                if (newDist < dist[edge.destination]) { // If the newly calculated distance is shorter than the current known distance
                    dist[edge.destination] = newDist;   // Update the shortest known distance for the destination city
                    pq.push({ newDist, edge.destination });// Push the updated distance and city index into the priority queue for further processing
                }
            }
        }
        return dist;
    }

    // Find cities that can be reached within a certain distance from a source city
    void reachableCities(const string& source, int maxDistance) {
        vector<int> dist = dijkstra(source);

        cout << "Cities reachable from " << source << " within " << maxDistance << " distance:" << endl;
        for (int i = 0; i < cities.size(); ++i) {
            if (dist[i] <= maxDistance) {
                cout << cities[i] << " (Distance: " << dist[i] << ")" << endl;
            }
        }
    }

    // Check for isolated cities (those that cannot be reached from any other city)
    void findIsolatedCities() {
        vector<bool> hasOutgoing(cities.size(), false);  // Track cities with outgoing edges
        vector<bool> hasIncoming(cities.size(), false);  // Track cities with incoming edges

        // Loop through each city and mark its outgoing and incoming edges
        for (int i = 0; i < cities.size(); ++i) {
            for (const auto& edge : adjList[i]) {
                hasOutgoing[i] = true;  // Mark this city has outgoing edges
                hasIncoming[edge.destination] = true;  // Mark the destination city has incoming edges
            }
        }

        // Now check for cities that have neither outgoing nor incoming edges
        cout << "Isolated cities that cannot be reached from any other city:" << endl;
        for (int i = 0; i < cities.size(); ++i) {
            if (!hasOutgoing[i] && !hasIncoming[i]) {
                cout << cities[i] << " is isolated." << endl;
            }
        }
    }

};

int main() {
    Graph g;

    // Add edges to the graph (directed, weighted edges)
    g.addEdge("New York", "Chicago", 790);
    g.addEdge("New York", "Miami", 1289);
    g.addEdge("Chicago", "Miami", 1378);
    g.addEdge("Chicago", "Houston", 1073);
    g.addEdge("Miami", "Houston", 1221);
    g.addEdge("Houston", "Los Angeles", 1547);
    g.addEdge("Los Angeles", "New York", 2789);

    g.addCity("Denver");
    

    // Find the shortest path from user input city using Dijkstra's algorithm
    vector<int> shortestPath = g.dijkstra("New York");
    cout << "Shortest path from New York to other cities:" << endl;
    for (int i = 0; i < g.cities.size(); ++i) {
        cout << "Distance from New York to " << g.cities[i] << ": "
            << (shortestPath[i] == INT_MAX ? "Unreachable" : to_string(shortestPath[i])) << endl;
    }

    // Find cities reachable from a city within a certain distance
    g.reachableCities("New York", 1500);

    // Identify isolated cities
    g.findIsolatedCities();

    return 0;
}

