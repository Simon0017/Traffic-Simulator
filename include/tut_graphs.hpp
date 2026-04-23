#pragma once

#include<iostream>
#include<fmt/core.h>
#include<vector>
#include<map>
#include<string>

using namespace std;
using namespace fmt;

class Graph
{
private:
    int numVertices;
    int** adjMatrix;
public:
    Graph(int vertices) {
        numVertices = vertices;
        adjMatrix = new int*[numVertices];

        for (int i = 0; i < numVertices; i++)
        {
            adjMatrix[i] = new int[numVertices];
            for (int j = 0; j < numVertices; j++)
            {
                adjMatrix[i][j] = 0;
            }
            
        }
        
    }
    ~Graph() {
        for (int i = 0; i < numVertices; i++)
        {
            delete[] adjMatrix[i];

        }

        delete[] adjMatrix;
        
    }

    void addEdge(int i,int j){
        adjMatrix[i][j] = 1;
        adjMatrix[j][i] = 1;


    }

    void removeEdge(int i,int j){
        adjMatrix[i][j] = 0;
        adjMatrix[i][j] = 0;
    }

    void display(){
        for (int i = 0; i < numVertices; i++)
        {
            for (int j = 0; j < numVertices; j++)
            {
                print("{} ",adjMatrix[i][j]);
            }

            cout << endl;
            
        }
        
    }
};

class GraphAdjacencyList
{
private:
    int numVertices;
    vector<vector<int>> adjList;
    map<int,string> nodeData;
public:
    GraphAdjacencyList(int vertices) {
        numVertices = vertices;
        adjList.resize(numVertices);
    }

    void addEdge(int u,int v){
        adjList[u].push_back(v);
        adjList[v].push_back(u);
    }

    void addNodeData(int node,string data){
        nodeData[node] = data;
    }

    string getNodeData(int node){
        string data  =  to_string(node);
        if (nodeData.find(node) != nodeData.end())
        {
            data = nodeData[node];
        }

        return data;
        
    }

    void display(){
        for (int i = 0; i < numVertices; i++)
        {
            print("{} : ",getNodeData(i));
            for (int neighbour : adjList[i])
            {
                print("{} | ",getNodeData(neighbour));
            }

            cout << endl;
            
        }
        
    }

    ~GraphAdjacencyList() {}
};