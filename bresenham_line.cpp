#include <cstdlib>
#include <iostream>
#ifdef __APPLE__
#include <GLUT/glut.h>
#else
#include <GL/glut.h>
#endif

using namespace std;

int xc1, xc2, yc1, yc2;
bool hasLine = false;

void drawPixel(int x, int y) {
	glColor3f(0, 0, 1);
	glPointSize(5);
	glBegin(GL_POINTS);
	glVertex2f(x, y);
	glEnd();
}

void drawLine() {
	int dx = abs(xc2 - xc1), dy = abs(yc2 - yc1);

	int incx = xc1 <= xc2 ? 1 : -1;
	int incy = yc1 <= yc2 ? 1 : -1;

	int x = xc1, y = yc1;
	if (dx > dy) {
		int p = 2 * dy - dx;
		int inc1 = 2 * (dy - dx);
		int inc2 = 2 * dy;
		for (int i = 0; i <= dx; i++) {
			drawPixel(x, y);
			if (p > 0) {
				y += incy;
				p += inc1;
			} else {
				p += inc2;
			}
			x += incx;
		}
	} else {
		int p = 2 * dx - dy;
		int inc1 = 2 * (dx - dy);
		int inc2 = 2 * dx;
		for (int i = 0; i <= dy; i++) {
			drawPixel(x, y);
			if (p > 0) {
				x += incx;
				p += inc1;
			} else {
				p += inc2;
			}
			y += incy;
		}
	}
	glFlush();
}

void mouse(int button, int state, int x, int y) {
	static bool flag = false;
	if (button == GLUT_LEFT_BUTTON && state == GLUT_DOWN) {
		if (!flag) {
			xc1 = x - 250;
			yc1 = 250 - y;
			cout << "x1, y1 : " << xc1 << " " << yc1 << " \n";
		} else {
			xc2 = x - 250;
			yc2 = 250 - y;
			cout << "x2, y2 : " << xc2 << " " << yc2 << " \n";
			hasLine = true;
			glutPostRedisplay();
		}
		flag = !flag;
	}
}

void display() {
	glClear(GL_COLOR_BUFFER_BIT);
	if (hasLine) {
		drawLine();
	}
}

void myInit() {
	glClearColor(1, 1, 1, 1);
	glMatrixMode(GL_PROJECTION);
	glLoadIdentity();
	gluOrtho2D(-250, 250, -250, 250);
	glMatrixMode(GL_MODELVIEW);
	glLoadIdentity();
}

int main(int argc, char** argv) {
	int choice;
	cout << "Enter 1 for keyboard and 2 for mouse \n";
	if (!(cin >> choice) || (choice != 1 && choice != 2)) {
		cerr << "Invalid choice. Enter 1 or 2.\n";
		return 1;
	}
	if (choice == 1) {
		cout << "Enter x1 : ";
		if (!(cin >> xc1)) {
			cerr << "Invalid x1 coordinate.\n";
			return 1;
		}
		cout << "Enter y1 : ";
		if (!(cin >> yc1)) {
			cerr << "Invalid y1 coordinate.\n";
			return 1;
		}
		cout << "Enter x2 : ";
		if (!(cin >> xc2)) {
			cerr << "Invalid x2 coordinate.\n";
			return 1;
		}
		cout << "Enter y2 : ";
		if (!(cin >> yc2)) {
			cerr << "Invalid y2 coordinate.\n";
			return 1;
		}
		hasLine = true;
	}
	glutInit(&argc, argv);
	glutInitDisplayMode(GLUT_RGB | GLUT_SINGLE);
	glutInitWindowSize(500, 500);
	glutInitWindowPosition(100, 100);
	glutCreateWindow("Line Drawing");

	if (choice == 2) {
		glutMouseFunc(mouse);
	}
	glutDisplayFunc(display);
	myInit();
	glutMainLoop();
}
