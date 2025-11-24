#include <GL/glut.h>

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POLYGON);
    glVertex2f(-0.5, 0); // Random polygon
    glVertex2f(-0.4, 0.5);
    glVertex2f(0.5, 0.4);
    glVertex2f(0.5, -0.4);
    glVertex2f(-0.5, -0.4);
    glEnd();
    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Polygon");
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
