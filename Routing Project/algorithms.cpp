#include "graph.h"
#include <queue>
#include <chrono>
#include <algorithm>
#include <iostream>
#include <iomanip>
#include <functional>

namespace {

double edgeWeight(const Edge& edge,
                  RoutingMode mode,
                  double customDistanceWeight,
                  double customTimeWeight,
                  double customCostWeight) // this function returns which edge parameter we want to use to apply the algorithm.
                  //say we want to optimize by distance, then this function will return edge.distance, and so on
                  // this is because an edge has multiple parameters such as distance, time, etc.
                  // to use dijsktra, we will use only one, say the shortest distance, or the lowest cost
{
    switch (mode)
    {
        case RoutingMode::ShortestDistance:
            return edge.distance;
        case RoutingMode::FastestTime:
            return edge.time;
        case RoutingMode::CheapestCost:
            return edge.cost;
        case RoutingMode::CustomWeighted:
            return customDistanceWeight * edge.distance +
                   customTimeWeight * edge.time +
                   customCostWeight * edge.cost;
                 //if the custom distance weight = 0.5, time weight = 0.3, cost weight = 0.2, and
                 // and the original distance = 10 , time = 20,   cost = 50,
                 // then the output is something like this:
                 // = (0.5 × 10) + (0.3 × 20) + (0.2 × 50)    = 5 + 6 + 10     = 21

    }
    return edge.distance; //return deistance by default if something unexpected happens

}

struct State
{ // basically a node and how far it is from the source
    double weight;
    std::string node;

    bool operator>(const State& other) const // this is operator overloading. we overload the > operator to compare which edge is smaller
    {
        return weight > other.weight; // whenever two state structs are compared using > , this is called. it compares their edge weights.
        // say we have  two state objects x and y. if we do something like 'if(x>y).....' how will c++ know what to compare?
        // that is the point of this. whenever > is done, this weight gets compared.
    }
};

} // namespace

