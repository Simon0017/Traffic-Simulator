#pragma once
#include<string>

using namespace std;

enum class NodeControlMode{
    NORMAL,
    DYNAMIC
};

enum class TLColor{
    RED,
    YELLOW,
    GREEN,
};


struct TrafficLight
{
    string name;
    TLColor status;

    TrafficLight & setStatus(TLColor new_status);
};