//
//  main.cpp
//  Smart Cooler 
//  Original created by Julian Masaninga on 19/11/2025.



#include <iostream>
#include <string>
#include <cmath>
#include <cstdlib>


#include <GL/gl.h>
#include <GL/glu.h>
#include <GL/glut.h>


using namespace std;

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// ========== GLOBAL VARIABLES ==========
// Rotation angles
float rotX = 20.0f;
float rotY = 30.0f;

// Zoom level
float zoomLevel = -12.0f;
const float MIN_ZOOM = -20.0f;
const float MAX_ZOOM = -5.0f;

// Mouse tracking
int lastMouseX = 0, lastMouseY = 0;
bool mouseDown = false;

// Auto-rotation toggle
bool autoRotate = false;

// Door animation (blue side opens)
bool doorOpen = false;
float doorAngle = 0.0f;
float doorTargetAngle = 0.0f;
const float DOOR_OPEN_ANGLE = 90.0f;

// Water tap animation - sliding mechanism
bool tapExtended = false;
float tapPosition = 0.0f; // 0 = retracted, 1 = fully extended
float tapTargetPosition = 0.0f;
const float TAP_EXTEND_DISTANCE = 0.4f;

// Water pouring
bool waterPouring = false;
float pourAngle = 0.0f;
float pourTargetAngle = 0.0f;
const float POUR_ANGLE = 30.0f;

// Water level - no longer counts down
float waterLevel = 1.0f;

// Charging system
float chargingLightIntensity = 0.0f;
bool chargingLightIncreasing = true;
bool chargingEnabled = false;  // Charging system on/off
bool isCharging = false;       // Currently charging
float batteryLevel = 0.8f;     // Battery level (0.0 to 1.0)

// DEVICE POWER 
bool deviceOn = true;

// Cooler position (movable only in Z axis)
float coolerPosZ = 0.0f;
const float COOLER_SPEED = 0.2f;

// Handle animation (ejectable)
bool handleEjected = false;
float handlePosition = 0.0f; // 0 = retracted, 1 = fully ejected
float handleTargetPosition = 0.0f;
const float HANDLE_EJECT_DISTANCE = 0.4f;

// Platform grid for better visualization
const float PLATFORM_SIZE = 20.0f; // HUGE platform (20x20 units)
const float GRID_SIZE = 2.0f;      // Grid spacing

// Shelf thickness
const float SHELF_THICKNESS = 0.02f;

// Glass thickness for outer box
const float OUTER_GLASS_THICKNESS = 0.05f;

// Shadow properties
const float SHADOW_OFFSET = 0.01f;
const float SHADOW_ALPHA = 0.4f;

// ========== FUNCTION DECLARATIONS ==========
void setupLighting();
void drawCubeExterior();
void drawCoolerShadow();
void drawDoor();
void drawEjectableHandle();
void drawSlidingWaterTap();
void drawWaterCompartment();
void drawBattery();
void drawChargingPort();
void drawFridgeInterior();
void drawPlatform();
void drawRoomWalls();
void drawWheel(float x, float y, float z);
void drawCooler(); // unified transform wrapper
void renderBitmapString(float x, float y, void *font, const char *string);
void display();
void update(int value);
void keyboard(unsigned char key, int x, int y);
void specialKeys(int key, int x, int y);
void mouse(int button, int state, int x, int y);
void mouseMotion(int x, int y);
void reshape(int w, int h);

// ========== FUNCTION DEFINITIONS ==========

// Lighting setup
void setupLighting() {
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);

    // Main light from top-front-left
    GLfloat lightPos[]   = { 5.0f, 15.0f, 10.0f, 1.0f };
    GLfloat lightColor[] = { 1.0f,  1.0f,  1.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_POSITION, lightPos);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,  lightColor);
    glLightfv(GL_LIGHT0, GL_SPECULAR, lightColor);

    // Add interior light
    glEnable(GL_LIGHT1);
    GLfloat interiorLightPos[]   = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat interiorLightColor[] = { 0.9f, 0.8f, 0.7f, 1.0f };
    glLightfv(GL_LIGHT1, GL_POSITION, interiorLightPos);
    glLightfv(GL_LIGHT1, GL_DIFFUSE,  interiorLightColor);
    glLightfv(GL_LIGHT1, GL_SPECULAR, interiorLightColor);
    glLightf (GL_LIGHT1, GL_CONSTANT_ATTENUATION, 0.5f);

    // Add ambient light
    GLfloat ambientLight[] = { 0.6f, 0.6f, 0.6f, 1.0f };
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambientLight);

    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT, GL_AMBIENT_AND_DIFFUSE);

    GLfloat matSpec[] = { 0.5f, 0.5f, 0.5f, 1.0f };
    glMaterialfv(GL_FRONT, GL_SPECULAR, matSpec);
    glMateriali(GL_FRONT, GL_SHININESS, 50);
}

