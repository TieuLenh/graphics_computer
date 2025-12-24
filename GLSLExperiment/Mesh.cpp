#include "graphicsElements.h"

// constructor
Mesh::Mesh() {};


// huy doi tuong
Mesh::~Mesh() {
	if (vbo) glDeleteBuffers(1, &vbo); // xoa VBO
	if (vao) glDeleteVertexArrays(1, &vao); // xoa VAO
}

// init 
void Mesh::init() {
	glGenVertexArrays(1, &vao); // tao VAO
	glGenBuffers(1, &vbo); // tao VBO
}

// binding vao VAO cua mesh
void Mesh::bindToVAO() {
	glBindVertexArray(vao); // bind VAO de lam viec
}
// binding vao VBO cua mesh
void Mesh::bindToVBO() {
	bindToVAO(); // phai bind VAO truoc
	glBindBuffer(GL_ARRAY_BUFFER, vbo); // bind VBO de lam viec
}
// dua vao VBO du lieu mang pos va col 
void Mesh::setDataToBuffer(GraphicsArr ga) {
    bindToVBO();
	// luu so luong vertex + so byte cua vertex attribute
	vertexCount = ga.getAttribSize(); // so luong vertex
	vertexAttribByte = ga.getAttribByte(); // so byte cua vertex attribute (chi co pos hoac col)
	// dua du lieu vao VBO 
	glBufferData(GL_ARRAY_BUFFER, 2 * vertexAttribByte, NULL, GL_STATIC_DRAW); // cap phat bo nho tren GPU
	glBufferSubData(GL_ARRAY_BUFFER, 0, vertexAttribByte, ga.posArr.data()); // dua mang pos vao VBO
	glBufferSubData(GL_ARRAY_BUFFER, vertexAttribByte, vertexAttribByte, ga.colArr.data()); // dua mang col vao VBO
}
// tao bo cuc dua vao vertex shader de vshader doc duoc phan nao cua trong VBO la pos, phan nao la col,
void Mesh::setupLayout(GLuint loc_pos, GLuint loc_col) {
	bindToVBO(); // phai bind VBO truoc
	// cau hinh layout
	glEnableVertexAttribArray(loc_pos); // cho phep attribute pos
	glVertexAttribPointer(loc_pos, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(0)); // lay du lieu pos tu dau VBO

	glEnableVertexAttribArray(loc_col); // cho phep attribute col
	glVertexAttribPointer(loc_col, 4, GL_FLOAT, GL_FALSE, 0, BUFFER_OFFSET(vertexCount)); // lay du lieu col tu VBO, sau mang pos
}
// ve instance doi voi moi doi tuong theo VAO duoc bind
void Mesh::draw() {
    glBindVertexArray(vao); // bind VAO de GPU biet render phan nao
	glDrawArrays(GL_TRIANGLES, 0, vertexCount); // ve
}