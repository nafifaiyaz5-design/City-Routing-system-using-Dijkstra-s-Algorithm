#include "graph.h"
#include <fstream>
#include <sstream>
#include <iostream>

bool Graph::loadFromFile(const std::string& filename) {//returns a boolean, , and loadFromFile is a function of the Graph class
    std::ifstream file(filename);
    if (!file) {
        return false;
    }//we try to read the file into "file". if for some reason that fails, we return false immediately

    std::string line;//this variable will store each line, one at a time, from the text file.
    while (std::getline(file, line))  //what this basically does it, it reads each line from "file", and stores it in "line"
    {
        if (line.empty() || line[0] == '#') {//line[0] means first character of the line, so if that character is #, that means the line is a comment. so we skip that line
            continue;//this is to skip empty lines
        }

        std::istringstream iss(line);//iss is basically a variable. u could name it anything. this line reads a string text from the variable line, kinda like how u read from cin>>x
        std::string from, to, transportType;
        double distance, time, cost;

        if (!(iss >> from >> to >> transportType >> distance >> time >> cost)) // this basically assigns the parsed string into the different variables "from","to" , etc. if the condition is false, then go into the next iteration.
        {
            continue;
        }

        addEdge(from, to, transportType, distance, time, cost); //this basically adds weights and attributes to each edge. "from" means from which node, say A. "to" means to which node, say D. and other attributes are like so.
        // so this creates a path like say A->B->C->D, and assigns weights and what not.
        addEdge(to, from, transportType, distance, time, cost);
        // the reverse is done too cuz these are undirected graphs.
    }

    return true;
}

void Graph::addEdge(const std::string& from,
                    const std::string& to,
                    const std::string& transportType,
                    double distance,
                    double time,
                    double cost)
{
    adj[from].push_back(Edge{to, transportType, distance, time, cost}); // basically, from the node "from" you can go the node "to", with the corresponding properties or attributes.
    // pushback essentially adds an element to the back.
    if (adj.find(to) == adj.end()) // this looks for the destination node, which is "to". if we reached the end, that means it is not found. so just assign it empty.
    {
        adj[to] = {};// assigning it empty
    }
}

const std::vector<Edge>& Graph::getNeighbors(const std::string& node) const // this function basically returns the neighbors of a node, by reference, without copying
{
    // this  function takes a node as input by name by reference, not just a copy
    static const std::vector<Edge> empty; // this creates a static empty vector. the static means that once created , it  can be reused, its value is essentially retained
    // this is kinda a safe fallback in case node doesnt exist.
    auto it = adj.find(node); // auto basically lets compiler decide what data type it is. instead of int x=5, we can write auto x=5, and the compiler will decide that it is an int
    if (it == adj.end())
    {
        return empty;
    }
    return it->second;
    //this will basically return an edge
}

bool Graph::hasNode(const std::string& node) const// the purpose of this function is to check if the node exists in the graph
{
    if(adj.find(node)!= adj.end())
    {
        return true;
    }
    else
        return false;
}

std::vector<std::string> Graph::getNodes() const
{
    std::vector<std::string> nodes;

    for (const auto& pair : adj)// pair stores each nodes' information as a pair. literally. pair.first stores node name, and pair.second stores node edges. thats it
    {
        nodes.push_back(pair.first);
    }

    return nodes;
}

std::size_t Graph::nodeCount() const// pretty self explanatory. counts the number of nodes.
{
    return adj.size();
}
