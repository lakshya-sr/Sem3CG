#include <iostream>
#include <GL/gl.h>
#include <GL/glut.h>

using namespace std;

const int resolutionx = 683, resolutiony = 374;

void pixel(int x, int y)
{
    float xf = ((float)x)/resolutionx*2.0, yf = ((float)y)/resolutiony*2.0;
    glVertex2f(xf, yf);
}

void circle(int h, int k, int r)
{
    int d = 3 - 2*r;
    int x = 0, y = r;
    do
    {
        pixel(x+h,y+k);
        pixel(-x+h,y+k);
        pixel(y+h,-x+k);
        pixel(-y+h,-x+k);
        pixel(-x+h,-y+k);
        pixel(x+h,-y+k);
        pixel(-y+h,x+k);
        pixel(y+h,x+k);
        if(d < 0) d = d + 4*x + 6;
        else
        {
            d = d + 4*(x-y) + 10;
            y--;
        }
        x++;
    }while(x < y);
}

void line(int x1, int y1, int x2, int y2)
{
    int x=x1, y=y1;
    int d = 
}
void display()
{

    glClearColor(1.0,1.0,1.0,1.0);
    glClear(GL_COLOR_BUFFER_BIT);
    glBegin(GL_POINTS);

        glPointSize(1);
        //for(int i = 20; i < 200; i += 20)
        //{
        //    circle(0,0,i);
        //}
        int r = 50;
        int top = 70;
        int distance = 80;
        glColor3ub(0, 129, 200); circle(-distance,top,r);
        glColor3ub(0, 0, 0); circle(0,top,r);
        glColor3ub(238, 51, 78); circle(distance,top,r);

        glColor3ub(252, 177, 49); circle(distance/2,0,r);
        glColor3ub(0, 166, 81); circle(-distance/2,0,r);

    glEnd();

    glBegin(GL_TRIANGLES);
    glVertex2f(0,0);
    glVertex2f(1,1);
    glVertex2f(1,0);
    glEnd();

    glFlush();
}int main(int argc, char **argv)
{\
    glutInit(&argc, argv);
  r  glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(683,374);
    glutCreateWindow("Triangle");
    glutDisplayFunc(display);
    glutMainLoop();
    return 0;
}
