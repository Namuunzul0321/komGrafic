// droplet_to_snow.cpp
// Water droplet falls, on impact morphs into stylized snowflake(s).
// Uses GLUT + GLU. macOS compile: clang++ droplet_to_snow.cpp -framework OpenGL -framework GLUT -o droplet

#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#include <cmath>
#include <vector>
#include <cstdlib>

struct Snowflake {
    float x, y, z;
    float life;      // remaining life (0..1)
    float speedY;
    float rotation;
    float rotSpeed;
    int arms;        // number of arms
    float armLen;
    float scale;
    float hue;       // color variation
};

GLUquadric *quad;
float dropY = 4.5f;         // starting height
float dropX = 0.0f;
float dropZ = -6.0f;
float dropRadius = 0.35f;
bool falling = true;
bool morphing = false;
float morphT = 0.0f;        // 0..1 morph interpolation
std::vector<Snowflake> flakes;

// utility random in [a,b]
float rnd(float a, float b) { return a + static_cast<float>(rand()) / RAND_MAX * (b-a); }

// create a random snowflake at (x,y,z)
void spawnSnowflake(float x, float y, float z) {
    Snowflake s;
    s.x = x + rnd(-0.3f, 0.3f);
    s.y = y;
    s.z = z + rnd(-0.3f, 0.3f);
    s.life = 1.0f;
    s.speedY = rnd(-0.002f, -0.02f);
    s.rotation = rnd(0.0f, 360.0f);
    s.rotSpeed = rnd(-1.0f, 1.0f);
    s.arms = rand()%5 + 6;          // 6..10 arms
    s.armLen = rnd(0.4f, 0.9f);
    s.scale = rnd(0.6f, 1.2f);
    s.hue = rnd(0.55f, 0.75f);      // bluish-white hue
    flakes.push_back(s);
}

// HSV->RGB simple
void hsvToRgb(float h, float s, float v, float &r, float &g, float &b) {
    int i = int(h*6.0f);
    float f = h*6.0f - i;
    float p = v*(1.0f - s);
    float q = v*(1.0f - f*s);
    float t = v*(1.0f - (1.0f - f)*s);
    switch(i % 6) {
        case 0: r=v,g=t,b=p; break;
        case 1: r=q,g=v,b=p; break;
        case 2: r=p,g=v,b=t; break;
        case 3: r=p,g=q,b=v; break;
        case 4: r=t,g=p,b=v; break;
        case 5: r=v,g=p,b=q; break;
    }
}

// draw glossy droplet (sphere with subtle specular)
void drawDroplet(float x, float y, float z, float r) {
    glPushMatrix();
    glTranslatef(x,y,z);
    // simple material
    GLfloat mat_diff[] = {0.6f, 0.85f, 0.95f, 1.0f};
    GLfloat mat_spec[] = {0.9f, 0.9f, 0.95f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT_AND_DIFFUSE, mat_diff);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_spec);
    glMaterialf(GL_FRONT, GL_SHININESS, 60.0f);
    gluSphere(quad, r, 36, 18);
    glPopMatrix();
}

// draw a stylized snowflake at position
void drawSnowflake(const Snowflake &s) {
    glPushMatrix();
    glTranslatef(s.x, s.y, s.z);
    glScalef(s.scale, s.scale, s.scale);
    glRotatef(s.rotation, 0,1,0);

    // color from hue (soft white-blue)
    float r,g,b;
    hsvToRgb(s.hue, 0.2f, 1.0f, r, g, b);
    glColor4f(r, g, b, 0.95f * s.life);

    // center tiny hexagon
    float center = 0.05f;
    glBegin(GL_TRIANGLE_FAN);
    glVertex3f(0,0,0);
    for(int i=0;i<=6;i++){
        float a = i/6.0f * 2.0f*M_PI;
        glVertex3f(cos(a)*center, 0.0f, sin(a)*center);
    }
    glEnd();

    // draw arms with small branches
    int arms = s.arms;
    for (int i=0;i<arms;i++){
        float ang = (float)i/arms * 2.0f*M_PI;
        glPushMatrix();
        glRotatef(ang*180.0f/M_PI, 0,1,0);
        // main arm
        glBegin(GL_QUADS);
        float len = s.armLen;
        float w = 0.02f;
        glVertex3f(0.05f, 0.0f, 0.06f);
        glVertex3f(0.05f, 0.0f, -0.06f);
        glVertex3f(len, 0.0f, -0.02f);
        glVertex3f(len, 0.0f, 0.02f);
        glEnd();
        // two small branches
        float bx = len*0.45f, by = 0.0f, bz = 0.0f;
        for (int bsign=-1; bsign<=1; bsign+=2){
            glBegin(GL_TRIANGLES);
            glVertex3f(bx, by, bz);
            glVertex3f(bx+0.12f, by, bsign*0.08f);
            glVertex3f(bx+0.08f, by, bsign*0.02f);
            glEnd();
        }
        glPopMatrix();
    }

    glPopMatrix();
}

