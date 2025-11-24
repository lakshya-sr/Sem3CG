#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>

using namespace std;

void plot(int x, int y){
    cout << x << "\t" << y << endl;
    glVertex2i(x, y);
}

void bresenham_circle(int xc, int yc, int r) {
    glBegin(GL_POINTS);
    int x = 0;
    int y = r;
    int d = 3 - 2 * r;
    
    while (x <= y) {
        plot(xc + x, yc + y);
        plot(xc - x, yc + y);
        plot(xc + x, yc - y);
        plot(xc - x, yc - y);
        plot(xc + y, yc + x);
        plot(xc - y, yc + x);
        plot(xc + y, yc - x);
        plot(xc - y, yc - x);
        
        if (d < 0) {
            d = d + 4 * x + 6;
        } else {
            d = d + 4 * (x - y) + 10;
            y--;
        }
        x++;
    }
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    bresenham_circle(0,0,100);
    glFlush();
}

int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Bresenham Line");
    glutDisplayFunc(display);
    gluOrtho2D(-250, 250, -250, 250);
    glutMainLoop();

    return 0;
}
