#include <GL/glut.h>

GLfloat angle, fAspect;
GLfloat eyeX = 0.0f;
GLfloat eyeY = 80.0f;
GLfloat eyeZ = 200.0f;
int objetoAtual = 1;

void Desenha(void)
{
    glClear(GL_COLOR_BUFFER_BIT);
    glColor3f(0.0f, 0.0f, 1.0f);
    
    glPushMatrix(); // Salva a matriz de visualizacao atual
    
    // Rotacoes estaticas solicitadas
    glRotatef(30.0f, 1.0f, 0.0f, 0.0f); // 30 graus no eixo X
    glRotatef(45.0f, 0.0f, 1.0f, 0.0f); // 45 graus no eixo Y
    glRotatef(10.0f, 0.0f, 0.0f, 1.0f); // 10 graus no eixo Z
    
    // Desenha o objeto selecionado (wire-frame)
    switch(objetoAtual) {
        case 1: glutWireTeapot(50.0f); break;
        case 2: glutWireCube(60.0f); break;
        case 3: glutWireSphere(40.0f, 20, 20); break;
        case 4: glutWireCone(30.0f, 60.0f, 20, 20); break;
        case 5: glutWireTorus(15.0f, 30.0f, 20, 20); break;
        case 6: glScalef(40.0f, 40.0f, 40.0f); glutWireIcosahedron(); break;
        case 7: glScalef(40.0f, 40.0f, 40.0f); glutWireOctahedron(); break;
        case 8: glScalef(40.0f, 40.0f, 40.0f); glutWireTetrahedron(); break;
        case 9: glScalef(30.0f, 30.0f, 30.0f); glutWireDodecahedron(); break;
    }
    
    glPopMatrix(); // Restaura a matriz
    
    // Executa os comandos OpenGL
    glutSwapBuffers(); 
}

void EspecificaParametrosVisualizacao(void)
{
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    gluPerspective(angle, fAspect, 0.1, 500);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();
    
    // Calcula o vetor UP para evitar a singularidade (tela preta) 
    // quando a camera olha perfeitamente para baixo ou para cima no eixo Y.
    GLfloat upX = 0.0f, upY = 1.0f, upZ = 0.0f;
    if (eyeX == 0.0f && eyeZ == 0.0f) {
        upY = 0.0f;
        upZ = -1.0f;
    }
    
    // Utiliza as variaveis para controlar a posicao da camera
    gluLookAt(eyeX, eyeY, eyeZ, 0, 0, 0, upX, upY, upZ);
}

void AlteraTamanhoJanela(GLsizei w, GLsizei h)
{
    if (h == 0) h = 1;
    glViewport(0, 0, w, h); 
    fAspect = (GLfloat)w / (GLfloat)h;
    EspecificaParametrosVisualizacao();
}

void GerenciaMouse(int button, int state, int x, int y)
{
    if (button == GLUT_LEFT_BUTTON) {
        if (state == GLUT_DOWN) {  // Zoom-in
            if (angle >= 10) angle -= 5;
        }
    }
    // Mudei o Zoom-out para o botao do meio (scroll) para liberar o botao direito para o menu
    if (button == GLUT_MIDDLE_BUTTON) {
        if (state == GLUT_DOWN) {  // Zoom-out
            if (angle <= 130) angle += 5;
        }
    }
    EspecificaParametrosVisualizacao();
    glutPostRedisplay();
}

void GerenciaTecladoEspecial(int key, int x, int y)
{
    // Movimenta a camera usando as setas do teclado (Eixos X e Y)
    switch (key) {
        case GLUT_KEY_UP:
            eyeY += 5.0f;
            break;
        case GLUT_KEY_DOWN:
            eyeY -= 5.0f;
            break;
        case GLUT_KEY_LEFT:
            eyeX -= 5.0f;
            break;
        case GLUT_KEY_RIGHT:
            eyeX += 5.0f;
            break;
    }
    EspecificaParametrosVisualizacao();
    glutPostRedisplay();
}

void GerenciaTeclado(unsigned char key, int x, int y)
{
    // Alterna os objetos usando os numeros do teclado 1 a 9
    if (key >= '1' && key <= '9') {
        objetoAtual = key - '0';
        glutPostRedisplay();
    }
    // Movimenta a camera no Eixo Z usando W e S (Aproximar/Afastar a camera)
    if (key == 'w' || key == 'W') {
        eyeZ -= 5.0f;
        EspecificaParametrosVisualizacao();
        glutPostRedisplay();
    }
    if (key == 's' || key == 'S') {
        eyeZ += 5.0f;
        EspecificaParametrosVisualizacao();
        glutPostRedisplay();
    }
}

void MenuObjetos(int opcao)
{
    objetoAtual = opcao;
    glutPostRedisplay();
}

void Inicializa(void)
{
    glClearColor(0.0f, 0.0f, 0.0f, 1.0f);
    angle = 45;
}

int main(int argc, char** argv)
{
    glutInit(&argc, argv);
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB);
    glutInitWindowSize(350, 300);
    glutCreateWindow("Visualizacao 3D");
    
    glutDisplayFunc(Desenha);
    glutReshapeFunc(AlteraTamanhoJanela);
    glutMouseFunc(GerenciaMouse);
    glutSpecialFunc(GerenciaTecladoEspecial);
    glutKeyboardFunc(GerenciaTeclado);
    
    // Cria o menu no botao direito
    glutCreateMenu(MenuObjetos);
    glutAddMenuEntry("Teapot (1)", 1);
    glutAddMenuEntry("Cubo (2)", 2);
    glutAddMenuEntry("Esfera (3)", 3);
    glutAddMenuEntry("Cone (4)", 4);
    glutAddMenuEntry("Toro (5)", 5);
    glutAddMenuEntry("Icosaedro (6)", 6);
    glutAddMenuEntry("Octaedro (7)", 7);
    glutAddMenuEntry("Tetraedro (8)", 8);
    glutAddMenuEntry("Dodecaedro (9)", 9);
    glutAttachMenu(GLUT_RIGHT_BUTTON);
    
    Inicializa();
    glutMainLoop();
    return 0;
}