void drawGround() {
    // simple ground plane line
    glDisable(GL_LIGHTING);
    glColor3f(0.85f, 0.95f, 1.0f);
    glBegin(GL_QUADS);
    glVertex3f(-10.0f, -0.6f, -10.0f);
    glVertex3f( 10.0f, -0.6f, -10.0f);
    glVertex3f( 10.0f, -0.62f, 10.0f);
    glVertex3f(-10.0f, -0.62f, 10.0f);
    glEnd();
    glEnable(GL_LIGHTING);
}

void RenderScene() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    // camera
    gluLookAt(0.0f, 2.0f, 6.0f,
              0.0f, 0.0f, -6.0f,
              0.0f, 1.0f, 0.0f);

    // draw ground
    drawGround();

    // draw droplet while falling or morphing
    if (falling) {
        drawDroplet(dropX, dropY, dropZ, dropRadius);
    } else if (morphing && morphT < 1.0f) {
        // during morph we render shrinking droplet and emerging snowflake(s)
        float dropr = dropRadius * (1.0f - morphT);
        if (dropr > 0.02f) {
            drawDroplet(dropX, dropY, dropZ, dropr);
        }
    }

    // draw flakes
    for (auto &f: flakes) {
        drawSnowflake(f);
    }

    glutSwapBuffers();
}

void Update(int value) {
    // simple background movement: none
    if (falling) {
        // accelerate downwards slightly
        dropY -= 0.035f; // speed
        if (dropY <= -0.3f) {
            // impact: start morph
            falling = false;
            morphing = true;
            morphT = 0.0f;
            // spawn several flakes with variety
            int n = 3 + rand()%4;
            for (int i=0;i<n;i++) spawnSnowflake(dropX, dropY, dropZ);
        }
    } else if (morphing) {
        morphT += 0.04f; // morph progress speed
        // during morph, we scale up flakes slightly and reduce droplet
        for (auto &f: flakes) {
            f.scale += 0.01f * (1.0f + rnd(0.0f, 0.4f));
            f.rotation += f.rotSpeed * 2.0f;
        }
        if (morphT >= 1.0f) {
            morphing = false;
        }
    } else {
        // normal flakes behavior: fall & fade
        for (int i = (int)flakes.size()-1; i>=0; --i) {
            auto &f = flakes[i];
            f.y += f.speedY;
            f.rotation += f.rotSpeed;
            f.life -= 0.005f;
            if (f.life <= 0.0f || f.y < -1.5f) {
                // remove
                flakes.erase(flakes.begin() + i);
            }
        }
        // occasionally spawn new droplet
        if (flakes.empty() && rand()%200 == 0) {
            // reset droplet
            dropY = 4.5f;
            falling = true;
            morphing = false;
        }
    }

    glutPostRedisplay();
    glutTimerFunc(16, Update, 0);
}

void ChangeSize(int w, int h) {
    if (h==0) h=1;
    glViewport(0,0,w,h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w/h, 1.0f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
}

void SetupRC() {
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE);
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // light
    GLfloat ambient[] = {0.5f,0.6f,0.7f,1.0f};
    GLfloat diffuse[] = {0.9f,0.95f,1.0f,1.0f};
    GLfloat pos[] = { -2.0f, 4.0f, 3.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_AMBIENT, ambient);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, diffuse);
    glLightfv(GL_LIGHT0, GL_POSITION, pos);

    quad = gluNewQuadric();
    gluQuadricNormals(quad, GLU_SMOOTH);

    // background: soft water-blue gradient approximation via clear color
    glClearColor(0.38f, 0.72f, 0.98f, 1.0f);

    // seed random
    srand( (unsigned)time(NULL) );
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700);
    glutCreateWindow("Droplet -> Snowflake morph");

    SetupRC();
    glutDisplayFunc(RenderScene);
    glutReshapeFunc(ChangeSize);
    glutTimerFunc(16, Update, 0);

    glutMainLoop();
    return 0;
}
