#pragma once
#include <nlohmann/json.hpp>
#include<vector>
#include"net_models.hpp"
#include<map>

using namespace std;
using json = nlohmann::json;

int get_random_traffic(int min,int max);
json::array_t parse_roads_data();
RoadNetGraph extract_nodes_edges(json::array_t roads_data,RoadNetGraph& graph);
int create_or_get_node_idx(const string& node_name, map<string,int>& nodes_str_map, int& counter, RoadNetGraph& g);
std::string trim(const std::string& s);
std::vector<std::string> split(const std::string& s, char delimiter);
Node get_random_point(map<int,Node>& nodes_data);