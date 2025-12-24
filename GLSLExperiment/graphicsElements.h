// grphics element.h

// pipline: Vertex Shader → (Tesselation) → (Geometry Shader) → Rasterizer → Fragment Shader → Framebuffer
/*
    CPU(bạn code)
        ↓
    VAO + VBO(lưu trạng thái + dữ liệu đỉnh)
        ↓
    Vertex Shader(chạy song song trên hàng nghìn core GPU) → biến mỗi đỉnh thành vị trí màn hình + truyền màu / normal / uv...
        ↓
    Primitive Assembly(ghép 3 đỉnh thành tam giác)
        ↓
    Rasterization(quét tam giác → sinh ra hàng triệu fragment)
        ↓
    Fragment Shader(tô màu cho từng pixel)
        ↓
    Framebuffer(màn hình bạn thấy) 

    [Geometry] → [Mesh] → [Renderable] → [Scene]
*/


#pragma once
#include "Angel.h"
#include <vector>
#include <typeinfo> // kiem tra kieu du lieu cua 1 bien chua biet. vd: cout << typeid(GL_ARRAY_BUFFER).name() << endl; -> int

using std::vector;
using std::cout;
using std::endl;

typedef vec4 Position; 
typedef vec4 Color;
typedef vec4 Normal;


struct Vertex {
    Position pos = {0, 0, 0, 0};    // Toa do dinh
    Color col = {0, 0, 0, 0};       // mau cua dinh 
};


struct GraphicsArr {
    vector<Position> posArr;    // mang position vao VBO
    vector<Color> colArr;       // mang color vao VBO

    // dong bo voi topology
    void synPosArr(vector<Vertex> topology, vector<int> order);
    void synColArr(vector<Vertex> topology, vector<int> order);
    // lay do dai mang position hoac color (co cung kich co)
    size_t getAttribByte();
    int getAttribSize();
    // bonus 
    vector<int> static quadFaceOrder(int a, int b, int c, int d) { return { a, b, c, a, c, d }; }
};


struct Mesh {
    GLuint vao = 0; // VAO cua 1 mesh
    GLuint vbo = 0; // VBO cua 1 mesh
    GLsizei vertexCount = 0; // ngan cach pos va col khi dua vao VBO
	GLsizei vertexAttribByte = 0; // so byte cua vertex attribute (chi co pos hoac col)

    Mesh();
    // disable copying
    
    Mesh(const Mesh&) = delete;
    Mesh& operator=(const Mesh&) = delete;
    // huy doi tuong
    ~Mesh();

    // init 
    void init();

    // binding vao VAO cua mesh
    void bindToVAO();

    // binding vao VBO cua mesh
    void bindToVBO();

    // dua vao GPU mang pos va col
    void setDataToBuffer(GraphicsArr ga);

    // tao bo cuc dua vao vertex shader de vshader doc duoc phan nao cua trong VBO la pos, phan nao la col,
    void setupLayout(GLuint loc_pos, GLuint loc_col);

    // ve instance doi voi moi doi tuong theo VAO duoc bind
    void draw();

    // bonus check VAO hien tai
    GLint static curentVAO() {
        GLint result = 0;
        glGetIntegerv(GL_VERTEX_ARRAY_BINDING, &result);
        return result;
    }
};


struct ShaderProgram {
	GLuint id;                  // program ID

    // attribute locations
	GLint loc_pos;              // vPosition
	GLint loc_normal;           // vNormal

    // uniform locations
	GLint loc_model;            // Model
	GLint loc_view;             //  View
	GLint loc_proj;             // Projection

	GLint loc_Ambient;          // AmbientProduct / anh sang xung quanh : ka * Ia
	GLint loc_Diffuse;          // DiffuseProduct / anh sang phan tan : kd * Id
	GLint loc_Specular;         // SpecularProduct / anh sang phan chieu : ks * Is
	GLint loc_LightPos;         // LightPosition / vi tri nguon sang
	GLint loc_Shininess;        // Shininess / độ bóng

    void init(char* vs, char* fs) {
        id = InitShader(vs, fs);
        glUseProgram(id);

        loc_pos = glGetAttribLocation(id, "vPosition");
        loc_normal = glGetAttribLocation(id, "vNormal");

        loc_model = glGetUniformLocation(id, "Model");
        loc_view = glGetUniformLocation(id, "View");
        loc_proj = glGetUniformLocation(id, "Projection");

        loc_Ambient = glGetUniformLocation(id, "AmbientProduct");
        loc_Diffuse = glGetUniformLocation(id, "DiffuseProduct");
        loc_Specular = glGetUniformLocation(id, "SpecularProduct");
        loc_LightPos = glGetUniformLocation(id, "LightPosition");
        loc_Shininess = glGetUniformLocation(id, "Shininess");
    }

    void use() {
        glUseProgram(id);
    }
};

struct Material {
    vec4 ambient;
    vec4 diffuse;
    vec4 specular;
    float shininess;

    void apply(ShaderProgram& shader) {
        glUniform4fv(shader.loc_Ambient, 1, ambient);
        glUniform4fv(shader.loc_Diffuse, 1, diffuse);
        glUniform4fv(shader.loc_Specular, 1, specular);
        glUniform1f(shader.loc_Shininess, shininess);
    }
};

struct Light {
    vec4 position;

    void apply(ShaderProgram& shader) {
        glUniform4fv(shader.loc_LightPos, 1, position);
    }
};

struct Transform {
    vec3 position;
    vec3 rotation;
    vec3 scale;

    mat4 model() const;
};

struct Entity {
    Mesh* mesh;
    ShaderProgram* shader;
    Transform transform;

    void draw() {
        shader->use();
        glUniformMatrix4fv(shader->loc_model, 1, GL_TRUE, transform.model());
        mesh->draw();
    }
};



class Cube{
    private:
        vector<Vertex> topology;
        GraphicsArr ga;
    protected:
        vector<int> allFaceOrder();
    public:
        
        Cube();

        vector<vec4> getPosArr() { return ga.posArr; }

        vector<vec4> getColArr() { return ga.colArr; }
        
        void setColor(float r = 0, float g = 0, float b = 0, float a = 1);

        size_t getAttribByte() { return ga.getAttribByte(); }

        GraphicsArr getGraphicsArr() {
            return ga;
        }
        
};



class TriPrism {
    private:
        vector<Vertex> topology;
        GraphicsArr ga;
    protected:
        vector<int> allFaceOrder();
    public:
        TriPrism();

        void setColor(float r = 0, float g = 0, float b = 0, float a = 1);

        vector<vec4> getPosArr() { return ga.posArr; }

        vector<vec4> getColArr() { return ga.colArr; }
        size_t getAttribByte() { return ga.getAttribByte(); };

        GraphicsArr getGraphicsArr() {
            return ga;
        }
};




typedef vec4 dependentMatrix;
typedef vec4 selfMatrix;

class Object {
    protected:
        dependentMatrix dm = (1, 1, 1, 1);
        selfMatrix sm = (1, 1, 1, 1);
    public:
        void draw(GLuint model_loc, Mesh& mesh);
};