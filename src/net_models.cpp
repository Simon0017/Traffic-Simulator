#include"net_models.hpp"
#include<string>
#include<vector>
#include<iostream>
#include<limits>
#include<fmt/core.h>

using namespace std;
using namespace fmt;

Node& Node::setName(string new_name){
    name = new_name;
    return *this;
}

Edge& Edge::setWeight(int new_weight){
    weight = new_weight;
    return *this;
}

Edge defaultEd(){
    Edge ed;
    ed.name = "";
    ed.distance = 0;
    ed.weight = 0;

    return ed;
}



void RoadNetGraph::addEdge(int start_node,int end_node,Edge e){
    adj_list[start_node].push_back({end_node,e});
    adj_list[end_node].push_back({start_node,e});
}

void RoadNetGraph::addNodeData(int node,Node data){
    try
    {
        if (nodes_data.find(node) == nodes_data.end()) {
            all_node_indices.push_back(node);
        }
        nodes_data[node] = data;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}

Node RoadNetGraph::getNodeData(int node){
    Node node_data;
    if (nodes_data.find(node) != nodes_data.end())
    {
        node_data = nodes_data[node];
    }
    return node_data;
}

void RoadNetGraph::updateNodeStrMap(string name,int idx){
    try
    {
        nodes_str_map[name] = idx;
    }
    catch(const std::exception& e)
    {
        std::cerr << e.what() << '\n';
    }
    
}
int RoadNetGraph::getNodeidx(string name){
    int idx;
    if (nodes_str_map.find(name) != nodes_str_map.end())
    {
        idx = nodes_str_map[name];
    }

    return idx;
    
}

void RoadNetGraph::display(){
    for (int node_idx : all_node_indices)
    {
        println("Node: {}",getNodeData(node_idx).name);
        string indent = "\t";

        if (adj_list.find(node_idx) != adj_list.end())
        {
            for (auto& neighbour : adj_list[node_idx])
            {
                int neighbor_node = neighbour.first;
                Node node = getNodeData(neighbor_node);
                string neighbor_name = node.name;
                Edge edge = neighbour.second;

                if (neighbor_name.empty())continue;
                println("{}Connected to {}, via: {} Road, distance: {}km, weight: {} density",indent,neighbor_name,edge.name,edge.distance,edge.weight);
            }
        }
    }
    
}

Edge RoadNetGraph::getEdge(int start_node_idx,int end_node_idx){
    auto it = adj_list.find(start_node_idx);
    if (it == adj_list.end()) throw std::runtime_error("no start node");
    for (auto &p : it->second) {
        if (p.first == end_node_idx) return p.second;
    }
    throw std::runtime_error("edge not found");
}


vector<pair<int,Edge>> RoadNetGraph::getDijkstraPath(string start_node_name,string end_node_name,vector<int> predecessors){
    vector<pair<int,Edge>> path;

    int start_node_idx = getNodeidx(start_node_name);
    int end_node_idx = getNodeidx(end_node_name);
    int current_node_idx = end_node_idx;

    if (current_node_idx < 0 || current_node_idx >= (int)predecessors.size()) {
        return path;
    }

    if (start_node_idx == end_node_idx) {
        path.push_back({start_node_idx, defaultEd()});
        return path;
    }

    while (current_node_idx != start_node_idx)
    {
        int prev_node_idx = predecessors.at(current_node_idx);
        if (prev_node_idx < 0) {
            // no path
            return vector<pair<int,Edge>>();
        }

        Edge ed = getEdge(prev_node_idx, current_node_idx);
        path.insert(path.begin(), {current_node_idx, ed});
        current_node_idx = prev_node_idx;
    }

    path.insert(path.begin(), {start_node_idx, defaultEd()});
    return path;
}



pair<float,vector<pair<int,Edge>>> RoadNetGraph::dijkstra(string start_node_name,string end_node_name){
    vector<float> distances(adj_list.size(), numeric_limits<float>::infinity());
    vector<int> predecessors(adj_list.size(), -1);
    vector<bool> visited(adj_list.size(), false);

    int start_node_idx = getNodeidx(start_node_name);
    int end_node_idx = getNodeidx(end_node_name);

    distances.at(start_node_idx) = 0;

    for (size_t i = 0; i < adj_list.size(); i++)
    {
        float min_distance = numeric_limits<float>::infinity();
        int u = -1;

        for (size_t j = 0; j < adj_list.size(); j++)
        {
            if (!visited.at(j) && distances.at(j) < min_distance)
            {
                min_distance = distances.at(j);
                u = j;
            }
        }

        if (u == -1)
        {
            println("[-] No reachable unvisited node left; terminating");
            break;
        }

        if (u == end_node_idx)
        {
            // println("[+] Reached target node: {}", getNodeData(u).name);
            break;
        }

        visited.at(u) = true;
        // println("[*] Passed the node: {}", getNodeData(u).name);

        for (auto &&neighbour : adj_list.at(u))
        {
            int v = neighbour.first;
            Edge e = neighbour.second;
            float e_distance = e.distance;

            if (!visited.at(v))
            {
                float alternative = distances.at(u) + e_distance;

                if (alternative < distances.at(v))
                {
                    distances.at(v) = alternative;
                    predecessors.at(v) = u;
                }
            }
        }
    }
    vector<pair<int,Edge>> path = getDijkstraPath(start_node_name, end_node_name, predecessors);
    
    pair<float,vector<pair<int,Edge>>> return_value = std::make_pair(distances.at(end_node_idx),path);

    return return_value;

}

void RoadNetGraph::displaypath(pair<float,vector<pair<int,Edge>>> dij_path,string start_node_name,string end_node_name){
    float tot_distance = dij_path.first;
    int start_node_idx = getNodeidx(start_node_name);
    int end_node_idx = getNodeidx(end_node_name);
    Node start_node = getNodeData(start_node_idx);
    Node end_node = getNodeData(end_node_idx);
    
    println("\n╔══════════════════════════════════════════════════════╗");
    println("║              🗺️  SHORTEST PATH REPORT               ║");
    println("╚══════════════════════════════════════════════════════╝");

    println("\n📍  FROM  ::  {:<25}   →   📍  TO  ::  {:<25}", 
            start_node.name, end_node.name);

    println("📏  TOTAL DISTANCE :: {:.2f} Km", tot_distance);

    println("\n┌────────────────────── ROUTE TRACE ──────────────────────┐\n");

    for (int i = 0; i < dij_path.second.size(); i++)
    {
        auto path = dij_path.second.at(i);
        string nd = getNodeData(path.first).name;
        string ed_name = path.second.name;
        float ed_distance = path.second.distance;

        bool is_start = (i == 0);
        bool is_end = (i == dij_path.second.size() - 1);

        if (is_start)
        {
            println("   🚀  START NODE");
            println("   ───────────────────────────────────────────────");
            println("   ▶  {:<25}", nd);
            println("   ");
        }
        else if (is_end)
        {
            println("   ───────────────────────────────────────────────");
            println("   🏁  END NODE");
            println("   ▶  {:<25}", nd);
            println("   ");
            println("   🧭  FINAL STEP VIA  {:<15}  ({:.2f} Km)", ed_name, ed_distance);
        }
        else
        {
            println("   ➜  {:<25}", nd);
            println("      via  {:<15}  •  {:.2f} Km", ed_name, ed_distance);
            println("   ");
        }
    }

    println("└─────────────────────────────────────────────────────────┘");
    println("\n✨ Route optimized successfully\n\n\n");
    

}

void RoadNetGraph::listNodes(){
    for (int i = 0; i < adj_list.size(); i++)
    {
        Node node_data = getNodeData(i);

        println("{}. {}",i,node_data.name);
    }
    println("\n");
}


void RoadNetGraph::update_edge_list(Edge ed){
    this->all_edges.insert({ed.name,ed});
}

map<int, vector<pair<int,Edge>>> RoadNetGraph::get_adj_list(){
    return this->adj_list;
}


map<int,Node> RoadNetGraph::get_nodes_data(){
    return this->nodes_data;
}


map<string,int> RoadNetGraph::get_nodes_str_map(){
    return this->nodes_str_map;
}


map<string,Edge> RoadNetGraph::get_all_edges(){
    return this->all_edges;
}