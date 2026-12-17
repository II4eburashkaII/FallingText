
#include <GL/glut.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define WIDTH 800
#define HEIGHT 600
#define MAX_TEXT 500
#define G 450.0
#define K 0.6
#define DT 0.016
#define TIMER_TICK 16
#define DELAY 5
#define RAND_SPEED_X 80
#define RAND_SPEED_Y 80
#define STOP_SPEED 20

typedef struct
{
    char symbol;
    float x, y;
    float vx, vy;
} Letter;

Letter letters[MAX_TEXT];

int count = 0;
int active = 0;
int ticks = 0;

void readText(void)
{
    FILE *file = fopen("text.txt", "r");
    int c;

    if (file == NULL)
    {
        printf("File not found!\n");
        exit(1);
    }

    while (count < MAX_TEXT && (c = fgetc(file)) != EOF)
    {

        letters[count].symbol = c;

        letters[count].x = WIDTH - 20;
        letters[count].y = HEIGHT - 25;

        letters[count].vx = -(30 + rand() % (RAND_SPEED_X + 1));
        letters[count].vy = -(20 + rand() % (RAND_SPEED_Y + 1));

        count++;
    }

    fclose(file);
}

void display(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(1, 1, 1);

    for (int i = 0; i < active; i++)
    {
        glRasterPos2f(letters[i].x, letters[i].y);

        glutBitmapCharacter(GLUT_BITMAP_HELVETICA_18,
                            letters[i].symbol);
    }

    glutSwapBuffers();
}

void timer(int value)
{
    if (++ticks >= DELAY)
    {
        ticks = 0;

        if (active < count)
            active++;
    }

    for (int i = 0; i < active; i++)
    {
        Letter *p = &letters[i];

        if (p->vx == 0 && p->vy == 0)
            continue;

        p->vy -= G * DT;

        p->x += p->vx * DT;
        p->y += p->vy * DT;

        // Неупругое соударение
        if (p->y <= 5 && p->vy < 0)
        {
            p->y = 5;
            p->vy = -p->vy * K;

            if (p->vy < STOP_SPEED_Y)
            {
                p->vy = 0;
                p->vx = 0;
            }
        }
    }

    glutPostRedisplay();
    glutTimerFunc(TIMER_TICK, timer, 0);
}

int main(int argc, char **argv)
{
    srand(time(NULL));
    readText();

    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(WIDTH, HEIGHT);
    glutCreateWindow("Falling text");

    glClearColor(0, 0, 0, 1);

    glMatrixMode(GL_PROJECTION);
    /*glLoadIdentity(); */
    glOrtho(0, WIDTH, 0, HEIGHT, -1, 1);

    glutDisplayFunc(display);
    glutTimerFunc(TIMER_TICK, timer, 0);

    glutMainLoop();

    return 0;
}

/* gcc main.c -o main.exe -lfreeglut -lopengl32; if ($LASTEXITCODE -eq 0) { .\main.exe } */
