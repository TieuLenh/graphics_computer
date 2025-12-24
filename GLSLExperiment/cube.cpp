// cube.cpp

#include "graphicsElements.h"
// cube in CPU side
Cube::Cube() {
    topology.resize(8);
    topology.at(0).pos = Position(-0.5, -0.5, 0.5, 1.0);
    topology.at(1).pos = Position(-0.5, 0.5, 0.5, 1.0);
    topology.at(2).pos = Position(0.5, 0.5, 0.5, 1.0);
    topology.at(3).pos = Position(0.5, -0.5, 0.5, 1.0);
    topology.at(4).pos = Position(-0.5, -0.5, -0.5, 1.0);
    topology.at(5).pos = Position(-0.5, 0.5, -0.5, 1.0);
    topology.at(6).pos = Position(0.5, 0.5, -0.5, 1.0);
    topology.at(7).pos = Position(0.5, -0.5, -0.5, 1.0);

    topology.at(0).col = Color(0.0, 0.0, 0.0, 1.0); // black
    topology.at(1).col = Color(1.0, 0.0, 0.0, 1.0); // red
    topology.at(2).col = Color(1.0, 1.0, 0.0, 1.0); // yellow
    topology.at(3).col = Color(0.0, 1.0, 0.0, 1.0); // green
    topology.at(4).col = Color(0.0, 0.0, 1.0, 1.0); // blue
    topology.at(5).col = Color(1.0, 0.0, 1.0, 1.0); // magenta
    topology.at(6).col = Color(1.0, 1.0, 1.0, 1.0); // white
    topology.at(7).col = Color(0.0, 1.0, 1.0, 1.0); // cyan

    // synchorus arr for binding to VBO
    ga.synPosArr(topology, allFaceOrder());
    ga.synColArr(topology, allFaceOrder());
}

vector<int> Cube::allFaceOrder() {
    vector<int> result;
    vector<vector<int>> temp(6);
    temp.at(0) = GraphicsArr::quadFaceOrder(1, 0, 3, 2);
    temp.at(1) = GraphicsArr::quadFaceOrder(2, 3, 7, 6);
    temp.at(2) = GraphicsArr::quadFaceOrder(3, 0, 4, 7);
    temp.at(3) = GraphicsArr::quadFaceOrder(6, 5, 1, 2);
    temp.at(4) = GraphicsArr::quadFaceOrder(4, 5, 6, 7);
    temp.at(5) = GraphicsArr::quadFaceOrder(5, 4, 0, 1);

    for (vector<int>& v : temp) {
        result.insert(result.end(), v.begin(), v.end());
    }
    return result;
}

void Cube::setColor(float r, float g, float b, float a) {
    vec4 tempCol = { r, g, b, a };
    int tempSize = topology.size();
    for (int i = 0; i < tempSize; i++) {
        topology.at(i).col = tempCol;
    }
    ga.synColArr(topology, allFaceOrder());
}

// Cube in GPU side;

