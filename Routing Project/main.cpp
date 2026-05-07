#include "graph.h"
#include <iostream>
#include <iomanip>
#include <limits>

namespace {

void clearInputLine()
{
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

RoutingMode askMode() {
    int choice;
    while (true)
    {

        std::cout << "\nChoose routing mode:\n";
        std::cout << "1. Shortest distance\n";
        std::cout << "2. Fastest route\n";
        std::cout << "3. Cheapest route\n";
        std::cout << "4. Custom weighted route\n";
        std::cout << "5. Compare all modes\n";
        std::cout << "Selection: ";

        if (std::cin >> choice && choice >= 1 && choice <= 5)
        {
            if (choice == 5)
            {
                return static_cast<RoutingMode>(5);
            }
            return static_cast<RoutingMode>(choice);
        }

        std::cout << "Invalid selection. Try again.\n";
        clearInputLine();
    }
}

RouteConstraints askConstraints() {
    RouteConstraints constraints;
    char answer;

    std::cout << "Avoid any nodes? (y/n): ";
    std::cin >> answer;
    if (answer == 'y' || answer == 'Y')
    {
        std::cout << "Enter node names to avoid, separated by spaces. Type END to finish: ";
        while (true) {
            std::string node;
            std::cin >> node;
            if (node == "END") {
                break;
            }
            constraints.avoidedNodes.insert(node);
        }
    }

    std::cout << "Avoid any transport types? (y/n): ";
    std::cin >> answer;
    if (answer == 'y' || answer == 'Y') {
        std::cout << "Enter transport types to avoid (bus metro walk, etc.), separated by spaces. Type END to finish: ";
        while (true) {
            std::string type;
            std::cin >> type;
            if (type == "END") {
                break;
            }
            constraints.avoidedTransportTypes.insert(type);
        }
    }

    return constraints;
}

void runSingleMode(const Graph& graph,
                   const std::string& source,
                   const std::string& destination,
                   RoutingMode mode) {
    RouteConstraints constraints = askConstraints();

    double dw = 1.0, tw = 1.0, cw = 1.0;
    if (mode == RoutingMode::CustomWeighted) {
        std::cout << "Enter custom weights for distance time cost: ";
        std::cin >> dw >> tw >> cw;
    }

    PathResult result = dijkstra(graph, source, destination, mode, constraints, dw, tw, cw);
    printPathResult(result, source, destination, mode, dw, tw, cw);
}

void compareAllModes(const Graph& graph,
                     const std::string& source,
                     const std::string& destination) {
    RouteConstraints constraints = askConstraints();

    double dw, tw, cw;
    std::cout << "Enter custom weights for the comparison run (distance time cost): ";
    std::cin >> dw >> tw >> cw;

    const std::pair<RoutingMode, std::string> modes[] = {
        {RoutingMode::ShortestDistance, "Shortest distance"},
        {RoutingMode::FastestTime, "Fastest route"},
        {RoutingMode::CheapestCost, "Cheapest route"},
        {RoutingMode::CustomWeighted, "Custom weighted route"}
    };

    std::cout << "\nMode comparison for " << source << " -> " << destination << "\n";
    for (const auto& [mode, name] : modes) {
        PathResult result = dijkstra(graph, source, destination, mode, constraints, dw, tw, cw);
        std::cout << name << ": ";
        if (result.found) {
            std::cout << std::fixed << std::setprecision(3) << result.executionMs << " ms, "
                      << "objective=" << std::fixed << std::setprecision(2) << result.totalWeight << "\n";
        } else {
            std::cout << "no route found, "
                      << std::fixed << std::setprecision(3) << result.executionMs << " ms\n";
        }
    }
}

} // namespace

int main()
{

    Graph graph;
    std::string filename;

    std::cout << "Enter map file name (example: city_map.txt): ";
    std::cin >> filename;

    if (!graph.loadFromFile(filename))
    {
        std::cout << "Failed to load map file.\n";
        return 1;
    }

    std::cout << "Loaded graph with " << graph.nodeCount() << " nodes.\n";

    while (true)
    {
        std::string source, destination;
        std::cout << "\nEnter starting node: ";
        std::cin >> source;
        std::cout << "Enter destination node: ";
        std::cin >> destination;

        RoutingMode mode = askMode();
        if (static_cast<int>(mode) == 5)
        {
            compareAllModes(graph, source, destination);
        }
        else
        {
            runSingleMode(graph, source, destination, mode);
        }

        char again;
        std::cout << "\nSearch another route? (y/n): ";
        std::cin >> again;
        if (again != 'y' && again != 'Y') {
            break;
        }
    }

    std::cout << "Goodbye.\n";
    return 0;
}
