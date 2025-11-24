#include <GL/glut.h>
#include <GL/glu.h>
#include <iostream>
#include <cmath>

using namespace std;

float wheel_x = -200;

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

void draw_bicycle() {
    int wheel_y = 50;
    int wheel_radius = 30;
    
    midpoint_circle(wheel_x, wheel_y, wheel_radius);
    midpoint_circle(wheel_x + 100, wheel_y, wheel_radius);
    
    dda_line(wheel_x, wheel_y, wheel_x + 20, wheel_y + 40);
    dda_line(wheel_x + 20, wheel_y + 40, wheel_x + 80, wheel_y + 40);
    dda_line(wheel_x + 80, wheel_y + 40, wheel_x + 100, wheel_y);
    dda_line(wheel_x + 20, wheel_y + 40, wheel_x + 40, wheel_y);
    dda_line(wheel_x + 60, wheel_y, wheel_x + 80, wheel_y + 40);
    
    dda_line(wheel_x + 40, wheel_y, wheel_x + 60, wheel_y);
}

void display(){
    glClear(GL_COLOR_BUFFER_BIT);
    draw_bicycle();
    glFlush();
}

void update(int value) {
    wheel_x += 2;
    if (wheel_x > 250) {
        wheel_x = -250;
    }
    
    glutPostRedisplay();
    glutTimerFunc(50, update, 0);
}

int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Moving Bicycle");
    glutDisplayFunc(display);
    glutTimerFunc(50, update, 0);
    gluOrtho2D(-250, 250, -250, 250);
    glutMainLoop();

    return 0;
}
