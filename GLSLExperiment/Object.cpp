#include "graphicsElements.h"


void Object::draw(GLuint model_loc, Mesh& mesh){
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, dm * sm);
	mesh.draw();
}