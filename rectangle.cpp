#include <GL/glut.h> // It includes GL/gl.h so need to include it separately

void display()
{
    glClear(GL_COLOR_BUFFER_BIT);
    glRectf(0,0,1,1); // Draw a rectangle starting from (0,0) and going to (1,1)
    glFlush(); // This is important to do at end of display
}

int main(int argc, char **argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Rectangle");
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}

