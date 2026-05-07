#ifndef GRAPH_H
#define GRAPH_H

#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <limits>

struct Edge {
    std::string to;
    std::string transportType;
    double distance;
    double time;
    double cost;
};

class Graph {
public:
    bool loadFromFile(const std::string& filename);
    void addEdge(const std::string& from,
                 const std::string& to,
                 const std::string& transportType,
                 double distance,
                 double time,
                 double cost);

    const std::vector<Edge>& getNeighbors(const std::string& node) const;
    bool hasNode(const std::string& node) const;
    std::vector<std::string> getNodes() const;
    std::size_t nodeCount() const;

private:
    std::unordered_map<std::string, std::vector<Edge>> adj; //adj is a variable. its like a dictionary, like a key value pair.
    // unordered map has a key, in this case a string. corresdponding to each key is a value. in this case, the value is an  array of edge objects.
    // this edge object comes from the struct Edge. why an array of edge objects?
    // well say we are at node A. node A may connect to node B and C. for this, we need to store information of both the edges connecting to node B and C.
    // the key here is essentially the node we are currently at. so at node A, key will be A, and the edge vector/array will hold
    // the edge attributes of the nodes A connects to, in this case B and C
};

enum class RoutingMode {
    ShortestDistance = 1,
    FastestTime = 2,
    CheapestCost = 3,
    CustomWeighted = 4
};

struct RouteConstraints
{
    std::unordered_set<std::string> avoidedNodes;
    std::unordered_set<std::string> avoidedTransportTypes;
};

struct PathResult {
    bool found = false;
    std::vector<std::string> path;
    double totalDistance = 0.0;
    double totalTime = 0.0;
    double totalCost = 0.0;
    double totalWeight = 0.0;
    double executionMs = 0.0;
};// this is a struct.

PathResult dijkstra(const Graph& graph,
                    const std::string& source,
                    const std::string& destination,
                    RoutingMode mode,
                    const RouteConstraints& constraints = {},
                    double customDistanceWeight = 1.0,
                    double customTimeWeight = 1.0,
                    double customCostWeight = 1.0);
                    //this is a function called dijkstra. it returns a struct called pathresult, which we just declared above

void printPathResult(const PathResult& result,
                     const std::string& source,
                     const std::string& destination,
                     RoutingMode mode,
                     double customDistanceWeight = 1.0,
                     double customTimeWeight = 1.0,
                     double customCostWeight = 1.0);

#endif
