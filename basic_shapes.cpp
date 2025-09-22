#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>
#include <cmath>

using namespace std;

const int resolution_x = 500, resolution_y = 500;

enum Direction{
    UP,
    DOWN,
    LEFT,
    RIGHT
};

void triangle(float x1, float y1, float x2, float y2, float x3, float y3){
    glBegin(GL_POLYGON);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
        glVertex2f(x3, y3);
    glEnd();
}

void rectangle(float x, float y, float w, float h){
    glBegin(GL_POLYGON);
        glVertex2f(x, y);
        glVertex2f(x+w, y);
        glVertex2f(x+w, y+h);
        glVertex2f(x, y+h);
    glEnd();
}

void line(float x1, float y1, float x2, float y2){
    glBegin(GL_LINES);
        glVertex2f(x1, y1);
        glVertex2f(x2, y2);
    glEnd();
}

void arrow_triangle(float x, float y, float h, Direction dir){
    float w = h;
    switch(dir){
        case UP:
            triangle(x-w, y, x, y+h, x+w, y);
            break;
        case DOWN:
            triangle(x-w, y, x, y-h, x+w, y);
            break;
        case LEFT:
            triangle(x, y-w, x-h, y, x, y+w);
            break;
        case RIGHT:
            triangle(x, y-w, x+h, y, x, y+w);
            break;
    }
}

void arrow(float x, float y, float w, float h, Direction dir){
    switch(dir){
        case UP:
            rectangle(x-w/2, y, w, h);
            arrow_triangle(x, y+h, w, UP);
            break;
        case DOWN:
            rectangle(x-w/2, y, w, -h);
            arrow_triangle(x, y-h, w, DOWN);
            break;
        case LEFT:
            rectangle(x, y-w/2, -h, w);
            arrow_triangle(x-h, y, w, LEFT);
            break;
        case RIGHT:
            rectangle(x, y-w/2, h, w);
            arrow_triangle(x+h, y, w, RIGHT);
            break;
    }
}

void axes(){
    line(-1,0,1,0);
    line(0,1,0,-1);
}

void regular_polygon(float x_c, float y_c, float r, int sides){
    float x = 0, y = r, x_, y_;
    float cos_theta = cos(2*M_PI/sides), sin_theta = sin(2*M_PI/sides);

    glBegin(GL_POLYGON);
    glVertex2f(x_c+x, y_c+y);
    for(int i = 0; i < sides-1; i++){
        x_ = x*cos_theta - y*sin_theta;
        y_ = x*sin_theta + y*cos_theta;
        x = x_;
        y = y_;
        glVertex2f(x_c+x, y_c+y);
        //cout << i << " " <<  x << " " << y << endl;
    }
    glEnd();
}

void display(){
    glClearColor(1.0, 1.0, 1.0, 1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0, 0.0, 0.0);
    
    line(0.7,0.3,-0.7,-0.3);
    triangle(-0.5,0,-0.5,0.6,-0.3,0.2);
    rectangle(-0.8,-0.8, 0.5, 0.5);

    axes();

    arrow(0, 0, 0.1, 0.5, RIGHT);
    arrow(0, 0, 0.1, 0.5, LEFT);
    arrow(0, 0, 0.1, 0.5, UP);
    arrow(0, 0, 0.1, 0.5, DOWN);
    
    regular_polygon(0.5, -0.5, 0.5, 7);
    glFlush();
}

int main(int argc, char **argv){
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(resolution_x, resolution_y);
    glutInitWindowPosition(700, 100);
    glutCreateWindow("OpenGL: Basic Shapes");
    glutDisplayFunc(display);
    glutMainLoop();

    return 0;
}
