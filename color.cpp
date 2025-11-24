#include <GL/glut.h>

void display()
{
    glClearColor(1.0, 1.0, 1.0, 1.0); // Set background color
    glClear(GL_COLOR_BUFFER_BIT);

    glColor3f(1, 0, 0); // Set color of next shape to red
    glRectf(0,0,1,1);

    glFlush();
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Colors");
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}

