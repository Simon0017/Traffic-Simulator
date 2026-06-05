#include <nlohmann/json.hpp>
#include<fstream>
#include<random>
#include<fmt/core.h>
#include<map>
#include<string>
#include <sstream>

#include"net_models.hpp"
#include"utils.hpp"

using namespace fmt;
using json = nlohmann::json;
using namespace std;

int get_random_traffic(int min = 1,int max = 100){
    random_device rd;

    mt19937 gen(rd());

    uniform_int_distribution<> distr(min,max);

    return distr(gen);
}


json::array_t parse_roads_data(){
    ifstream file("data/kenya_city_roads.json");
    json data = json::parse(file);

    return data["all_roads"];

}

RoadNetGraph extract_nodes_edges(json::array_t roads_data,RoadNetGraph& graph){
    map<string,int> nodes_str_map; // for mapping node names to the index
    int counter = 0;

    for (auto & road : roads_data)
    {
        string road_name = road.value("name","");
        float distance = road.value("length_km",0.0f);
        string start_node_name = road.value("start_node","");
        string end_node_name = road.value("end_node","");

        int start_node_idx = create_or_get_node_idx(start_node_name, nodes_str_map, counter, graph);
        int end_node_idx = create_or_get_node_idx(end_node_name, nodes_str_map, counter, graph);

        Edge rd;
        rd.name = road_name;
        rd.distance = distance;
        rd.nodes_idx = make_pair(start_node_idx,end_node_idx);
        rd.weight = 0;

        graph.update_edge_list(rd);
        graph.addEdge(start_node_idx, end_node_idx, rd);
    }

    return graph;
}


int create_or_get_node_idx(const string& node_name, map<string,int>& nodes_str_map, int& counter, RoadNetGraph& g){
    auto it = nodes_str_map.find(node_name);
    if (it != nodes_str_map.end()){
        return it->second;
    }

    int idx = counter;
    Node node;
    node.setName(node_name);
    nodes_str_map[node_name] = idx;
    g.updateNodeStrMap(node_name, idx);
    g.addNodeData(idx, node);
    counter++;
    return idx;
}

std::vector<std::string> split(const std::string& s, char delimiter)
{
    std::vector<std::string> tokens;
    std::stringstream ss(s);
    std::string item;

    while (std::getline(ss, item, delimiter))
    {
        tokens.push_back(item);
    }

    return tokens;
}


std::string trim(const std::string& s)
{
    auto start = std::find_if(s.begin(), s.end(), [](unsigned char ch) {
        return !std::isspace(ch);
    });

    auto end = std::find_if(s.rbegin(), s.rend(), [](unsigned char ch) {
        return !std::isspace(ch);
    }).base();

    if (start >= end) return "";

    return std::string(start, end);
}

Node get_random_point(map<int,Node>& nodes_data){
    random_device rd;
    mt19937 gen(rd());

    uniform_int_distribution<> distr(0, nodes_data.size() - 1);
    int random_index = distr(gen);
    auto it = nodes_data.find(random_index);
    if (it != nodes_data.end())
    {
        return it->second;
    }

    return Node(); // Return an empty Node if not found
}

