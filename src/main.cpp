#include <HD/hd.h>
#include <GL/glut.h>
#include <iostream>

HDdouble position[3] = {0,0,0};


HDCallbackCode HDCALLBACK updateDevice(void *data)
{
    HHD hHD = hdGetCurrentDevice();

    hdBeginFrame(hHD);
    hdGetDoublev(HD_CURRENT_POSITION, position);
    hdEndFrame(hHD);

    return HD_CALLBACK_CONTINUE;
}


void drawCursor()
{
    glPushMatrix();

    glColor3f(1.0,0.0,0.0);   // red cursor

    // scale device workspace to graphics space
    glTranslated(position[0]/10.0,
                 position[1]/10.0,
                 position[2]/10.0);

    glutSolidSphere(1.2,20,20);

    glPopMatrix();
}


void display()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    // camera
    gluLookAt(0,0,40,   // camera position
              0,0,0,    // look at
              0,1,0);   // up vector

    // workspace cube
    // glColor3f(1,1,1);
    // glutWireCube(10);

    drawCursor();

    glutSwapBuffers();
}


void idle()
{
    glutPostRedisplay();
}


void reshape(int w, int h)
{
    glViewport(0,0,w,h);

    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(60.0,(double)w/h,1.0,1000.0);

    glMatrixMode(GL_MODELVIEW);
}


int main(int argc, char** argv)
{

    HHD hHD = hdInitDevice(HD_DEFAULT_DEVICE);

    if (HD_DEVICE_ERROR(hdGetError()))
    {
        std::cout << "Device initialization failed\n";
        return -1;
    }

    hdScheduleAsynchronous(updateDevice,0,HD_DEFAULT_SCHEDULER_PRIORITY);
    hdStartScheduler();

    std::cout << "Device initialized\n";


    glutInit(&argc,argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(800,600);
    glutCreateWindow("Geomagic Touch Cursor Demo");

    glClearColor(0,0,0,1);
    glEnable(GL_DEPTH_TEST);

    glutDisplayFunc(display);
    glutIdleFunc(idle);
    glutReshapeFunc(reshape);

    glutMainLoop();

    hdStopScheduler();
    hdDisableDevice(hHD);

    return 0;
}