//exterior
void drawCubeExterior() {
    glPushMatrix();

    // Enable blending for transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Draw the left side (blue) first - will be drawn over by door
    glBegin(GL_QUADS);
    glColor4f(0.2f, 0.2f, 1.0f, 0.7f); glNormal3f(-1, 0, 0);
    glVertex3f(-1, -1, -1); glVertex3f(-1, -1,  1);
    glVertex3f(-1,  1,  1); glVertex3f(-1,  1, -1);
    glEnd();

    // Front face (red with tap) - semi-transparent
    glBegin(GL_QUADS);
    glColor4f(1.0f, 0.2f, 0.2f, 0.7f); glNormal3f(0, 0, 1);
    glVertex3f(-1, -1,  1); glVertex3f( 1, -1,  1);
    glVertex3f( 1,  1,  1); glVertex3f(-1,  1,  1);
    glEnd();

    // Back face (green) - semi-transparent
    glBegin(GL_QUADS);
    glColor4f(0.2f, 1.0f, 0.2f, 0.7f); glNormal3f(0, 0, -1);
    glVertex3f(-1, -1, -1); glVertex3f(-1,  1, -1);
    glVertex3f( 1,  1, -1); glVertex3f( 1, -1, -1);
    glEnd();

    // Right face (orange) - semi-transparent
    glBegin(GL_QUADS);
    glColor4f(1.0f, 0.5f, 0.0f, 0.7f); glNormal3f(1, 0, 0);
    glVertex3f(1, -1, -1); glVertex3f(1,  1, -1);
    glVertex3f(1,  1,  1); glVertex3f(1, -1,  1);
    glEnd();

    // Top face (purple) - semi-transparent
    glBegin(GL_QUADS);
    glColor4f(0.6f, 0.2f, 0.8f, 0.7f); glNormal3f(0, 1, 0);
    glVertex3f(-1, 1, -1); glVertex3f(-1, 1,  1);
    glVertex3f( 1, 1,  1); glVertex3f( 1, 1, -1);
    glEnd();

    // Bottom face (brown) - semi-transparent
    glBegin(GL_QUADS);
    glColor4f(0.6f, 0.3f, 0.0f, 0.7f); glNormal3f(0, -1, 0);
    glVertex3f(-1, -1, -1); glVertex3f( 1, -1, -1);
    glVertex3f( 1, -1,  1); glVertex3f(-1, -1,  1);
    glEnd();

    glDisable(GL_BLEND);

    // Draw frame edges for thickness (opaque)
    GLfloat frameAmbient[]  = {0.15f, 0.15f, 0.15f, 1.0f};
    GLfloat frameDiffuse[]  = {0.25f, 0.25f, 0.25f, 1.0f};
    GLfloat frameSpecular[] = {0.30f, 0.30f, 0.30f, 1.0f};

    glMaterialfv(GL_FRONT, GL_AMBIENT,  frameAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  frameDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, frameSpecular);

    // Front edges
    glColor3f(0.25f, 0.25f, 0.25f);
    glBegin(GL_QUADS);
    // Top front edge
    glNormal3f(0, 1, 0);
    glVertex3f(-1, 1, 1); glVertex3f(1, 1, 1);
    glVertex3f(1, 1 - OUTER_GLASS_THICKNESS, 1); glVertex3f(-1, 1 - OUTER_GLASS_THICKNESS, 1);

    // Bottom front edge
    glNormal3f(0, -1, 0);
    glVertex3f(-1, -1 + OUTER_GLASS_THICKNESS, 1); glVertex3f(1, -1 + OUTER_GLASS_THICKNESS, 1);
    glVertex3f(1, -1, 1); glVertex3f(-1, -1, 1);

    // Left front edge
    glNormal3f(-1, 0, 0);
    glVertex3f(-1, -1, 1); glVertex3f(-1 + OUTER_GLASS_THICKNESS, -1, 1);
    glVertex3f(-1 + OUTER_GLASS_THICKNESS, 1, 1); glVertex3f(-1, 1, 1);

    // Right front edge
    glNormal3f(1, 0, 0);
    glVertex3f(1 - OUTER_GLASS_THICKNESS, -1, 1); glVertex3f(1, -1, 1);
    glVertex3f(1, 1, 1); glVertex3f(1 - OUTER_GLASS_THICKNESS, 1, 1);
    glEnd();

    // Back edges
    glBegin(GL_QUADS);
    // Top back edge
    glNormal3f(0, 1, 0);
    glVertex3f(-1, 1, -1); glVertex3f(1, 1, -1);
    glVertex3f(1, 1 - OUTER_GLASS_THICKNESS, -1); glVertex3f(-1, 1 - OUTER_GLASS_THICKNESS, -1);

    // Bottom back edge
    glNormal3f(0, -1, 0);
    glVertex3f(-1, -1 + OUTER_GLASS_THICKNESS, -1); glVertex3f(1, -1 + OUTER_GLASS_THICKNESS, -1);
    glVertex3f(1, -1, -1); glVertex3f(-1, -1, -1);

    // Left back edge
    glNormal3f(-1, 0, 0);
    glVertex3f(-1, -1, -1); glVertex3f(-1 + OUTER_GLASS_THICKNESS, -1, -1);
    glVertex3f(-1 + OUTER_GLASS_THICKNESS, 1, -1); glVertex3f(-1, 1, -1);

    // Right back edge
    glNormal3f(1, 0, 0);
    glVertex3f(1 - OUTER_GLASS_THICKNESS, -1, -1); glVertex3f(1, -1, -1);
    glVertex3f(1, 1, -1); glVertex3f(1 - OUTER_GLASS_THICKNESS, 1, -1);
    glEnd();

    // Corner posts (structural support)
    glColor3f(0.2f, 0.2f, 0.2f);
    for (float x = -0.9f; x <= 0.9f; x += 1.8f) {
        for (float y = -0.9f; y <= 0.9f; y += 1.8f) {
            glPushMatrix();
            glTranslatef(x, y, 0.9f);
            glScalef(OUTER_GLASS_THICKNESS, OUTER_GLASS_THICKNESS, OUTER_GLASS_THICKNESS * 2);
            glutSolidCube(1.0f);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(x, y, -0.9f);
            glScalef(OUTER_GLASS_THICKNESS, OUTER_GLASS_THICKNESS, OUTER_GLASS_THICKNESS * 2);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }

    // Reset material defaults
    GLfloat defaultAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat defaultDiffuse[]  = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat defaultSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  defaultAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  defaultDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, defaultSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50);

    glPopMatrix();
}

// Shadow
void drawCoolerShadow() {
    glPushMatrix();

    // Position shadow on the ground under the cooler
    glTranslatef(0.0f, -1.5f + SHADOW_OFFSET, coolerPosZ);

    // Disable lighting so color is not affected by lights
    glDisable(GL_LIGHTING);

    // Enable transparency
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    // Draw multiple layers for soft square shadow
    for (int layer = 0; layer < 3; layer++) {
        float scale = 1.0f + layer * 0.15f;
        float alpha = SHADOW_ALPHA * (1.0f - layer * 0.25f);

        glColor4f(0.0f, 0.0f, 0.0f, alpha);

        glBegin(GL_QUADS);
            glVertex3f(-1.4f * scale, 0.0f, -1.0f * scale);
            glVertex3f( 1.4f * scale, 0.0f, -1.0f * scale);
            glVertex3f( 1.4f * scale,  0.0f,  1.0f * scale);
            glVertex3f(-1.4f * scale,  0.0f,  1.0f * scale);
        glEnd();
    }

    // Restore state
    glDisable(GL_BLEND);
    glEnable(GL_LIGHTING);

    glPopMatrix();
}


