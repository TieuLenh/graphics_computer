// Graphics array

#include "graphicsElements.h"

// dong bo pos tu topology
void GraphicsArr::synPosArr(vector<Vertex> topology, vector<int> order) {
    posArr.clear();
    for (int& idx : order) {
        posArr.push_back(topology.at(idx).pos);
    }
}

// dong bo col tu topology
void GraphicsArr::synColArr(vector<Vertex> topology, vector<int> order) {
    colArr.clear();
    for (int& idx : order) {
        colArr.push_back(topology.at(idx).col);
    }
}

// lay do dai mang position hoac color (co cung kich co)
size_t GraphicsArr::getAttribByte() {
    return posArr.size() * sizeof(vec4);
}

int GraphicsArr::getAttribSize() { return posArr.size(); }

// bonus 