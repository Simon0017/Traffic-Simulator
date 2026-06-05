#pragma once
#include<string>
#include<vector>
#include<map>
#include"shared_models.hpp"

using namespace std;


struct Edge
{
    string name;
    float distance; //km
    int weight;
    pair<int,int> nodes_idx;

    Edge& setWeight(int new_weight);
};


struct Node
{
    string name;
    map<string,TrafficLight*> lights; // edge name-> Traffic light pointer
    NodeControlMode control_mode;
    float imbalance_ratio;

    Node&  setName(string new_name);

    bool operator==(const Node& other) const {
        return name == other.name; 
    }

    bool operator!=(const Node& other) const{
        return !(*this == other);
    }
};



class RoadNetGraph
{
private:
    map<int, vector<pair<int,Edge>>> adj_list;
    map<int,Node> nodes_data;
    map<string,int> nodes_str_map;
    vector<int> all_node_indices;
    map<string,Edge> all_edges;
public:
    RoadNetGraph() {}
    ~RoadNetGraph() {}

    void addEdge(int start_node,int end_node,Edge e);
    void addNodeData(int node,Node data);
    Node getNodeData(int node);
    void updateNodeStrMap(string name,int idx);
    int getNodeidx(string name);
    Edge getEdge(int start_node_idx,int end_node_idx);
    vector<pair<int,Edge>> getDijkstraPath(string start_node_name,string end_node_name,vector<int> predecessors);
    pair<float,vector<pair<int,Edge>>> dijkstra(string start_node_name,string end_node_name);
    void display();
    void displaypath(pair<float,vector<pair<int,Edge>>> dij_path,string start_node_name,string end_node_name);
    void listNodes();
    void update_edge_list(Edge ed);
    map<int, vector<pair<int,Edge>>> get_adj_list();
    map<int,Node> get_nodes_data();
    map<string,int> get_nodes_str_map();
    map<string,Edge> get_all_edges();
};
