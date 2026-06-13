#include <GL/glut.h>
#include <stdlib.h>

int tipofigura = 1;

GLfloat angle = 45.0f;
GLfloat fAspect = 1.0f;

GLint rings = 6;
GLint nsides = 20;
GLint slices = 20;
GLint stacks = 10;

GLdouble size = 50.0;
GLdouble radius = 25.0;
GLdouble height = 50.0;
GLdouble innerRadius = 10.0;
GLdouble outerRadius = 25.0;

GLdouble eyex = 0;
GLdouble eyey = 0;
GLdouble eyez = -200;

GLfloat escala = 1.0f;

GLfloat corR = 1.0f;
GLfloat corG = 1.0f;
GLfloat corB = 1.0f;

GLfloat anguloRotacao = 0.0f;
int girando = 0;

void PosicionaObservador()
{
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    gluLookAt(
        eyex, eyey, eyez,
        0, 0, 0,
        0, 1, 0
    );
}

void EspecificaParametrosVisualizacao()
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();

    gluPerspective(angle, fAspect, 0.5, 500);

    PosicionaObservador();
}

void DesenhaFigura()
{
    glColor3f(corR, corG, corB);

    glPushMatrix();

    glScalef(escala, escala, escala);
    glRotatef(anguloRotacao, 0.0f, 1.0f, 0.0f);

    switch(tipofigura)
    {
        case 1:
            glutWireTeapot(size);
            break;

        case 2:
            glutWireCube(size);
            break;

        case 3:
            glutWireSphere(radius, slices, stacks);
            break;

        case 4:
            glutWireCone(radius, height, slices, stacks);
            break;

        case 5:
            glutWireTorus(innerRadius, outerRadius,
                          nsides, rings);
            break;
    }

    glPopMatrix();
}

void Desenha()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    PosicionaObservador();

    DesenhaFigura();

    glutSwapBuffers();
}

void AlteraTamanhoJanela(GLsizei w, GLsizei h)
{
    if(h == 0)
        h = 1;

    glViewport(0, 0, w, h);

    fAspect = (GLfloat)w / (GLfloat)h;

    EspecificaParametrosVisualizacao();
}

void Teclado(unsigned char tecla, int x, int y)
{
    switch(tecla)
    {
        //Figuras
        case '1':
            tipofigura = 1;
            break;

        case '2':
            tipofigura = 2;
            break;

        case '3':
            tipofigura = 3;
            break;

        case '4':
            tipofigura = 4;
            break;

        case '5':
            tipofigura = 5;
            break;

        //Cores
        case '6':
            corR = 1; corG = 0; corB = 0;
            break;

        case '7':
            corR = 0; corG = 1; corB = 0;
            break;

        case '8':
            corR = 0; corG = 0; corB = 1;
            break;

        //Escala
        case '9':
            escala *= 1.1f;
            break;

        case '0':
    		if(escala > 0.2f)
        		escala *= 0.9f;
    		break;

        //Movimento da câmera
        case 'f':
        case 'F':
            eyez += 10;
            break;

        case 't':
        case 'T':
            eyez -= 10;
            break;

        case 'd':
        case 'D':
            eyex += 10;
            break;

        case 'e':
        case 'E':
            eyex -= 10;
            break;

        case 'c':
        case 'C':
            eyey += 10;
            break;

        case 'b':
        case 'B':
            eyey -= 10;
            break;

        //Esfera e Cone
        case 'u':
        case 'U':
            slices++;
            break;

        case 'i':
        case 'I':
            if(slices > 3)
                slices--;
            break;

        case 'o':
        case 'O':
            stacks++;
            break;

        case 'p':
        case 'P':
            if(stacks > 2)
                stacks--;
            break;

        //Torus
        case 'n':
        case 'N':
            nsides++;
            break;

        case 'm':
        case 'M':
            if(nsides > 3)
                nsides--;
            break;

        case 'r':
        case 'R':
            rings++;
            break;

        case 'y':
        case 'Y':
            if(rings > 3)
                rings--;
            break;

        //Rotação
        case 'g':
        case 'G':
            girando = !girando;
            break;

        case 27:
            exit(0);
    }

    PosicionaObservador();
    glutPostRedisplay();
}

void Timer(int value)
{
    if(girando)
    {
        anguloRotacao += 2.0f;

        if(anguloRotacao > 360)
            anguloRotacao = 0;

        glutPostRedisplay();
    }

    glutTimerFunc(16, Timer, 1);
}

void Inicializa()
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);

    glEnable(GL_DEPTH_TEST);

    tipofigura = 1;
}

int main(int argc, char *argv[])
{
    glutInit(&argc, argv);

    glutInitDisplayMode(GLUT_DOUBLE |
                        GLUT_RGB |
                        GLUT_DEPTH);

    glutInitWindowSize(800, 600);

    glutCreateWindow("Pratica 9 - Objetos 3D");

    Inicializa();

    glutDisplayFunc(Desenha);
    glutReshapeFunc(AlteraTamanhoJanela);
    glutKeyboardFunc(Teclado);

    glutTimerFunc(16, Timer, 1);

    glutMainLoop();

    return 0;
}