// Door
void drawDoor() {
    glPushMatrix();

    // Hinge at front edge (z=1)
    glTranslatef(0.0f, 0.0f, 1.0f);
    glRotatef(doorAngle, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, 0.0f, -1.0f);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLfloat doorAmbient[]  = {0.2f, 0.2f, 0.3f, 0.7f};
    GLfloat doorDiffuse[]  = {0.2f, 0.2f, 0.8f, 0.7f};
    GLfloat doorSpecular[] = {0.3f, 0.3f, 0.9f, 0.7f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  doorAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  doorDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, doorSpecular);

    glBegin(GL_QUADS);
    glColor4f(0.2f, 0.2f, 1.0f, 0.7f); glNormal3f(-1, 0, 0);
    glVertex3f(-1, -1, -1); glVertex3f(-1, -1,  1);
    glVertex3f(-1,  1,  1); glVertex3f(-1,  1, -1);
    glEnd();

    glDisable(GL_BLEND);

    // Door frame (blue opaque)
    GLfloat frameAmbient[]  = {0.1f, 0.1f, 0.25f, 1.0f};
    GLfloat frameDiffuse[]  = {0.1f, 0.1f, 0.8f, 1.0f};
    GLfloat frameSpecular[] = {0.2f, 0.2f, 0.9f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  frameAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  frameDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, frameSpecular);

    glColor3f(0.1f, 0.1f, 0.8f);
    glBegin(GL_QUADS);
    // Front edge
    glNormal3f(0, 0, 1);
    glVertex3f(-1.05f, -1,  1);
    glVertex3f(-0.95f, -1,  1);
    glVertex3f(-0.95f,  1,  1);
    glVertex3f(-1.05f,  1,  1);

    // Back edge
    glNormal3f(0, 0, -1);
    glVertex3f(-1.05f,  1, -1);
    glVertex3f(-0.95f,  1, -1);
    glVertex3f(-0.95f, -1, -1);
    glVertex3f(-1.05f, -1, -1);

    // Top edge
    glNormal3f(0, 1, 0);
    glVertex3f(-1.05f, 1, -1);
    glVertex3f(-0.95f, 1, -1);
    glVertex3f(-0.95f, 1,  1);
    glVertex3f(-1.05f, 1,  1);

    // Bottom edge
    glNormal3f(0, -1, 0);
    glVertex3f(-1.05f, -1,  1);
    glVertex3f(-0.95f, -1,  1);
    glVertex3f(-0.95f, -1, -1);
    glVertex3f(-1.05f, -1, -1);
    glEnd();

    // Hinges
    glColor3f(0.4f, 0.4f, 0.4f);
    for (float y = -0.8f; y <= 0.8f; y += 0.4f) {
        glPushMatrix();
        glTranslatef(-1.0f, y, 0.0f);
        glScalef(0.05f, 0.05f, 0.1f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    // Door handle
    glPushMatrix();
    glTranslatef(-1.1f, 0.0f, 0.0f);
    glColor3f(0.8f, 0.8f, 0.8f);
    glScalef(0.05f, 0.2f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Reset material
    GLfloat defaultAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat defaultDiffuse[]  = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat defaultSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  defaultAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  defaultDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, defaultSpecular);

    glPopMatrix();
}

// Ejectable handle (same as your original, but no extra coolerPosZ translations)
void drawEjectableHandle() {
    glPushMatrix();

    glTranslatef(0.0f, 0.8f, -1.05f);
    glTranslatef(0.0f, 0.0f, -handlePosition * HANDLE_EJECT_DISTANCE);

    GLfloat handleAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat handleDiffuse[]  = {0.7f, 0.7f, 0.7f, 1.0f};
    GLfloat handleSpecular[] = {0.9f, 0.9f, 0.9f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  handleAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  handleDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, handleSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 100.0f);

    glColor3f(0.8f, 0.8f, 0.8f);

    glPushMatrix();
    glRotatef(90, 1, 0, 0);

    GLUquadric *quad = gluNewQuadric();
    glTranslatef(0, 0.1f, 0);
    gluCylinder(quad, 0.04, 0.04, 0.25, 10, 10);

    glPushMatrix();
    glRotatef(180, 0, 1, 0);
    gluDisk(quad, 0, 0.04, 10, 1);
    glPopMatrix();

    glTranslatef(0, 0, 0.25f);
    gluDisk(quad, 0, 0.04, 10, 1);

    glPopMatrix();

    glColor3f(0.6f, 0.6f, 0.6f);
    for (int i = 0; i < 5; i++) {
        glPushMatrix();
        glTranslatef(0.0f, 0.1f - i * 0.05f, -0.02f);
        glScalef(0.04f, 0.02f, 0.01f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.15f);
    glScalef(0.05f, 0.05f, 0.3f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.08f, 0.05f, -0.18f);
    if (handlePosition > 0.8f) glColor3f(0.0f, 1.0f, 0.0f);
    else if (handlePosition > 0.3f) glColor3f(1.0f, 1.0f, 0.0f);
    else glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.015, 8, 8);
    glPopMatrix();

    gluDeleteQuadric(quad);

    GLfloat defaultAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat defaultDiffuse[]  = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat defaultSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  defaultAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  defaultDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, defaultSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50);

    glPopMatrix();
}

// Sliding water tap (same behavior)
void drawSlidingWaterTap() {
    glPushMatrix();

    glTranslatef(0.7f, -0.3f, 1.0f);

    // Tap housing
    glColor3f(0.6f, 0.6f, 0.6f);
    glPushMatrix();
    glScalef(0.15f, 0.15f, 0.1f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Sliding track
    glColor3f(0.4f, 0.4f, 0.4f);
    glPushMatrix();
    glTranslatef(0, 0, 0.05f);
    glScalef(0.2f, 0.05f, 0.02f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Sliding mechanism
    glPushMatrix();
    glTranslatef(0, 0, tapPosition * TAP_EXTEND_DISTANCE);

    glColor3f(0.7f, 0.7f, 0.7f);
    glPushMatrix();
    glTranslatef(0, 0, 0.1f);
    glScalef(0.1f, 0.1f, 0.2f);
    glutSolidCube(1.0f);
    glPopMatrix();

    if (tapPosition > 0.5f) {
        glPushMatrix();
        glTranslatef(0, 0, 0.2f);

        glColor3f(0.6f, 0.6f, 0.6f);
        glPushMatrix();
        glScalef(0.06f, 0.06f, 0.08f);
        glutSolidCube(1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(0, 0, 0.04f);
        glRotatef(pourAngle, 1, 0, 0);

        glColor3f(0.5f, 0.5f, 0.5f);
        GLUquadric *quad = gluNewQuadric();
        gluCylinder(quad, 0.02, 0.02, 0.15, 10, 10);

        glTranslatef(0, 0, 0.15f);
        gluCylinder(quad, 0.02, 0.01, 0.05, 10, 10);

        if (waterPouring && tapPosition > 0.8f) {
            glColor4f(0.2f, 0.5f, 0.9f, 0.8f);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

            glPushMatrix();
            glTranslatef(0, 0, 0.05f);
            gluCylinder(quad, 0.01, 0.01, 0.25, 10, 10);

            glPushMatrix();
            glTranslatef(0, -0.12f, 0.12f);
            gluCylinder(quad, 0.008, 0.008, 0.2, 8, 8);
            glPopMatrix();

            glPushMatrix();
            glTranslatef(0, -0.3f, 0.25f);
            glRotatef(90, 1, 0, 0);
            gluDisk(quad, 0, 0.06, 10, 1);
            glPopMatrix();

            glPopMatrix();
            glDisable(GL_BLEND);
        }

        gluDeleteQuadric(quad);
        glPopMatrix();
        glPopMatrix();
    }

    // Tap button
    glPushMatrix();
    glTranslatef(0, 0.1f, 0.1f);
    if (waterPouring) glColor3f(0.0f, 0.8f, 0.0f);
    else glColor3f(0.8f, 0.2f, 0.2f);
    glScalef(0.04f, 0.06f, 0.04f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPopMatrix();

    // Status indicator
    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
    glTranslatef(0.12f, 0, 0.05f);
    glScalef(0.02f, 0.08f, 0.02f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glPushMatrix();
    glTranslatef(0.12f, 0.03f, 0.05f);
    if (tapPosition > 0.8f) glColor3f(0.0f, 1.0f, 0.0f);
    else if (tapPosition > 0.3f) glColor3f(1.0f, 1.0f, 0.0f);
    else glColor3f(1.0f, 0.0f, 0.0f);
    glutSolidSphere(0.01, 8, 8);
    glPopMatrix();

    glPopMatrix();
}

// Water compartment
void drawWaterCompartment() {
    glPushMatrix();

    glTranslatef(0.6f, -0.8f, 0.0f);

    glColor4f(0.7f, 0.8f, 1.0f, 0.8f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    glBegin(GL_QUADS);
    // Front
    glNormal3f(0, 0, 1);
    glVertex3f(-0.25f, -0.1f, 0.4f);
    glVertex3f( 0.25f, -0.1f, 0.4f);
    glVertex3f( 0.25f,  0.3f, 0.4f);
    glVertex3f(-0.25f,  0.3f, 0.4f);

    // Back
    glNormal3f(0, 0, -1);
    glVertex3f(-0.25f,  0.3f, 0.0f);
    glVertex3f( 0.25f,  0.3f, 0.0f);
    glVertex3f( 0.25f, -0.1f, 0.0f);
    glVertex3f(-0.25f, -0.1f, 0.0f);

    // Left
    glNormal3f(-1, 0, 0);
    glVertex3f(-0.25f, -0.1f, 0.0f);
    glVertex3f(-0.25f, -0.1f, 0.4f);
    glVertex3f(-0.25f,  0.3f, 0.4f);
    glVertex3f(-0.25f,  0.3f, 0.0f);

    // Right
    glNormal3f(1, 0, 0);
    glVertex3f(0.25f, -0.1f, 0.4f);
    glVertex3f(0.25f, -0.1f, 0.0f);
    glVertex3f(0.25f,  0.3f, 0.0f);
    glVertex3f(0.25f,  0.3f, 0.4f);

    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(-0.25f, -0.1f, 0.0f);
    glVertex3f( 0.25f, -0.1f, 0.0f);
    glVertex3f( 0.25f, -0.1f, 0.4f);
    glVertex3f(-0.25f, -0.1f, 0.4f);
    glEnd();

    glDisable(GL_BLEND);

    // Water inside tank (always full)
    glColor4f(0.2f, 0.5f, 0.9f, 0.6f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    float waterHeight = waterLevel * 0.3f;

    glBegin(GL_QUADS);
    // Water surface
    glNormal3f(0, 1, 0);
    glVertex3f(-0.24f, -0.1f + waterHeight, 0.01f);
    glVertex3f( 0.24f, -0.1f + waterHeight, 0.01f);
    glVertex3f( 0.24f, -0.1f + waterHeight, 0.39f);
    glVertex3f(-0.24f, -0.1f + waterHeight, 0.39f);

    // Water sides
    glNormal3f(0, 0, 1);
    glVertex3f(-0.24f, -0.1f, 0.39f);
    glVertex3f( 0.24f, -0.1f, 0.39f);
    glVertex3f( 0.24f, -0.1f + waterHeight, 0.39f);
    glVertex3f(-0.24f, -0.1f + waterHeight, 0.39f);
    glEnd();

    glDisable(GL_BLEND);

    // Water level indicator
    glColor3f(0.1f, 0.3f, 0.6f);
    glPushMatrix();
    glTranslatef(0.3f, 0.0f, 0.2f);
    glScalef(0.03f, 0.4f, 0.03f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glColor3f(0.0f, 0.0f, 1.0f);
    glPushMatrix();
    glTranslatef(0.3f, -0.1f + waterLevel * 0.3f, 0.2f);
    glutSolidSphere(0.03, 8, 8);
    glPopMatrix();

    glPopMatrix();
}

// Battery
void drawBattery() {
    glPushMatrix();

    glTranslatef(0.0f, -1.15f, 0.0f);

    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
    glScalef(0.6f, 0.15f, 0.4f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glColor3f(0.2f, 0.2f, 0.2f);
    for (int i = -1; i <= 1; i += 2) {
        glPushMatrix();
        glTranslatef(i * 0.15f, 0.0f, 0.0f);
        GLUquadric *quad = gluNewQuadric();
        gluCylinder(quad, 0.08, 0.08, 0.3, 10, 10);

        glPushMatrix();
        glRotatef(180, 0, 1, 0);
        gluDisk(quad, 0, 0.08, 10, 1);
        glPopMatrix();

        glTranslatef(0, 0, 0.3f);
        gluDisk(quad, 0, 0.08, 10, 1);
        gluDeleteQuadric(quad);
        glPopMatrix();
    }

    glColor3f(0.8f, 0.8f, 0.0f);
    glPushMatrix();
    glTranslatef(0.0f, 0.1f, 0.15f);
    glScalef(0.1f, 0.05f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Indicator lights
    glPushMatrix();
    glTranslatef(0.0f, 0.08f, -0.15f);

    // Green power indicator (device on/off)
    if (deviceOn) glColor3f(0.0f, 1.0f, 0.0f);
    else glColor3f(0.3f, 0.3f, 0.3f);
    glutSolidSphere(0.02, 8, 8);

    // Orange charging pulse
    glPushMatrix();
    glTranslatef(0.05f, 0.0f, 0.0f);
    if (deviceOn && isCharging && chargingEnabled) {
        glColor4f(1.0f, 0.5f, 0.0f, chargingLightIntensity);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glutSolidSphere(0.02, 8, 8);
        glDisable(GL_BLEND);
    } else {
        glColor3f(0.3f, 0.15f, 0.0f);
        glutSolidSphere(0.02, 8, 8);
    }
    glPopMatrix();

    glPopMatrix();
    glPopMatrix();
}

// Charging port with DEVICE ON/OFF LED added

void drawChargingPort() {
    glPushMatrix();

    glTranslatef(0.0f, -0.7f, -1.05f);

    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glScalef(0.3f, 0.15f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    glColor3f(0.3f, 0.3f, 0.3f);
    glPushMatrix();
    glTranslatef(0, 0, -0.01f);
    glScalef(0.12f, 0.06f, 0.03f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // LEDs: left = charging enabled, center = device power, right = charging status
    
    glPushMatrix();

    // Left light: charging system
    glPushMatrix();
    glTranslatef(-0.1f, 0.0f, -0.01f);
    if (deviceOn && chargingEnabled) glColor3f(0.0f, 1.0f, 0.0f);
    else glColor3f(0.0f, 0.3f, 0.0f);
    glutSolidSphere(0.015, 10, 10);
    glPopMatrix();

    // Center light: DEVICE POWER (ON/OFF)
    glPushMatrix();
    glTranslatef(0.0f, 0.05f, -0.01f);
    if (deviceOn) glColor3f(0.0f, 1.0f, 0.0f);
    else glColor3f(0.6f, 0.0f, 0.0f);
    glutSolidSphere(0.018, 12, 12);
    glPopMatrix();

    // Right light: charging state
    glPushMatrix();
    glTranslatef(0.1f, 0.0f, -0.01f);
    if (deviceOn && isCharging && chargingEnabled) {
        glColor4f(1.0f, 0.8f, 0.0f, chargingLightIntensity);
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glutSolidSphere(0.015, 10, 10);
        glDisable(GL_BLEND);
    } else if (deviceOn && chargingEnabled) {
        glColor3f(0.5f, 0.5f, 0.0f);
        glutSolidSphere(0.015, 10, 10);
    } else {
        glColor3f(0.3f, 0.3f, 0.0f);
        glutSolidSphere(0.015, 10, 10);
    }
    glPopMatrix();

    glPopMatrix();
    glPopMatrix();
}

// FULL interior
void drawFridgeInterior() {
    glEnable(GL_LIGHT1);

    glPushMatrix();

    // Set wireframe properties for better visibility
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glLineWidth(1.5f);

    glColor4f(0.9f, 0.9f, 1.0f, 0.8f);

    // Back wall
    glBegin(GL_QUADS);
    glVertex3f(-0.9f, -0.9f, -0.9f);
    glVertex3f( 0.9f, -0.9f, -0.9f);
    glVertex3f( 0.9f,  0.9f, -0.9f);
    glVertex3f(-0.9f,  0.9f, -0.9f);
    glEnd();

    // Right wall
    glBegin(GL_QUADS);
    glVertex3f(0.9f, -0.9f,  0.9f);
    glVertex3f(0.9f, -0.9f, -0.9f);
    glVertex3f(0.9f,  0.9f, -0.9f);
    glVertex3f(0.9f,  0.9f,  0.9f);
    glEnd();

    // Floor
    glBegin(GL_QUADS);
    glVertex3f(-0.9f, -0.9f, -0.9f);
    glVertex3f( 0.9f, -0.9f, -0.9f);
    glVertex3f( 0.9f, -0.9f,  0.9f);
    glVertex3f(-0.9f, -0.9f,  0.9f);
    glEnd();

    // ===== GLASS SHELVES =====
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);

    GLfloat glassAmbient[]  = {0.1f, 0.1f, 0.1f, 0.6f};
    GLfloat glassDiffuse[]  = {0.9f, 0.85f, 0.8f, 0.6f};
    GLfloat glassSpecular[] = {1.0f, 0.95f, 0.9f, 0.6f};
    GLfloat glassShininess  = 120.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT,  glassAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  glassDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, glassSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, glassShininess);

    // Shelf 1 - shifted up by 0.2 units (from -0.6 to -0.4)
    glColor4f(0.9f, 0.85f, 0.8f, 0.4f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glBegin(GL_QUADS);
    // Top surface
    glNormal3f(0, 1, 0);
    glVertex3f(-0.85f, -0.4f, -0.85f);
    glVertex3f( 0.85f, -0.4f, -0.85f);
    glVertex3f( 0.85f, -0.4f,  0.85f);
    glVertex3f(-0.85f, -0.4f,  0.85f);

    // Bottom surface
    glNormal3f(0, -1, 0);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, -0.4f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, -0.4f - SHELF_THICKNESS, -0.85f);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS, -0.85f);

    // Edge - front
    glNormal3f(0, 0, 1);
    glVertex3f(-0.85f, -0.4f, 0.85f);
    glVertex3f( 0.85f, -0.4f, 0.85f);
    glVertex3f( 0.85f, -0.4f - SHELF_THICKNESS, 0.85f);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS, 0.85f);

    // Edge - back
    glNormal3f(0, 0, -1);
    glVertex3f( 0.85f, -0.4f, -0.85f);
    glVertex3f(-0.85f, -0.4f, -0.85f);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS, -0.85f);
    glVertex3f( 0.85f, -0.4f - SHELF_THICKNESS, -0.85f);

    // Edge - left
    glNormal3f(-1, 0, 0);
    glVertex3f(-0.85f, -0.4f, -0.85f);
    glVertex3f(-0.85f, -0.4f,  0.85f);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS,  0.85f);
    glVertex3f(-0.85f, -0.4f - SHELF_THICKNESS, -0.85f);

    // Edge - right
    glNormal3f(1, 0, 0);
    glVertex3f(0.85f, -0.4f,  0.85f);
    glVertex3f(0.85f, -0.4f, -0.85f);
    glVertex3f(0.85f, -0.4f - SHELF_THICKNESS, -0.85f);
    glVertex3f(0.85f, -0.4f - SHELF_THICKNESS,  0.85f);
    glEnd();

    // Shelf supports (metallic) - shifted up by 0.2 units (from -0.75 to -0.55)
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glColor4f(0.8f, 0.75f, 0.7f, 1.0f);
    GLfloat metalAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat metalDiffuse[]  = {0.7f, 0.65f, 0.6f, 1.0f};
    GLfloat metalSpecular[] = {0.8f, 0.75f, 0.7f, 1.0f};
    GLfloat metalShininess  = 80.0f;

    glMaterialfv(GL_FRONT, GL_AMBIENT,  metalAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  metalDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, metalSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, metalShininess);

    for (float x = -0.8f; x <= 0.8f; x += 0.4f) {
        glPushMatrix();
        glTranslatef(x, -0.55f, 0.8f);
        glScalef(0.03f, 0.15f, 0.03f);
        glutSolidCube(1.0f);
        glPopMatrix();

        glPushMatrix();
        glTranslatef(x, -0.55f, -0.8f);
        glScalef(0.03f, 0.15f, 0.03f);
        glutSolidCube(1.0f);
        glPopMatrix();
    }

    
    glMaterialfv(GL_FRONT, GL_AMBIENT,  glassAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  glassDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, glassSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, glassShininess);

    glColor4f(0.9f, 0.85f, 0.8f, 0.4f);
    glBegin(GL_QUADS);
    // Top
    glNormal3f(0, 1, 0);
    glVertex3f(-0.85f, 0.0f, -0.85f);
    glVertex3f( 0.85f, 0.0f, -0.85f);
    glVertex3f( 0.85f, 0.0f,  0.85f);
    glVertex3f(-0.85f, 0.0f,  0.85f);

    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(-0.85f, 0.0f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, 0.0f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, 0.0f - SHELF_THICKNESS, -0.85f);
    glVertex3f(-0.85f, 0.0f - SHELF_THICKNESS, -0.85f);

    // Front edge
    glNormal3f(0, 0, 1);
    glVertex3f(-0.85f, 0.0f, 0.85f);
    glVertex3f( 0.85f, 0.0f, 0.85f);
    glVertex3f( 0.85f, 0.0f - SHELF_THICKNESS, 0.85f);
    glVertex3f(-0.85f, 0.0f - SHELF_THICKNESS, 0.85f);

    // Back edge
    glNormal3f(0, 0, -1);
    glVertex3f( 0.85f, 0.0f, -0.85f);
    glVertex3f(-0.85f, 0.0f, -0.85f);
    glVertex3f(-0.85f, 0.0f - SHELF_THICKNESS, -0.85f);
    glVertex3f( 0.85f, 0.0f - SHELF_THICKNESS, -0.85f);
    glEnd();

    // Shelf 3 - shifted up by 0.2 units (from 0.2 to 0.4)
    glColor4f(0.9f, 0.85f, 0.8f, 0.4f);
    glBegin(GL_QUADS);
    // Top
    glNormal3f(0, 1, 0);
    glVertex3f(-0.85f, 0.4f, -0.85f);
    glVertex3f( 0.85f, 0.4f, -0.85f);
    glVertex3f( 0.85f, 0.4f,  0.85f);
    glVertex3f(-0.85f, 0.4f,  0.85f);

    // Bottom
    glNormal3f(0, -1, 0);
    glVertex3f(-0.85f, 0.4f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, 0.4f - SHELF_THICKNESS,  0.85f);
    glVertex3f( 0.85f, 0.4f - SHELF_THICKNESS, -0.85f);
    glVertex3f(-0.85f, 0.4f - SHELF_THICKNESS, -0.85f);

    // Front edge
    glNormal3f(0, 0, 1);
    glVertex3f(-0.85f, 0.4f, 0.85f);
    glVertex3f( 0.85f, 0.4f, 0.85f);
    glVertex3f( 0.85f, 0.4f - SHELF_THICKNESS, 0.85f);
    glVertex3f(-0.85f, 0.4f - SHELF_THICKNESS, 0.85f);

    // Back edge
    glNormal3f(0, 0, -1);
    glVertex3f( 0.85f, 0.4f, -0.85f);
    glVertex3f(-0.85f, 0.4f, -0.85f);
    glVertex3f(-0.85f, 0.4f - SHELF_THICKNESS, -0.85f);
    glVertex3f( 0.85f, 0.4f - SHELF_THICKNESS, -0.85f);
    glEnd();

    // Door shelves (only when open)
    if (doorOpen) {
        glColor4f(0.8f, 0.75f, 0.7f, 0.6f);
        for (float y = -0.7f; y <= 0.5f; y += 0.4f) {
            glPushMatrix();
            glTranslatef(-1.2f, y, 0.0f);
            glScalef(SHELF_THICKNESS, 0.1f, 0.6f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }

    glDisable(GL_BLEND);

    // Reset material
    GLfloat defaultAmbient[]  = {0.2f, 0.2f, 0.2f, 1.0f};
    GLfloat defaultDiffuse[]  = {0.8f, 0.8f, 0.8f, 1.0f};
    GLfloat defaultSpecular[] = {0.5f, 0.5f, 0.5f, 1.0f};
    glMaterialfv(GL_FRONT, GL_AMBIENT,  defaultAmbient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE,  defaultDiffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, defaultSpecular);
    glMaterialf(GL_FRONT, GL_SHININESS, 50);

    // Cooling vents
    glColor3f(0.3f, 0.3f, 0.3f);
    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    glPushMatrix();
    glTranslatef(0.0f, 0.5f, -0.88f);
    glScalef(0.6f, 0.2f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Control panel
    glColor3f(0.15f, 0.15f, 0.15f);
    glPushMatrix();
    glTranslatef(0.0f, 0.7f, 0.88f);
    glScalef(0.3f, 0.1f, 0.05f);
    glutSolidCube(1.0f);
    glPopMatrix();

    // Back to wireframe walls
    glPolygonMode(GL_FRONT_AND_BACK, GL_LINE);
    glLineWidth(1.5f);

    glDisable(GL_LIGHT1);
    glPopMatrix();
}

// Platform
void drawPlatform() {
    glPushMatrix();
    glTranslatef(0.0f, -1.5f, 0.0f);

    glBegin(GL_QUADS);
    glColor3f(0.7f, 0.85f, 1.0f);
    glNormal3f(0, 1, 0);
    glVertex3f(-PLATFORM_SIZE, 0.0f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, 0.0f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, 0.0f,  PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE, 0.0f,  PLATFORM_SIZE);
    glEnd();

    glColor3f(0.5f, 0.7f, 0.9f);
    glLineWidth(1.0f);
    glBegin(GL_LINES);

    for (float z = -PLATFORM_SIZE; z <= PLATFORM_SIZE; z += GRID_SIZE) {
        glVertex3f(-PLATFORM_SIZE, 0.001f, z);
        glVertex3f( PLATFORM_SIZE, 0.001f, z);
    }
    for (float x = -PLATFORM_SIZE; x <= PLATFORM_SIZE; x += GRID_SIZE) {
        glVertex3f(x, 0.001f, -PLATFORM_SIZE);
        glVertex3f(x, 0.001f,  PLATFORM_SIZE);
    }
    glEnd();

    glColor3f(0.4f, 0.6f, 0.8f);
    glLineWidth(3.0f);
    glBegin(GL_LINE_LOOP);
    glVertex3f(-PLATFORM_SIZE, 0.002f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, 0.002f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, 0.002f,  PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE, 0.002f,  PLATFORM_SIZE);
    glEnd();

    glColor3f(0.6f, 0.75f, 0.9f);
    glBegin(GL_QUADS);
    // Front edge
    glNormal3f(0, 0, 1);
    glVertex3f(-PLATFORM_SIZE, -0.1f, PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, -0.1f, PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE,  0.0f, PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE,  0.0f, PLATFORM_SIZE);

    // Back edge
    glNormal3f(0, 0, -1);
    glVertex3f(-PLATFORM_SIZE,  0.0f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE,  0.0f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, -0.1f, -PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE, -0.1f, -PLATFORM_SIZE);

    // Left edge
    glNormal3f(-1, 0, 0);
    glVertex3f(-PLATFORM_SIZE,  0.0f, -PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE,  0.0f,  PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE, -0.1f,  PLATFORM_SIZE);
    glVertex3f(-PLATFORM_SIZE, -0.1f, -PLATFORM_SIZE);

    // Right edge
    glNormal3f(1, 0, 0);
    glVertex3f( PLATFORM_SIZE, -0.1f, -PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE, -0.1f,  PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE,  0.0f,  PLATFORM_SIZE);
    glVertex3f( PLATFORM_SIZE,  0.0f, -PLATFORM_SIZE);
    glEnd();

    glColor3f(0.5f, 0.7f, 0.9f);
    for (int i = -1; i <= 1; i += 2) {
        for (int j = -1; j <= 1; j += 2) {
            glPushMatrix();
            glTranslatef(i * PLATFORM_SIZE * 0.9f, 0.5f, j * PLATFORM_SIZE * 0.9f);
            glScalef(0.2f, 1.0f, 0.2f);
            glutSolidCube(1.0f);
            glPopMatrix();
        }
    }

    glPopMatrix();
}

// Walls
void drawRoomWalls() {
    float wallDistance = PLATFORM_SIZE * 0.8f;
    float wallHeight = 8.0f;

    glColor3f(0.8f, 0.9f, 1.0f);

    // Back
    glBegin(GL_QUADS);
    glNormal3f(0, 0, 1);
    glVertex3f(-wallDistance, -1.5f, -wallDistance);
    glVertex3f( wallDistance, -1.5f, -wallDistance);
    glVertex3f( wallDistance,  wallHeight, -wallDistance);
    glVertex3f(-wallDistance,  wallHeight, -wallDistance);
    glEnd();

    // Left
    glBegin(GL_QUADS);
    glNormal3f(1, 0, 0);
    glVertex3f(-wallDistance, -1.5f, -wallDistance);
    glVertex3f(-wallDistance, -1.5f,  wallDistance);
    glVertex3f(-wallDistance,  wallHeight,  wallDistance);
    glVertex3f(-wallDistance,  wallHeight, -wallDistance);
    glEnd();

    // Right
    glBegin(GL_QUADS);
    glNormal3f(-1, 0, 0);
    glVertex3f( wallDistance, -1.5f,  wallDistance);
    glVertex3f( wallDistance, -1.5f, -wallDistance);
    glVertex3f( wallDistance,  wallHeight, -wallDistance);
    glVertex3f( wallDistance,  wallHeight,  wallDistance);
    glEnd();
}

// Wheels
void drawWheel(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z);

    // Rotate so wheel axis is left-right
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);

    glColor3f(0.2f, 0.2f, 0.2f);
    GLUquadric *quad = gluNewQuadric();

    // Rim
    gluDisk(quad, 0.12, 0.15, 24, 1);

    // Hub
    glColor3f(0.4f, 0.4f, 0.4f);
    gluDisk(quad, 0, 0.05, 16, 1);

    // Spokes
    glColor3f(0.3f, 0.3f, 0.3f);
    for (int i = 0; i < 6; i++) {
        float a = 2.0f * M_PI * i / 6.0f;
        glBegin(GL_LINES);
        glVertex3f(0.05f * cos(a), 0.05f * sin(a), 0.001f);
        glVertex3f(0.14f * cos(a), 0.14f * sin(a), 0.001f);
        glEnd();
    }

    // Thickness
    glColor3f(0.2f, 0.2f, 0.2f);
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, -0.025f);
    gluCylinder(quad, 0.15, 0.15, 0.05, 24, 1);
    glPopMatrix();

    gluDeleteQuadric(quad);
    glPopMatrix();
}

// Unified cooler draw (keeps all parts aligned + wheels stable)
void drawCooler() {
    // Shadow uses world Z, so draw outside local transform
    drawCoolerShadow();

    glPushMatrix();
    glTranslatef(0.0f, 0.0f, coolerPosZ);

    drawCubeExterior();
    drawDoor();
    drawEjectableHandle();
    drawSlidingWaterTap();
    drawWaterCompartment();
    drawBattery();
    drawChargingPort();
    drawFridgeInterior();

    // Wheels (locked to cooler)
    drawWheel(-0.8f, -1.15f,  0.8f);
    drawWheel( 0.8f, -1.15f,  0.8f);
    drawWheel(-0.8f, -1.15f, -0.8f);
    drawWheel( 0.8f, -1.15f, -0.8f);

    glPopMatrix();
}

// UI text rendering
void renderBitmapString(float x, float y, void *font, const char *string) {
    glRasterPos2f(x, y);
    for (const char* c = string; *c != '\0'; c++) {
        glutBitmapCharacter(font, *c);
    }
}

// Display
void display() {
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glLoadIdentity();

    gluLookAt(0.0f, 3.0f, zoomLevel,
              0.0f, 0.0f, 0.0f,
              0.0f, 1.0f, 0.0f);

    glRotatef(rotX, 1.0f, 0.0f, 0.0f);
    glRotatef(rotY, 0.0f, 1.0f, 0.0f);

    drawRoomWalls();
    drawPlatform();

    // Cooler (all parts + wheels)
    drawCooler();

    // ===== UI overlay =====
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluOrtho2D(0, 100, 0, 100);

    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glDisable(GL_LIGHTING);

    // Panel bg
    glColor4f(0.0f, 0.0f, 0.0f, 0.7f);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glBegin(GL_QUADS);
    glVertex2f(2, 2);
    glVertex2f(98, 2);
    glVertex2f(98, 28);
    glVertex2f(2, 28);
    glEnd();
    glDisable(GL_BLEND);

    glColor3f(1.0f, 1.0f, 1.0f);

    // Controls
    renderBitmapString(5, 24, GLUT_BITMAP_HELVETICA_12, "CONTROLS:");
    renderBitmapString(5, 22, GLUT_BITMAP_HELVETICA_12, "D: Toggle Door");
    renderBitmapString(5, 20, GLUT_BITMAP_HELVETICA_12, "T: Extend/Retract Tap");
    renderBitmapString(5, 18, GLUT_BITMAP_HELVETICA_12, "P: Pour Water");
    renderBitmapString(5, 16, GLUT_BITMAP_HELVETICA_12, "H: Eject Handle");

    renderBitmapString(35, 22, GLUT_BITMAP_HELVETICA_12, "O: Toggle Device Power");
    renderBitmapString(35, 20, GLUT_BITMAP_HELVETICA_12, "C: Toggle Charging");
    renderBitmapString(35, 18, GLUT_BITMAP_HELVETICA_12, "R: Toggle Auto-Rotation");
    renderBitmapString(35, 16, GLUT_BITMAP_HELVETICA_12, "Up/Down: Move Cooler");
    renderBitmapString(35, 14, GLUT_BITMAP_HELVETICA_12, "+/-: Zoom In/Out");

    // Status
    renderBitmapString(70, 24, GLUT_BITMAP_HELVETICA_12, "STATUS:");
    string doorStatus   = doorOpen ? "OPEN" : "CLOSED";
    string tapStatus    = tapPosition > 0.5f ? "EXTENDED" : "RETRACTED";
    string waterStatus  = waterPouring ? "POURING" : "IDLE";
    string deviceStatus = deviceOn ? "ON" : "OFF";
    string chargeStatus = (deviceOn && chargingEnabled) ? "ON" : "OFF";

    renderBitmapString(70, 22, GLUT_BITMAP_HELVETICA_12, ("Device: " + deviceStatus).c_str());
    renderBitmapString(70, 20, GLUT_BITMAP_HELVETICA_12, ("Charging: " + chargeStatus).c_str());
    renderBitmapString(70, 18, GLUT_BITMAP_HELVETICA_12, ("Door: " + doorStatus).c_str());
    renderBitmapString(70, 16, GLUT_BITMAP_HELVETICA_12, ("Tap: " + tapStatus).c_str());
    renderBitmapString(70, 14, GLUT_BITMAP_HELVETICA_12, ("Water: " + waterStatus).c_str());

    // Battery bar
    glColor3f(0.0f, 1.0f, 0.0f);
    glBegin(GL_QUADS);
    glVertex2f(70, 10);
    glVertex2f(70 + batteryLevel * 20.0f, 10);
    glVertex2f(70 + batteryLevel * 20.0f, 12);
    glVertex2f(70, 12);
    glEnd();

    glColor3f(1.0f, 1.0f, 1.0f);
    string battText = "Battery: " + to_string((int)(batteryLevel * 100.0f)) + "%";
    renderBitmapString(70, 8, GLUT_BITMAP_HELVETICA_12, battText.c_str());

    renderBitmapString(5, 4, GLUT_BITMAP_HELVETICA_10, "Mouse: Rotate View | Q/ESC: Quit");

    glEnable(GL_LIGHTING);

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);

    glutSwapBuffers();
}

// Update
void update(int value) {
    // Door
    if (fabs(doorAngle - doorTargetAngle) > 0.5f) {
        if (doorAngle < doorTargetAngle) doorAngle += 2.0f;
        else doorAngle -= 2.0f;
    }

    // Tap slide
    if (fabs(tapPosition - tapTargetPosition) > 0.01f) {
        tapPosition += (tapTargetPosition - tapPosition) * 0.1f;
    }

    // Pour
    if (fabs(pourAngle - pourTargetAngle) > 0.5f) {
        if (pourAngle < pourTargetAngle) pourAngle += 2.0f;
        else pourAngle -= 2.0f;
    }

    // Handle
    if (fabs(handlePosition - handleTargetPosition) > 0.01f) {
        handlePosition += (handleTargetPosition - handlePosition) * 0.1f;
    }

    // Charging light pulse (only if device ON and charging enabled)
    if (deviceOn && chargingEnabled) {
        if (chargingLightIncreasing) {
            chargingLightIntensity += 0.02f;
            if (chargingLightIntensity >= 1.0f) {
                chargingLightIntensity = 1.0f;
                chargingLightIncreasing = false;
            }
        } else {
            chargingLightIntensity -= 0.02f;
            if (chargingLightIntensity <= 0.3f) {
                chargingLightIntensity = 0.3f;
                chargingLightIncreasing = true;
            }
        }
    } else {
        chargingLightIntensity = 0.0f;
        chargingLightIncreasing = true;
    }

    // Battery charge
    if (deviceOn && isCharging && chargingEnabled) {
        batteryLevel += 0.001f;
        if (batteryLevel > 1.0f) batteryLevel = 1.0f;
    }

    // Auto rotation
    if (autoRotate) {
        rotY += 0.5f;
        if (rotY > 360.0f) rotY -= 360.0f;
    }

    glutPostRedisplay();
    glutTimerFunc(16, update, 0);
}

// Keyboard
void keyboard(unsigned char key, int x, int y) {
    (void)x; (void)y;

    switch (key) {
        case 'd':
        case 'D':
            doorOpen = !doorOpen;
            doorTargetAngle = doorOpen ? DOOR_OPEN_ANGLE : 0.0f;
            break;

        case 't':
        case 'T':
            tapExtended = !tapExtended;
            tapTargetPosition = tapExtended ? 1.0f : 0.0f;
            break;

        case 'p':
        case 'P':
            if (deviceOn) {
                waterPouring = !waterPouring;
                pourTargetAngle = waterPouring ? POUR_ANGLE : 0.0f;
            }
            break;

        case 'h':
        case 'H':
            handleEjected = !handleEjected;
            handleTargetPosition = handleEjected ? 1.0f : 0.0f;
            break;

        // DEVICE POWER TOGGLE (NEW)
        case 'o':
        case 'O':
            deviceOn = !deviceOn;
            if (!deviceOn) {
                // turn off powered systems
                chargingEnabled = false;
                isCharging = false;
                chargingLightIntensity = 0.0f;
                chargingLightIncreasing = true;
                waterPouring = false;
                pourTargetAngle = 0.0f;
            }
            break;

        // Charging toggle (only if device ON)
        case 'c':
        case 'C':
            if (deviceOn) {
                chargingEnabled = !chargingEnabled;
                isCharging = chargingEnabled; // simple: enabling starts charging
            }
            break;

        case 'r':
        case 'R':
            autoRotate = !autoRotate;
            break;

        case '+':
        case '=':
            zoomLevel += 0.5f;
            if (zoomLevel > MAX_ZOOM) zoomLevel = MAX_ZOOM;
            break;

        case '-':
        case '_':
            zoomLevel -= 0.5f;
            if (zoomLevel < MIN_ZOOM) zoomLevel = MIN_ZOOM;
            break;

        case 'q':
        case 'Q':
        case 27:
            exit(0);
            break;

        default:
            break;
    }

    glutPostRedisplay();
}

// Special keys
void specialKeys(int key, int x, int y) {
    (void)x; (void)y;

    switch (key) {
        case GLUT_KEY_UP:
            coolerPosZ -= COOLER_SPEED;
            if (coolerPosZ < -PLATFORM_SIZE + 2.0f)
                coolerPosZ = -PLATFORM_SIZE + 2.0f;
            break;

        case GLUT_KEY_DOWN:
            coolerPosZ += COOLER_SPEED;
            if (coolerPosZ > PLATFORM_SIZE - 2.0f)
                coolerPosZ = PLATFORM_SIZE - 2.0f;
            break;

        case GLUT_KEY_LEFT:
            rotY -= 5.0f;
            break;

        case GLUT_KEY_RIGHT:
            rotY += 5.0f;
            break;
    }

    glutPostRedisplay();
}

// Mouse
void mouse(int button, int state, int x, int y) {
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {
            mouseDown = true;
            lastMouseX = x;
            lastMouseY = y;
        } else {
            mouseDown = false;
        }
    }
}

// Mouse motion
void mouseMotion(int x, int y) {
    if (mouseDown) {
        rotY += (x - lastMouseX) * 0.5f;
        rotX += (y - lastMouseY) * 0.5f;
        lastMouseX = x;
        lastMouseY = y;
        glutPostRedisplay();
    }
}

// Reshape
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(45.0f, (float)w / (float)h, 0.1f, 100.0f);
    glMatrixMode(GL_MODELVIEW);
}

// Main
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1200, 800);
    glutCreateWindow("Smart Cooler - Julian Masaninga (Updated)");

    glEnable(GL_DEPTH_TEST);
    glClearColor(0.5f, 0.7f, 1.0f, 1.0f);

    setupLighting();

    glutDisplayFunc(display);
    glutReshapeFunc(reshape);
    glutKeyboardFunc(keyboard);
    glutSpecialFunc(specialKeys);
    glutMouseFunc(mouse);
    glutMotionFunc(mouseMotion);
    glutTimerFunc(16, update, 0);

    cout << "=== SMART COOLER CONTROLS ===\n";
    cout << "O: Toggle Device Power (ON/OFF)\n";
    cout << "C: Toggle Charging (only when device ON)\n";
    cout << "D: Toggle Door Open/Close\n";
    cout << "T: Extend/Retract Water Tap\n";
    cout << "P: Start/Stop Pouring Water\n";
    cout << "H: Eject/Retract Handle\n";
    cout << "R: Toggle Auto-Rotation\n";
    cout << "Up/Down Arrows: Move Cooler\n";
    cout << "+/-: Zoom In/Out\n";
    cout << "Mouse Drag: Rotate View\n";
    cout << "Q or ESC: Quit\n";
    cout << "=============================\n";

    glutMainLoop();
    return 0;
}
