#include <GL/glut.h>

GLuint textureID;
const int TEXTURE_SIZE = 64;

void generateCheckerboardTexture() {
    GLubyte textureData[TEXTURE_SIZE * TEXTURE_SIZE * 3];
    
    for (int i = 0; i < TEXTURE_SIZE; i++) {
        for (int j = 0; j < TEXTURE_SIZE; j++) {
            int index = (i * TEXTURE_SIZE + j) * 3;
            bool isBlack = ((i / 8) + (j / 8)) % 2 == 0;
            
            if (isBlack) {
                textureData[index] = 0;
                textureData[index + 1] = 0;
                textureData[index + 2] = 0;
            } else {
                textureData[index] = 255;
                textureData[index + 1] = 255;
                textureData[index + 2] = 255;
            }
        }
    }
    
    glGenTextures(1, &textureID);
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    //glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, TEXTURE_SIZE, TEXTURE_SIZE, 0, GL_RGB, GL_UNSIGNED_BYTE, textureData);
}

void init() {
    glEnable(GL_TEXTURE_2D);
    glClearColor(0.2f, 0.2f, 0.2f, 1.0f);
    generateCheckerboardTexture();
}

void display() {
    glClear(GL_COLOR_BUFFER_BIT);
    
    glBindTexture(GL_TEXTURE_2D, textureID);
    
    glBegin(GL_QUADS);
    glTexCoord2f(0.0f, 0.0f);
    glVertex2f(-0.8f, -0.8f);
    glTexCoord2f(4.0f, 0.0f);
    glVertex2f(0.8f, -0.8f);
    glTexCoord2f(4.0f, 4.0f);
    glVertex2f(0.8f, 0.8f);
    glTexCoord2f(0.0f, 4.0f);
    glVertex2f(-0.8f, 0.8f);
    glEnd();
    
    glFlush();
    //glutSwapBuffers();
}

void reshape(int w, int h) {
    glViewport(0, 0, w, h);
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    glMatrixMode(GL_MODELVIEW);
}

int main(int argc, char** argv) {
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_SINGLE);
    glutInitWindowSize(500, 500);
    glutCreateWindow("OpenGL: Checkerboard Texture");
    
    init();
    
    glutDisplayFunc(display);
    //glutReshapeFunc(reshape);
    
    glutMainLoop();
    return 0;
}
