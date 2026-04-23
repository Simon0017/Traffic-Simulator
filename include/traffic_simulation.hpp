#pragma once
#include<string>
#include<map>
#include<vector>

#include"net_models.hpp"

using namespace std;



enum class TLColor{
    RED,
    YELLOW,
    GREEN,
};


struct RoadNetState
{
    map<int, vector<pair<int,Edge>>> adj_list;
    map<int,Node> nodes_data;
    map<string,int> nodes_str_map;
    map<string,Edge> all_edges;
};


struct TrafficLight
{
    string name;
    Node juntion;
    Edge road;
    TLColor status;
};

string color_enum_to_string(TLColor color);
TLColor string_to_color_enum(const string& color);

class TrafficSimulator:public RoadNetGraph
{
private:
    RoadNetState road_net_state;
    map<string,TrafficLight> trafficlights;
    map<int,vector<pair<string,Edge>>> node_lights_map; // Maps node idx to pairs of traffic light name and edge
    map<string,vector<pair<string,Node>>> edge_lights_map; //maps edge name to pairs of traffic lights names and Nodes
public:
    TrafficSimulator(RoadNetState state);
    ~TrafficSimulator() {}

    void assign_traffic_lights();
    bool is_lights_needed(int juntion_idx,Edge ed);
    TrafficLight create_or_get_traffic_light_index(Node juntion,Edge road);
    void update_lights_map(int node_idx,TrafficLight traffic_l,Edge road);
};