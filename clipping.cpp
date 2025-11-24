#include <GL/glut.h>
#include <iostream>

using namespace std;

const int INSIDE = 0;
const int LEFT = 1;
const int RIGHT = 2;
const int BOTTOM = 4;
const int TOP = 8;

float xmin = -2.0f, ymin = -2.0f;
float xmax = 2.0f, ymax = 2.0f;

class Point {
public:
    float x, y;
    Point(float x = 0, float y = 0) : x(x), y(y) {}
};

int computeCode(float x, float y) {
    int code = INSIDE;
    if (x < xmin) code |= LEFT;
    else if (x > xmax) code |= RIGHT;
    if (y < ymin) code |= BOTTOM;
    else if (y > ymax) code |= TOP;
    return code;
}

bool cohenSutherlandClip(Point& p1, Point& p2) {
    int code1 = computeCode(p1.x, p1.y);
    int code2 = computeCode(p2.x, p2.y);
    bool accept = false;

    while (true) {
        if (!(code1 | code2)) {
            accept = true;
            break;
        } else if (code1 & code2) {
            break;
        } else {
            int codeOut = code1 ? code1 : code2;
            Point p;
            float x, y;

            if (codeOut & TOP) {
                x = p1.x + (p2.x - p1.x) * (ymax - p1.y) / (p2.y - p1.y);
                y = ymax;
            } else if (codeOut & BOTTOM) {
                x = p1.x + (p2.x - p1.x) * (ymin - p1.y) / (p2.y - p1.y);
                y = ymin;
            } else if (codeOut & RIGHT) {
                y = p1.y + (p2.y - p1.y) * (xmax - p1.x) / (p2.x - p1.x);
                x = xmax;
            } else if (codeOut & LEFT) {
                y = p1.y + (p2.y - p1.y) * (xmin - p1.x) / (p2.x - p1.x);
                x = xmin;
            }

            if (codeOut == code1) {
                p1.x = x;
                p1.y = y;
                code1 = computeCode(p1.x, p1.y);
            } else {
                p2.x = x;
                p2.y = y;
                code2 = computeCode(p2.x, p2.y);
            }
        }
        cout << p1.x << "\t" << p1.y << "\t" << p2.x << "\t" << p2.y << endl;

    }
    return accept;
}

void drawClipWindow() {
    glColor3f(1.0f, 1.0f, 1.0f);
    glBegin(GL_LINE_LOOP);
    glVertex2f(xmin, ymin);
    glVertex2f(xmax, ymin);
    glVertex2f(xmax, ymax);
    glVertex2f(xmin, ymax);
    glEnd();
}

void drawLine(float x1, float y1, float x2, float y2, float r, float g, float b) {
    glColor3f(r, g, b);
    glBegin(GL_LINES);
    glVertex2f(x1, y1);
    glVertex2f(x2, y2);
    glEnd();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    drawClipWindow();
    
    Point p1(-3.0f, -1.0f);
    Point p2(3.0f, 2.0f);
    Point originalP1 = p1;
    Point originalP2 = p2;
    
    drawLine(originalP1.x, originalP1.y, originalP2.x, originalP2.y, 1.0f, 0.0f, 0.0f);
    
    if (cohenSutherlandClip(p1, p2)) {
        drawLine(p1.x, p1.y, p2.x, p2.y, 0.0f, 1.0f, 0.0f);
    }
    
    Point p3(-1.0f, -3.0f);
    Point p4(1.0f, 3.0f);
    Point originalP3 = p3;
    Point originalP4 = p4;
    
    drawLine(originalP3.x, originalP3.y, originalP4.x, originalP4.y, 1.0f, 0.0f, 0.0f);
    
    if (cohenSutherlandClip(p3, p4)) {
        drawLine(p3.x, p3.y, p4.x, p4.y, 0.0f, 1.0f, 0.0f);
    }
    
    glutSwapBuffers();
}

void init() {
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(-4.0, 4.0, -4.0, 4.0);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(800, 800);
    glutCreateWindow("Cohen-Sutherland Line Clipping");
    
    init();
    glutDisplayFunc(display);
    
    glutMainLoop();
    return 0;
}
