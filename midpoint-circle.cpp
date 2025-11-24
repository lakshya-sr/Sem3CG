#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>
#include <cmath>

using namespace std;

void plot(int x, int y){
    cout << x << "\t" << y << endl;
    glVertex2i(x, y);
}

void midpoint_circle(int xc, int yc, int r) {
    glBegin(GL_POINTS);
    int x = 0;
    int y = r;
    int p = 1 - r;
    
    while (x <= y) {
        plot(xc + x, yc + y);
        plot(xc - x, yc + y);
        plot(xc + x, yc - y);
        plot(xc - x, yc - y);
        plot(xc + y, yc + x);
        plot(xc - y, yc + x);
        plot(xc + y, yc - x);
        plot(xc - y, yc - x);
        
        x += 1;
        if (p < 0) {
            p += 2 * x + 1;
        } else {
            y -= 1;
            p += 2 * (x - y) + 1;
        }
    }
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    midpoint_circle(0, 0, 50);
    glFlush();
}

int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Midpoint Circle");
    glutDisplayFunc(display);
    gluOrtho2D(-250, 250, -250, 250);
    glutMainLoop();

    return 0;
}
