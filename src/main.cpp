#include<iostream>
#include<fmt/core.h>
#include<string>

#include"net_models.hpp"
#include"utils.hpp"
#include"traffic_simulation.hpp"


using namespace std;
using namespace fmt;

int main(){

    RoadNetGraph g;
    json::array_t roads_data = parse_roads_data();
    g = extract_nodes_edges(roads_data,g);

    // g.display();
    println("Juntions/town list");
    g.listNodes();

    // while (true)
    // {   
    //     string start;
    //     string end;
    //     print("Enter start point: ");
    //     getline(cin,start);
    //     start = trim(start);
    //     print("Enter the stop point: ");
    //     getline(cin,end);
    //     end = trim(end);

    //     pair<float,vector<pair<int,Edge>>> dij_path = g.dijkstra(start,end);
    //     g.displaypath(dij_path,start,end);


    // }
    
    RoadNetState state;
    state.adj_list = g.get_adj_list();
    state.nodes_data = g.get_nodes_data();
    state.nodes_str_map = g.get_nodes_str_map();
    state.all_edges = g.get_all_edges();

    TrafficSimulator simulator(state);
    

    return 0;
}