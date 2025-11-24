#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>
#include <cmath>

using namespace std;

void plot(int x, int y){
    cout << x << "\t" << y << endl;
    glVertex2i(x, y);
}

void dda_line(int x1, int y1, int x2, int y2) {
    glBegin(GL_POINTS);
    double dx = x2 - x1;
    double dy = y2 - y1;
    double steps = std::abs(dx) > std::abs(dy) ? std::abs(dx) : std::abs(dy);
    double xIncrement = dx / steps;
    double yIncrement = dy / steps;
    double x = x1;
    double y = y1;
    
    for (int i = 0; i <= steps; i++) {
        plot(round(x), round(y));
        x += xIncrement;
        y += yIncrement;
    }
    glEnd();
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    dda_line(0,0,100, 50);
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
