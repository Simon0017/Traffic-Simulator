#pragma once
#include<string>
#include<vector>
#include<map>
#include"net_models.hpp"

using namespace std;

class Vehicle:public RoadNetGraph
{
private:
    string type;
    int speed; //km/h

    // path
    vector<pair<int,Edge>> path; //full route
    int path_cursor; //which step of path we're currently on ---current node

    // live position
    float progress;
    int from_node;
    int to_node;

    Node starting_point;
    Node destination;
public:
    Vehicle(map<int,Node> nodes_data);
    ~Vehicle() {}

    void set_speed(int speed);
    void tick(float tick_time);
    string get_type();
};



class VehicleManager
{
private:
    /* data */
public:
    VehicleManager(/* args */);
    ~VehicleManager();
};

VehicleManager::VehicleManager(/* args */)
{
}

VehicleManager::~VehicleManager()
{
}
