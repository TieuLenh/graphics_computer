#include "graphicsElements.h"


// remember to prototype
void generateGeometry( void );
void initGPUBuffers( void );
void shaderSetup( void );
void display( void );
void keyboard( unsigned char key, int x, int y );

using namespace std;


GLuint wd_w = 1000, wd_h = 600;


GLuint program, model_loc;

Cube c1;
TriPrism t2;

void generateGeometry( void ) {
	c1.setColor(1, 0, 1);
	t2.setColor(0.5, 1, 1);
}

Mesh cubeMesh;
Mesh triPrismMesh;

void initGPUBuffers( void )
{
	cubeMesh.init(); 
	cubeMesh.setDataToBuffer(c1.getGraphicsArr());

	triPrismMesh.init(); 
	triPrismMesh.setDataToBuffer(t2.getGraphicsArr());
}

void drawInstance(Mesh& mesh, mat4& model, GLuint model_loc)
{
	glUniformMatrix4fv(model_loc, 1, GL_TRUE, model);
	mesh.draw();
}

void shaderSetup(void)
{
	// Nạp các shader và sử dụng chương trình shader
	program = InitShader("vshader1.glsl", "fshader1.glsl");   // hàm InitShader khai báo trong Angel.h
	glUseProgram(program);
	
	// Khởi tạo thuộc tính vị trí đỉnh từ vertex shader
	GLuint loc_vPosition = glGetAttribLocation(program, "vPosition");
	GLuint loc_vColor = glGetAttribLocation(program, "vColor");



	cubeMesh.setupLayout(loc_vPosition, loc_vColor);
	triPrismMesh.setupLayout(loc_vPosition, loc_vColor);
	

	model_loc = glGetUniformLocation(program, "model");

	glEnable(GL_DEPTH_TEST);
	glClearColor(1.0, 1.0, 1.0, 1.0);

}

mat4 ctm_global;



void display(void)
{
	glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

	drawInstance(triPrismMesh, ctm_global * Translate(-0.5, 0, 0), model_loc);
	drawInstance(cubeMesh, ctm_global * Translate(0.5, 0, 0), model_loc);

	glutSwapBuffers();
}



void keyboard( unsigned char key, int x, int y )
{
		switch (key)
		{
			case 27: exit(0);
		}
		glutPostRedisplay();
}


int main( int argc, char **argv )
{
	// main function: program starts here

    glutInit( &argc, argv );                       
    glutInitDisplayMode( GLUT_DOUBLE|GLUT_RGBA);
    glutInitWindowSize( wd_w, wd_h);                 
	glutInitWindowPosition(100,150);               
    glutCreateWindow( "project" );  

	glewInit();										

    generateGeometry( );                          
    initGPUBuffers();							   
    shaderSetup();     

    glutKeyboardFunc( keyboard );                  
	glutDisplayFunc( display );
	glutMainLoop();
    return 0;
}

