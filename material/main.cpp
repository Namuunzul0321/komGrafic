// main.cpp
// Simple OBJ loader + texture mapping (GLUT / GLU).
// Requires: stb_image.h and tiny_obj_loader.h in same folder.
//
// Compile (macOS):
// clang++ main.cpp -std=c++11 -I. -framework OpenGL -framework GLUT -o render_app
// ./render_app

#include <iostream>
#include <vector>
#include <string>
#include <cstring>

#include <GLUT/glut.h>
#include <OpenGL/glu.h>

#define STB_IMAGE_IMPLEMENTATION
#include "stb_image.h"

#define TINYOBJLOADER_IMPLEMENTATION
#include "tiny_obj_loader.h"

GLuint texID = 0;
tinyobj::attrib_t attrib;
std::vector<tinyobj::shape_t> shapes;
std::vector<tinyobj::material_t> materials;

float angleX = 20.0f, angleY = 30.0f;
int screen_w = 900, screen_h = 600;

// change these to your files (absolute or relative)
const std::string OBJ_PATH = "/mnt/data/Character.obj";
const std::string TEX_PATH = "/mnt/data/Mapping.jpg"; // primary UV texture

// Load image with stb_image and create GL texture
bool LoadTexture(const std::string &path, GLuint &outTex)
{
    int w,h,channels;
    unsigned char *data = stbi_load(path.c_str(), &w, &h, &channels, 4);
    if(!data) {
        std::cerr << "Failed to load texture: " << path << std::endl;
        return false;
    }
    glGenTextures(1, &outTex);
    glBindTexture(GL_TEXTURE_2D, outTex);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);

    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, w, h, 0, GL_RGBA, GL_UNSIGNED_BYTE, data);
    gluBuild2DMipmaps(GL_TEXTURE_2D, GL_RGBA, w, h, GL_RGBA, GL_UNSIGNED_BYTE, data);

    stbi_image_free(data);
    return true;
}

bool LoadOBJ(const std::string &objfile)
{
    std::string warn, err;
    bool ret = tinyobj::LoadObj(&attrib, &shapes, &materials, &warn, &err, objfile.c_str(), nullptr, true);
    if (!warn.empty()) std::cout << "WARN: " << warn << std::endl;
    if (!err.empty()) std::cerr << "ERR: " << err << std::endl;
    return ret;
}

void SetupLighting()
{
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    GLfloat amb[] = {0.25f,0.25f,0.28f,1.0f};
    GLfloat dif[] = {0.9f,0.9f,0.95f,1.0f};
    GLfloat pos[] = {3.0f, 7.0f, 5.0f, 1.0f};
    glLightfv(GL_LIGHT0, GL_AMBIENT, amb);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, dif);
    glLightfv(GL_LIGHT0, GL_POSITION, pos);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 30.0f);
}

void initGL()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glShadeModel(GL_SMOOTH);
    glEnable(GL_TEXTURE_2D);
    glClearColor(0.38f, 0.72f, 0.98f, 1.0f); // soft water-blue background
    SetupLighting();

    // load OBJ
    if(!LoadOBJ(OBJ_PATH)) {
        std::cerr << "Failed to load OBJ: " << OBJ_PATH << std::endl;
        exit(1);
    }
    // load texture
    if(!LoadTexture(TEX_PATH, texID)) {
        std::cerr << "Warning: could not load texture: " << TEX_PATH << std::endl;
        // continue without texture
        texID = 0;
    }
}

void drawModel()
{
    if(texID) glBindTexture(GL_TEXTURE_2D, texID);
    // iterate shapes
    for (size_t s = 0; s < shapes.size(); s++) {
        size_t index_offset = 0;
        // a shape contains mesh.num_face_vertices faces.
        for (size_t f = 0; f < shapes[s].mesh.num_face_vertices.size(); f++) {
            int fv = shapes[s].mesh.num_face_vertices[f];
            // For safety, draw triangles or polygons as GL_TRIANGLES (triangulated OBJ usually)
            if (fv == 3) {
                glBegin(GL_TRIANGLES);
            } else {
                glBegin(GL_POLYGON);
            }

            for (int v = 0; v < fv; v++) {
                tinyobj::index_t idx = shapes[s].mesh.indices[index_offset + v];
                // normal
                if (idx.normal_index >= 0) {
                    float nx = attrib.normals[3*idx.normal_index + 0];
                    float ny = attrib.normals[3*idx.normal_index + 1];
                    float nz = attrib.normals[3*idx.normal_index + 2];
                    glNormal3f(nx, ny, nz);
                }
                // texcoord
                if (idx.texcoord_index >= 0 && texID) {
                    float tx = attrib.texcoords[2*idx.texcoord_index + 0];
                    float ty = attrib.texcoords[2*idx.texcoord_index + 1];
                    glTexCoord2f(tx, 1.0f - ty); // flip v if needed
                }
                // vertex
                float vx = attrib.vertices[3*idx.vertex_index + 0];
                float vy = attrib.vertices[3*idx.vertex_index + 1];
                float vz = attrib.vertices[3*idx.vertex_index + 2];
                glVertex3f(vx, vy, vz);
            }
            glEnd();
            index_offset += fv;
        }
    }
}

void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // simple orbit camera
    glTranslatef(0.0f, -1.0f, -6.0f);
    glRotatef(angleX, 1, 0, 0);
    glRotatef(angleY, 0, 1, 0);

    // center & scale model a bit (optional)
    glScalef(0.04f, 0.04f, 0.04f); // scale depending on model size - adjust if character too big/small
    // Optional: center model by computing bbox (left as exercise)

    drawModel();

    glutSwapBuffers();
}

void reshape(int w, int h)
{
    if(h==0) h = 1;
    screen_w = w; screen_h = h;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0, (double)w/h, 0.1, 100.0);
    glMatrixMode(GL_MODELVIEW);
}

void keyboard(unsigned char key, int x, int y)
{
    switch(key) {
        case 27: exit(0); break;
        case 'a': angleY -= 5.0f; break;
        case 'd': angleY += 5.0f; break;
        case 'w': angleX -= 5.0f; break;
        case 's': angleX += 5.0f; break;
    }
    glutPostRedisplay();
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(screen_w, screen_h);
    glutCreateWindow("OBJ + Texture - Simple Viewer");

    initGL();
    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);

    glutMainLoop();
    return 0;
}
