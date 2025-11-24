#include <GL/glut.h>
#include <vector>
#include <stack>
#include <algorithm>
#include <iostream>
using namespace std;

int WIDTH = 800;
int HEIGHT = 600;

typedef struct pixel{ GLubyte red, green, blue; } pixel;

pixel fillcolor = {0, 0, 0};
pixel boundarycolor = {255, 255, 255};

vector<vector<bool>> filled;

vector<pair<int, int>> polygon = {{100, 100}, {300, 100}, {400, 300}, {200, 400}, {50, 300}};
int currentAlgorithm = 0; // 0: seed, 1: flood, 2: boundary, 3: scanline


void initializeFilledArray() {
    filled.resize(HEIGHT, vector<bool>(WIDTH, false));
}

void drawPixel(int x, int y) {
    glBegin(GL_POINTS);
    glVertex2i(x, y);
    glEnd();
//    cout << x << "\t" << y << endl;
}

void drawPolygon() {
    glColor3f(1.0, 1.0, 1.0);
    glBegin(GL_LINE_LOOP);
    for (int i = 0; i < polygon.size(); i++) {
        glVertex2i(polygon[i].first, polygon[i].second);
    }
    glEnd();
}


bool isInsidePolygon(int x, int y) {
    // Check if point is inside using winding number algorithm
    int wn = 0;
    int n = polygon.size();
    
    for (int i = 0; i < n; i++) {
        int x1 = polygon[i].first;
        int y1 = polygon[i].second;
        int x2 = polygon[(i + 1) % n].first;
        int y2 = polygon[(i + 1) % n].second;
        
        if (y1 <= y) {
            if (y2 > y && (x2 - x1) * (y - y1) > (x - x1) * (y2 - y1))
                wn++;
        } else {
            if (y2 <= y && (x2 - x1) * (y - y1) < (x - x1) * (y2 - y1))
                wn--;
        }
    }
    return wn != 0;
}

bool isOnBoundary(int x, int y) {
    int n = polygon.size();
    
    for (int i = 0; i < n; i++) {
        int x1 = polygon[i].first;
        int y1 = polygon[i].second;
        int x2 = polygon[(i + 1) % n].first;
        int y2 = polygon[(i + 1) % n].second;
        
        // Check if point is on the line segment
        if (x >= min(x1, x2) && x <= max(x1, x2) && 
            y >= min(y1, y2) && y <= max(y1, y2)) {
            
            // Simple check for being approximately on the line
            // Using cross product to check collinearity
            long long cross = (long long)(x - x1) * (y2 - y1) - (long long)(y - y1) * (x2 - x1);
            if (abs(cross) < 5) { // Small threshold for floating point precision
                return true;
            }
        }
    }
    return false;
}

void seedFill(int x, int y, float r, float g, float b) {
    // Initial bounds and validity check
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    if (filled[y][x] || !isInsidePolygon(x, y) || isOnBoundary(x, y)) return;
    
    stack<pair<int, int>> s;
    s.push({x, y});
    
    glColor3f(r, g, b);
    
    while (!s.empty()) {
        pair<int, int> p = s.top();
        s.pop();
        int xx = p.first;
        int yy = p.second;
        
        // Skip if out of bounds
        if (xx < 0 || xx >= WIDTH || yy < 0 || yy >= HEIGHT) continue;
        
        // Skip if already filled, outside polygon, or on boundary
        if (filled[yy][xx] || !isInsidePolygon(xx, yy) || isOnBoundary(xx, yy)) continue;
        
        // Mark as filled and draw
        filled[yy][xx] = true;
        drawPixel(xx, yy);
        
        // Add 4-connected neighbors to stack
        s.push({xx + 1, yy});   // right
        s.push({xx - 1, yy});   // left
        s.push({xx, yy + 1});   // up
        s.push({xx, yy - 1});   // down
    }
    
    glFlush();
}



void floodFill(int x, int y, float r, float g, float b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    pixel p;
    glReadPixels(x, y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, &p);
    if (p.red != fillcolor.red || p.blue != fillcolor.blue || p.green != fillcolor.green) return;

    glColor3f(r, g, b);
    drawPixel(x, y);
    glFlush();
    
    floodFill(x + 1, y, r, g, b);
    floodFill(x - 1, y, r, g, b);
    floodFill(x, y + 1, r, g, b);
    floodFill(x, y - 1, r, g, b);
}

void boundaryFill(int x, int y, float r, float g, float b) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return;
    
    pixel p;
    glReadPixels(x, y, 1, 1, GL_RGB, GL_UNSIGNED_BYTE, &p);
    if (p.red != boundarycolor.red && p.blue != boundarycolor.blue && p.green != boundarycolor.green) {

        glColor3f(r, g, b);
        drawPixel(x, y);
        glFlush();
        
        boundaryFill(x + 1, y, r, g, b);
        boundaryFill(x - 1, y, r, g, b);
        boundaryFill(x, y + 1, r, g, b);
        boundaryFill(x, y - 1, r, g, b);
    }
}

void scanlineFill() {
    int minY = 1000, maxY = 0;
    for (int i = 0; i < polygon.size(); i++) {
        if (polygon[i].second < minY) minY = polygon[i].second;
        if (polygon[i].second > maxY) maxY = polygon[i].second;
    }
    
    vector<pair<int, int>> points;
    
    glColor3f(0.0, 0.0, 1.0);
    
    for (int y = minY; y <= maxY; y++) {
        points.clear();
        int n = polygon.size();
        
        for (int i = 0; i < n; i++) {
            int x1 = polygon[i].first;
            int y1 = polygon[i].second;
            int x2 = polygon[(i + 1) % n].first;
            int y2 = polygon[(i + 1) % n].second;
            
            if ((y1 <= y && y2 > y) || (y2 <= y && y1 > y)) {
                float x = x1 + (float)(y - y1) * (x2 - x1) / (y2 - y1);
                points.push_back({(int)x, y});
            }
        }
        
        sort(points.begin(), points.end());
        
        for (int i = 0; i < points.size(); i += 2) {
            if (i + 1 < points.size()) {
                int startX = points[i].first;
                int endX = points[i + 1].first;
                
                for (int x = startX; x <= endX; x++) {
                    drawPixel(x, y);
                }
            }
        }
        glFlush();
    }
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    drawPolygon();
    
    if (currentAlgorithm == 0) {
        //seedFill(200, 200, 1.0, 0.0, 0.0);
    } else if (currentAlgorithm == 1) {
        floodFill(200, 200, 0.0, 1.0, 0.0);
    } else if (currentAlgorithm == 2) {
        boundaryFill(200, 200, 1.0, 1.0, 0.0);
    } else if (currentAlgorithm == 3) {
        scanlineFill();
    }
    
    glFlush();
}

void menu(int option) {
    currentAlgorithm = option;
    glutPostRedisplay();
}

void init() {
    glClearColor(0.0, 0.0, 0.0, 1.0);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluOrtho2D(0, WIDTH, 0, HEIGHT);
    
    glutCreateMenu(menu);
    glutAddMenuEntry("Seed", 0);
    glutAddMenuEntry("Flood", 1);
    glutAddMenuEntry("Boundary", 2);
    glutAddMenuEntry("Scanline", 3);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutInitWindowPosition(100, 100);
    glutCreateWindow("OpenGL: Polygon Fill");
    
    init();
    glutDisplayFunc(display);
    
    glutMainLoop();
    
    return 0;
}
