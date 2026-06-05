#include<string>
#include<map>
#include<unordered_map>
#include<vector>
#include<fmt/core.h>

#include"net_models.hpp"
#include"traffic_simulation.hpp"
#include"vehicles.hpp"
#include"utils.hpp"
#include<thread>

using namespace std;
using namespace fmt;

TrafficLight & TrafficLight::setStatus(TLColor new_status){
    this->status = new_status;
    return *this;
}

string color_enum_to_string(TLColor color){
    switch (color)
    {
    case TLColor::RED:
        return "RED";
    case TLColor::YELLOW:
        return "YELLOW";
    case TLColor::GREEN:
        return "GREEN";
    default:
        return "UNKNOWN"; 
    }
}

TLColor string_to_color_enum(const string& color){
    
    static const unordered_map<string,TLColor> color_map = {
        {"RED", TLColor::RED},
        {"YELLOW", TLColor::YELLOW},
        {"GREEN", TLColor::GREEN}
    };

    return color_map.at(color);

}

TrafficSimulator::TrafficSimulator(RoadNetState state){
    this->road_net_state = state;
    assign_traffic_lights();
}

void TrafficSimulator::assign_traffic_lights(){
    for (auto & road_pair: this->road_net_state.all_edges)
    {
        auto& road_name = road_pair.first;
        auto& road = road_pair.second;
        int node_a_idx = road.nodes_idx.first;
        bool node_a_t_lighgting = is_lights_needed(node_a_idx,road);
        if (node_a_t_lighgting)
        {   
            Node node = getNodeData(node_a_idx);
            TrafficLight tl_a = create_or_get_traffic_light_index(node,road);

            update_lights_map(node_a_idx,tl_a,road);
            
        }
        

        int node_b_idx = road.nodes_idx.second;
        bool node_b_idx_t_lighting = is_lights_needed(node_b_idx,road);

        if (node_b_idx_t_lighting)
        {
            Node node_b = getNodeData(node_b_idx);
            TrafficLight tl_b = create_or_get_traffic_light_index(node_b,road);

            update_lights_map(node_b_idx,tl_b,road);
        }
        
        
    }
    
}

bool TrafficSimulator::is_lights_needed(int juntion_idx,Edge ed){
    vector<pair<int,Edge>> neighbour_pair;
    auto it = this->road_net_state.adj_list.find(juntion_idx);
    if (it != this->road_net_state.adj_list.end())
    {
        neighbour_pair = it->second;
        if (neighbour_pair.size() > 2)
        {
            return true;
        }
        
    }

    return false;
    
}

TrafficLight TrafficSimulator::create_or_get_traffic_light_index(Node junction,Edge road){
    string node_name = junction.name;
    string tl_name = fmt::format("{}-{}",node_name,road.name);

    string cleaned_name = trim(tl_name);
    auto it = this->trafficlights.find(cleaned_name);

    if (it != this->trafficlights.end())
    {
        return it->second;
    }
    
    TrafficLight tl;
    tl.status = TLColor::RED;

    return tl;

}

void TrafficSimulator::update_lights_map(int node_idx,TrafficLight traffic_l,Edge road){
    Node junction = getNodeData(node_idx);

    junction.lights.insert({road.name,&traffic_l});
    this->trafficlights.insert({traffic_l.name,traffic_l});
}

void TrafficSimulator::simulation(int no_of_vehicles){

    
}

void TrafficSimulator::normal_control_mode(Node& node){
    int lights_no = node.lights.size();

    for (auto &light_entry:node.lights)
    {
        auto &road_name = light_entry.first;
        auto &light = light_entry.second;
    }
    
}