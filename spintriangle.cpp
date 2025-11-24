#include <GL/glut.h>

float rotationOrigin = 0.0f;
float rotationFixed = 0.0f;
float fixedPointX = 2.0f;
float fixedPointY = 1.0f;

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-5.0, 5.0, -5.0, 5.0);
}

void drawTriangle(float x1, float y1, float x2, float y2, float x3, float y3) {
    glBegin(GL_TRIANGLES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glVertex2f(x3, y3);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    glMatrixMode(GL_MODELVIEW);
    
    glLoadIdentity();
    glColor3f(1.0f, 0.0f, 0.0f);
    glRotatef(rotationOrigin, 0.0f, 0.0f, 1.0f);
    drawTriangle(-1.0f, -1.0f, 1.0f, -1.0f, 0.0f, 1.0f);
    
    glLoadIdentity();
    glColor3f(0.0f, 1.0f, 0.0f);
    glTranslatef(fixedPointX, fixedPointY, 0.0f);
    glRotatef(rotationFixed, 0.0f, 0.0f, 1.0f);
    glTranslatef(-fixedPointX, -fixedPointY, 0.0f);
    drawTriangle(fixedPointX - 1.0f, fixedPointY - 1.0f, 
                fixedPointX + 1.0f, fixedPointY - 1.0f, 
                fixedPointX, fixedPointY + 1.0f);
    
    glLoadIdentity();
    glColor3f(1.0f, 1.0f, 1.0f);
    glPointSize(5.0f);
    glBegin(GL_POINTS);
    glVertex2f(fixedPointX, fixedPointY);
    glEnd();
    
    glutSwapBuffers();
}

void idle() {
    rotationOrigin += 1.0f;
    rotationFixed += 1.5f;
    if (rotationOrigin > 360.0f) rotationOrigin -= 360.0f;
    if (rotationFixed > 360.0f) rotationFixed -= 360.0f;
    glutPostRedisplay();
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 600);
    glutCreateWindow("Rotating Triangles");
    
    init();
    
    glutDisplayFunc(display);
    glutIdleFunc(idle);
    
    glutMainLoop();
    return 0;
}
