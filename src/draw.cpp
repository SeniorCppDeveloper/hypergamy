#include "../include/draw.h"
#include "../include/scene.h"

#include <GLFW/glfw3.h>
#include <GL/glu.h>
#include <cmath>

void drawSphere(float x, float y, float z, float r, float R, float G, float B, bool glow) {
    glPushMatrix();
    glTranslatef(x, y, z);

    GLfloat diff[] = { R, G, B, 1.0f };
    GLfloat em[] = { 0, 0, 0, 1.0f };
    if (glow) {
        em[0] = R * 0.5f;
        em[1] = G * 0.5f;
        em[2] = B * 0.5f;
    }

    glMaterialfv(GL_FRONT, GL_DIFFUSE, diff);
    glMaterialfv(GL_FRONT, GL_EMISSION, em);

    GLUquadric* q = gluNewQuadric();
    gluQuadricNormals(q, GLU_SMOOTH);
    gluSphere(q, r, 24, 24);
    gluDeleteQuadric(q);
    glPopMatrix();
}

void drawLine3D(const Line& l) {
    glDisable(GL_LIGHTING);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    if (l.colorType == 0) glColor4f(0.8f, 0.1f, 0.2f, 0.85f);
    else                  glColor4f(0.1f, 0.6f, 0.9f, 0.85f);

    glLineWidth(2.0f);
    glBegin(GL_LINES);
    glVertex3f(l.x1, l.y1, l.z1);
    glVertex3f(l.x2, l.y2, l.z2);
    glEnd();

    glEnable(GL_LIGHTING);
    glDisable(GL_BLEND);
}

static void letterM(float x, float y, float z, float s) {
    glBegin(GL_LINES);
    glVertex3f(x, y, z);                                   glVertex3f(x, y + s, z);
    glVertex3f(x, y + s, z);                               glVertex3f(x + s * 0.5f, y + s * 0.5f, z);
    glVertex3f(x + s * 0.5f, y + s * 0.5f, z);             glVertex3f(x + s, y + s, z);
    glVertex3f(x + s, y + s, z);                           glVertex3f(x + s, y, z);
    glEnd();
}

static void letterA(float x, float y, float z, float s) {
    glBegin(GL_LINES);
    glVertex3f(x, y, z);                                   glVertex3f(x + s * 0.5f, y + s, z);
    glVertex3f(x + s * 0.5f, y + s, z);                    glVertex3f(x + s, y, z);
    glVertex3f(x + s * 0.25f, y + s * 0.5f, z);            glVertex3f(x + s * 0.75f, y + s * 0.5f, z);
    glEnd();
}

static void letterN(float x, float y, float z, float s) {
    glBegin(GL_LINES);
    glVertex3f(x, y, z);                                   glVertex3f(x, y + s, z);
    glVertex3f(x, y + s, z);                               glVertex3f(x + s, y, z);
    glVertex3f(x + s, y, z);                               glVertex3f(x + s, y + s, z);
    glEnd();
}

static void letterW(float x, float y, float z, float s) {
    glBegin(GL_LINES);
    glVertex3f(x, y + s, z);                               glVertex3f(x + s * 0.25f, y, z);
    glVertex3f(x + s * 0.25f, y, z);                       glVertex3f(x + s * 0.5f, y + s * 0.5f, z);
    glVertex3f(x + s * 0.5f, y + s * 0.5f, z);             glVertex3f(x + s * 0.75f, y, z);
    glVertex3f(x + s * 0.75f, y, z);                       glVertex3f(x + s, y + s, z);
    glEnd();
}

static void letterO(float x, float y, float z, float s) {
    glBegin(GL_LINE_LOOP);
    for (int k = 0; k < 24; ++k) {
        const float ang = k * 2.0f * 3.14159265f / 24.0f;
        glVertex3f(x + s * 0.5f + cos(ang) * s * 0.4f, y + s * 0.5f + sin(ang) * s * 0.5f, z);
    }
    glEnd();
}

void drawWordMAN(float x, float y, float z, float s) {
    glDisable(GL_LIGHTING);
    glColor3f(0, 0, 0);
    glLineWidth(3.0f);
    letterM(x, y, z, s);
    letterA(x + s * 1.2f, y, z, s);
    letterN(x + s * 2.4f, y, z, s);
    glEnable(GL_LIGHTING);
}

void drawWordWOMAN(float x, float y, float z, float s) {
    glDisable(GL_LIGHTING);
    glColor3f(0, 0, 0);
    glLineWidth(3.0f);
    letterW(x, y, z, s);
    letterO(x + s * 1.2f, y, z, s);
    letterM(x + s * 2.4f, y, z, s);
    letterA(x + s * 3.6f, y, z, s);
    letterN(x + s * 4.8f, y, z, s);
    glEnable(GL_LIGHTING);
}

void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_LIGHT1);

    GLfloat l0pos[] = { 5.0f, 10.0f, 8.0f, 1.0f };
    GLfloat l0diff[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, l0pos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, l0diff);

    GLfloat l1pos[] = { -5.0f, -5.0f, 5.0f, 1.0f };
    GLfloat l1diff[] = { 0.3f, 0.4f, 0.6f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, l1pos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE, l1diff);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glShadeModel(GL_SMOOTH);
}
