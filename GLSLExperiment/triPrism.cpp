// triPrism.cpp
#include "graphicsElements.h"

TriPrism::TriPrism() {
    topology.resize(6);
    topology.at(0).pos = Position(0 - 0.5, 0 - 0.5, 0, 2.0);
    topology.at(1).pos = Position(1 - 0.5, 0 - 0.5, 0, 2.0);
    topology.at(2).pos = Position(0.5 - 0.5, 1 - 0.5, 0, 2.0);

    topology.at(3).pos = Position(0 - 0.5, 0 - 0.5, -1, 2.0);
    topology.at(4).pos = Position(1 - 0.5, 0 - 0.5, -1, 2.0);
    topology.at(5).pos = Position(0.5 - 0.5, 1 - 0.5, -1, 2.0);

    topology.at(0).col = Color(0.0, 0.0, 0.0, 1.0); // black
    topology.at(1).col = Color(1.0, 0.0, 0.0, 1.0); // red
    topology.at(2).col = Color(1.0, 1.0, 0.0, 1.0); // yellow
    topology.at(3).col = Color(0.0, 1.0, 0.0, 1.0); // green
    topology.at(4).col = Color(0.0, 0.0, 1.0, 1.0); // blue
    topology.at(5).col = Color(1.0, 0.0, 1.0, 1.0); // magenta
    ga.synPosArr(topology, allFaceOrder());
    ga.synColArr(topology, allFaceOrder());
}

vector<int> TriPrism::allFaceOrder() {
    vector<int> result;
    vector<vector<int>> temp(5);
    temp.at(0) = { 0, 1, 2 };
    temp.at(1) = { 3, 4, 5 };
    temp.at(2) = GraphicsArr::quadFaceOrder(3, 0, 1, 4);
    temp.at(3) = GraphicsArr::quadFaceOrder(3, 0, 2, 5);
    temp.at(4) = GraphicsArr::quadFaceOrder(5, 2, 1, 4);

    for (vector<int>& v : temp) {
        result.insert(result.end(), v.begin(), v.end());
    }
    return result;
};

void TriPrism::setColor(float r, float g, float b, float a) {
    vec4 tempCol = { r, g, b, a };
    int tempSize = topology.size();
    for (int i = 0; i < tempSize; i++) {
        topology.at(i).col = tempCol;
    }
    ga.synColArr(topology, allFaceOrder());
}