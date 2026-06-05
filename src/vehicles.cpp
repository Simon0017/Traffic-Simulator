#include"vehicles.hpp"
#include<string>
#include"net_models.hpp"
#include"utils.hpp"
#include<map>
#include<fmt/core.h>

using namespace std;
using namespace fmt;

Vehicle::Vehicle(map<int,Node> nodes_data){
    this->starting_point = get_random_point(nodes_data);
    Node destination;
    
    while (true)
    {
        destination = get_random_point(nodes_data);
        if (this->starting_point != destination)
        {
            this->destination = destination;
            break;
        }
        
    }

    this->speed = 50; // in kms
    this->type = "car";
    
}

void Vehicle::set_speed(int speed){
    this->speed = speed;
}

string Vehicle::get_type(){
    return this->type;
}

/**
 * progress = speed * dt /distance
 *  dt        = simulated time elapsed this tick (e.g. 1.0 second)
 * speed     = metres per second
 *  distance  = edge length in metres
 * @param tick_time in seconds 
 */
void Vehicle::tick(float tick_time){
    Edge current_edge = path[path_cursor].second;
    float edge_distance_m = current_edge.distance * 1000.0f;
    float speed_ms = speed / 3.6f;

    float delta = (speed_ms * tick_time) / edge_distance_m;
    progress += delta;

    if (progress > 1.0f)
    {
        //move to the next node or request admission
        //check the traffic light
        Node node = getNodeData(path_cursor);
        TrafficLight* light;
        auto it = node.lights.find(current_edge.name);
        if (it != node.lights.end())
        {
            light = it->second;
        }

        if (light != nullptr && (light->status == TLColor::RED || light->status == TLColor::YELLOW))
        {
            //wait
            progress = 1.0f; // stay at the end of the edge
        }
        else
        {
            //move to the next edge
            path_cursor++;
            progress = 0.0f;
            from_node = to_node;
            current_edge.weight--;

            if (path_cursor < path.size())
            {
                to_node = path[path_cursor].first;
                Edge next_edge = path[path_cursor].second;
                next_edge.weight++;
            }
            else
            {
                //reached destination
                //remove vehicle from simulation
                println("{} has reached destination:{}.",this->type,node.name);
            }
        }
        
    }
    
}