PathResult dijkstra(const Graph& graph,
                    const std::string& source,
                    const std::string& destination,
                    RoutingMode mode,
                    const RouteConstraints& constraints,
                    double customDistanceWeight,
                    double customTimeWeight,
                    double customCostWeight)
{
    PathResult result;

    auto startTime = std::chrono::high_resolution_clock::now();

    if (!graph.hasNode(source) || !graph.hasNode(destination))//measures time
    {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.executionMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    const double INF = std::numeric_limits<double>::infinity(); // distance for each edge for initial conditions
    std::unordered_map<std::string, double> dist;  //shortest distance from source to each node. definition of unordered map is on graph.h
    std::unordered_map<std::string, std::string> parent; // this stores info about previous node. to r econsatruct the path
    std::unordered_map<std::string, Edge> parentEdge; // similar to previous line, this is used to know which edge was used. it stores all infor about the edge

    for (const auto& node : graph.getNodes())
    {
        dist[node] = INF; // dist is an unordered map. when this loop happens, say our node array is something like ['a','b','c'].
        // these alphabets will be the keys. for each key in dist, a double value is stored. that value is infinite
    }

    std::priority_queue<State, std::vector<State>, std::greater<State>> pq; // priority queue is usually a max heap.
    // to make it a min heap, we do this. smallest one at the top.
    // the "greater<State>" part returns the greater value of the two states. here the overloaded > operator gets called.
    // then the smaller one is pushed at the top. this happens.

    dist[source] = 0.0; // source is manually set to 0 here.
    pq.push({0.0, source});

    while (!pq.empty()) // continue the loop until all the nodes are processed.
        {
        auto [currentWeight, node] = pq.top(); // this is a structured binding. pd.top() returns a struct, like {10,"A"}. a weight and the node
        // so currentWeight becomes 10, and node becomes A. thats it.
        pq.pop();

        if (currentWeight != dist[node])
        {
            continue; // if current weight is not the best or doesnt match, then ignore it.
        }
        if (node == destination)
        {
            break;  //basically the end
        }

        for (const auto& edge : graph.getNeighbors(node))
            {
            if (constraints.avoidedTransportTypes.count(edge.transportType)) // count gives true if the element being checked exists in the set.
                // edge.transportType gives a type of transport, say bus. constraints.avoidTransportTypes gives a set of transport types to avoid
                // if the bus is present in avoidTransportTypes set, count will return true. then we ignore.
            {
                continue;
            }
            if (constraints.avoidedNodes.count(edge.to) && edge.to != destination)
            //same as above. just the extra that if this is the destination, then dont bock it.
            {
                continue;
            }

            double w = edgeWeight(edge, mode, customDistanceWeight, customTimeWeight, customCostWeight);
            if (dist[node] + w < dist[edge.to]) // this is the relaxation step
            {
                dist[edge.to] = dist[node] + w; // if newer weight is less, then update it
                parent[edge.to] = node; //if A → B → C, then parent["B"] = "A", parent["C"] = "B". its for reconstruction
                parentEdge[edge.to] = edge; // all info about the edge
                pq.push({dist[edge.to], edge.to}); // push it into priority queue
            }
        }
    }

    // reconstruction begins


    if (dist[destination] == INF) // checks if still infinity, that means no path found.
    {
        auto endTime = std::chrono::high_resolution_clock::now();
        result.executionMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
        return result;
    }

    std::vector<std::string> path;
    std::string cur = destination;
    path.push_back(cur);

    while (cur != source)
    {
        cur = parent[cur];
        path.push_back(cur); // follow parent back to source
    }
    std::reverse(path.begin(), path.end());

    double totalDistance = 0.0;
    double totalTime = 0.0;
    double totalCost = 0.0;
    for (std::size_t i = 1; i < path.size(); ++i)
    {   // add all distances, etc
        const Edge& e = parentEdge[path[i]];
        totalDistance += e.distance;
        totalTime += e.time;
        totalCost += e.cost;
    }

    auto endTime = std::chrono::high_resolution_clock::now();

    //fill up result variables

    result.found = true;
    result.path = std::move(path);
    result.totalDistance = totalDistance;
    result.totalTime = totalTime;
    result.totalCost = totalCost;
    result.totalWeight = dist[destination];
    result.executionMs = std::chrono::duration<double, std::milli>(endTime - startTime).count();
    return result;
}

void printPathResult(const PathResult& result,
                     const std::string& source,
                     const std::string& destination,
                     RoutingMode mode,
                     double customDistanceWeight,
                     double customTimeWeight,
                     double customCostWeight) {
    std::cout << "\n";
    if (!result.found) {
        std::cout << "No route found from " << source << " to " << destination << ".\n";
        std::cout << "Execution time: " << std::fixed << std::setprecision(3)
                  << result.executionMs << " ms\n";
        return;
    }

    std::string modeName;
    switch (mode) {
        case RoutingMode::ShortestDistance: modeName = "Shortest distance"; break;
        case RoutingMode::FastestTime: modeName = "Fastest route"; break;
        case RoutingMode::CheapestCost: modeName = "Cheapest route"; break;
        case RoutingMode::CustomWeighted: modeName = "Custom weighted route"; break;
    }

    std::cout << modeName << " result\n";
    if (mode == RoutingMode::CustomWeighted) {
        std::cout << "Custom weights (distance/time/cost): "
                  << customDistanceWeight << " / "
                  << customTimeWeight << " / "
                  << customCostWeight << "\n";
    }

    std::cout << "Path: ";
    for (std::size_t i = 0; i < result.path.size(); ++i) {
        std::cout << result.path[i];
        if (i + 1 < result.path.size()) {
            std::cout << " -> ";
        }
    }
    std::cout << "\n";

    std::cout << "Total distance: " << std::fixed << std::setprecision(2)
              << result.totalDistance << "\n";
    std::cout << "Total time:     " << std::fixed << std::setprecision(2)
              << result.totalTime << "\n";
    std::cout << "Total cost:     " << std::fixed << std::setprecision(2)
              << result.totalCost << "\n";
    std::cout << "Objective value: " << std::fixed << std::setprecision(2)
              << result.totalWeight << "\n";
    std::cout << "Execution time:  " << std::fixed << std::setprecision(3)
              << result.executionMs << " ms\n";
}
