#include <iostream>
#include <GL/glut.h>
#include <string>
using namespace std;

// --- Global Variables ---
float angle = 45.0f; 
int frameCount = 0;  
float fps = 0.0f;    
int previousTime = 0; 

// --- Initialize FPS tracking ---
void initFPS() {
    previousTime = glutGet(GLUT_ELAPSED_TIME);
}

// --- Function to display text ---
void drawText(float x, float y, const char* text) {
    glRasterPos2f(x, y);
    for (const char* c = text; *c != '\0'; c++) {
        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18, *c);
    }
}

// --- Calculate and display FPS in window title ---
void showFPS(const char* baseTitle) {
    frameCount++;
    int currentTime = glutGet(GLUT_ELAPSED_TIME);
    int timeInterval = currentTime - previousTime;

    if (timeInterval > 1000) { 
        fps = frameCount / (timeInterval / 1000.0f);
        previousTime = currentTime;
        frameCount = 0;

        string title = string(baseTitle) + " | FPS: " + to_string((int)fps);
        glutSetWindowTitle(title.c_str());
    }
}

// --- Display Function ---
void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    glLoadIdentity();

    glPushMatrix();
    glRotatef(angle, 0.0f, 0.0f, 1.0f);

    // Draw colorful hexagon
    glBegin(GL_TRIANGLE_FAN);
    glColor3f(1.0, 0.0, 0.0); glVertex2f(0.0f, 0.0f);
    glColor3f(1.0, 0.0, 1.0); glVertex2f(0.5f, 0.0f);
    glColor3f(0.0, 0.0, 1.0); glVertex2f(0.25f, 0.43f);
    glColor3f(0.0, 1.0, 0.0); glVertex2f(-0.25f, 0.43f);
    glColor3f(1.0, 1.0, 0.0); glVertex2f(-0.5f, 0.0f);
    glColor3f(1.0, 0.5f, 0.0); glVertex2f(-0.25f, -0.43f);
    glColor3f(0.0, 1.0, 1.0); glVertex2f(0.25f, -0.43f);
    glColor3f(1.0, 0.0, 1.0); glVertex2f(0.5f, 0.0f);
    glEnd();

    glPopMatrix();

    // Draw white text for visibility on black background
    glColor3f(1.0, 1.0, 1.0);
    drawText(-0.25f, 0.0f, "Brian Joseph Basit");
    drawText(-0.25f, -0.8f, "CS0045 - TN39");

    showFPS("Basit-Lab2");
    glutSwapBuffers();
}

// --- Rotation Update Function ---
void update(int value) {
    angle += 0.1f; // Rotation speed
    if (angle > 360) angle -= 360;

    glutPostRedisplay();
    glutTimerFunc(16, update, 0); 
}

// --- Main Function ---
int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(500, 500);
    glutCreateWindow("Basit-Lab2 | FPS: 0");

    // Black background
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    initFPS();
    glutDisplayFunc(display);
    glutTimerFunc(0, update, 0);

    glutMainLoop();
    return 0;
}
