/*
 * Copyright (c) 1993-1997, Silicon Graphics, Inc.
 * ALL RIGHTS RESERVED 
 * Permission to use, copy, modify, and distribute this software for 
 * any purpose and without fee is hereby granted, provided that the above
 * copyright notice appear in all copies and that both the copyright notice
 * and this permission notice appear in supporting documentation, and that 
 * the name of Silicon Graphics, Inc. not be used in advertising
 * or publicity pertaining to distribution of the software without specific,
 * written prior permission. 
 *
 * THE MATERIAL EMBODIED ON THIS SOFTWARE IS PROVIDED TO YOU "AS-IS"
 * AND WITHOUT WARRANTY OF ANY KIND, EXPRESS, IMPLIED OR OTHERWISE,
 * INCLUDING WITHOUT LIMITATION, ANY WARRANTY OF MERCHANTABILITY OR
 * FITNESS FOR A PARTICULAR PURPOSE.  IN NO EVENT SHALL SILICON
 * GRAPHICS, INC.  BE LIABLE TO YOU OR ANYONE ELSE FOR ANY DIRECT,
 * SPECIAL, INCIDENTAL, INDIRECT OR CONSEQUENTIAL DAMAGES OF ANY
 * KIND, OR ANY DAMAGES WHATSOEVER, INCLUDING WITHOUT LIMITATION,
 * LOSS OF PROFIT, LOSS OF USE, SAVINGS OR REVENUE, OR THE CLAIMS OF
 * THIRD PARTIES, WHETHER OR NOT SILICON GRAPHICS, INC.  HAS BEEN
 * ADVISED OF THE POSSIBILITY OF SUCH LOSS, HOWEVER CAUSED AND ON
 * ANY THEORY OF LIABILITY, ARISING OUT OF OR IN CONNECTION WITH THE
 * POSSESSION, USE OR PERFORMANCE OF THIS SOFTWARE.
 * 
 * US Government Users Restricted Rights 
 * Use, duplication, or disclosure by the Government is subject to
 * restrictions set forth in FAR 52.227.19(c)(2) or subparagraph
 * (c)(1)(ii) of the Rights in Technical Data and Computer Software
 * clause at DFARS 252.227-7013 and/or in similar or successor
 * clauses in the FAR or the DOD or NASA FAR Supplement.
 * Unpublished-- rights reserved under the copyright laws of the
 * United States.  Contractor/manufacturer is Silicon Graphics,
 * Inc., 2011 N.  Shoreline Blvd., Mountain View, CA 94039-7311.
 *
 * OpenGL(R) is a registered trademark of Silicon Graphics, Inc.
 */

/*
 * robot.c
 * This program shows how to composite modeling transformations
 * to draw translated and rotated hierarchical models.
 * Interaction:  pressing the s and e keys (shoulderRaise and elbowRaise)
 * alters the rotation of the robot arm.
 */
#include <GL/glut.h>
#include <stdlib.h>

static int shoulderRaise = 0, shoulderTwist = 0, 
         elbowRaise = 0, elbowTwist = 0,
         whrist = 0, upperFinger = 0, lowerFinger = 0;

void init(void) 
{
   glClearColor (0.0, 0.0, 0.0, 0.0);
   glShadeModel (GL_FLAT);
}

void display(void)
{
   glClear (GL_COLOR_BUFFER_BIT);
   glPushMatrix(); //copia a matriz inicial
   glTranslatef (-1.0, 0.0, 0.0); //modifica a origem para a base do ombro
   glRotatef ((GLfloat) shoulderRaise, 0.0, 0.0, 1.0); //rotaciona a matriz do ombro no eixo Z
   glRotatef((GLfloat) shoulderTwist, 0.0, 1.0, 0.0); //rotaciona a matriz do ombro no eixo Y
   glTranslatef (1.0, 0.0, 0.0); //retorna a matriz para onde será o centro do braço
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar o braço sem perder a posição do centro do objeto
   glScalef (2.0, 0.4, 1.0); // define o formato do retangulo
   glutWireCube (1.0); // cria o braço
   glPopMatrix(); //joga fora a matriz escalonada

   glTranslatef (1.0, 0.0, 0.0); // modifica o ponto central para o inicio do cotovelo
   glRotatef ((GLfloat) elbowRaise, 0.0, 0.0, 1.0); //rotaciona a matriz do cotovelo no eixo Z
   glRotatef ((GLfloat) elbowTwist, 1.0, 0.0, 0.0); //rotaciona a matriz do cotovelo no eixo Y
   glTranslatef (1.0, 0.0, 0.0); //retorna a matriz para onde será o centro do antebraço
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar o antebraço sem perder a posição do centro do objeto
   glScalef (2.0, 0.4, 1.0); // define o formato do retangulo
   glutWireCube (1.0); // cria o antebraço
   glPopMatrix(); //joga fora a matriz escalonada

   glTranslatef (1.0, 0.0, 0.0); // modifica o ponto central para o inicio do pulso
   glRotatef ((GLfloat) whrist, 0.0, 0.0, 1.0); //rotaciona a matriz do pulso no eixo Z
   glTranslatef (0.5, 0.0, 0.0); //modifica a matriz para onde será o centro da mão
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar o antebraço sem perder a posição do centro do objeto
   glScalef (1.0, 0.4, 0.75); // define o formato do retangulo
   glutWireCube (1.0); // cria a mão
   glPopMatrix(); //joga fora a matriz escalonada

   glTranslatef (0.5, 0.0, 0.0); // modifica o ponto central para o fim da mão
   glPushMatrix(); // Isola a matriz do dedo superior para que ela não interfira na matriz do dedo inferior
   glRotatef ((GLfloat) upperFinger, 0.0, 0.0, 1.0); //Rotaciona o dedo superior
   glTranslatef (0.125, 0.15, 0.0); //modifica a matriz para onde será o centro do dedo superior
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar o dedo sem perder a posição do centro do objeto
   glScalef (0.25, 0.1, 0.4); // define o formato do retangulo
   glutWireCube (1.0); // cria o dedo
   glPopMatrix(); //joga fora a matriz escalonada
   glTranslatef(0.125, 0.0, 0.0); // modifica o ponto central para o inicio da ponta do dedo superior
   glRotatef((GLfloat) -45, 0.0, 0.0, 1.0); //inclina a ponta do dedo em -45°
   glTranslatef (0.1, 0.0, 0.0); //modifica a matriz para onde será o centro da ponta do dedo superior
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar a ponta do dedo sem perder a posição do centro do objeto
   glScalef (0.2, 0.1, 0.4); // define o formato do retangulo
   glutWireCube (1.0); // cria a ponta do dedo
   glPopMatrix(); //joga fora a matriz escalonada
   glPopMatrix(); //encerra o isolamento do dedo superior e retorna a matriz para o fim da mão
   glFlush(); //acelera os processos para garantir que o dedo superior esteja completamente formado antes de começar a formar o dedo inferior

   glRotatef ((GLfloat) lowerFinger, 0.0, 0.0, 1.0); //Rotaciona o dedo inferior
   glTranslatef (0.125, -0.15, 0.0); //modifica a matriz para onde será o centro do dedo inferior
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar o dedo sem perder a posição do centro do objeto
   glScalef (0.25, 0.1, 0.4); // define o formato do retangulo
   glutWireCube (1.0); // cria o dedo
   glPopMatrix(); //joga fora a matriz escalonada
   glTranslatef(0.125, 0.0, 0.0); // modifica o ponto central para o inicio da ponta do dedo inferior
   glRotatef((GLfloat) 45, 0.0, 0.0, 1.0); //inclina a ponta do dedo em 45°
   glTranslatef (0.1, 0.0, 0.0); //modifica a matriz para onde será o centro da ponta do dedo superior
   glPushMatrix(); //copia a matriz para poder escaloná-la e formar a ponta do dedo sem perder a posição do centro do objeto
   glScalef (0.2, 0.1, 0.4); // define o formato do retangulo
   glutWireCube (1.0); // cria a ponta do dedo
   glPopMatrix(); //joga fora a matriz escalonada
   
   glPopMatrix();
   glutSwapBuffers();
}

void reshape (int w, int h)
{
   glViewport (0, 0, (GLsizei) w, (GLsizei) h); 
   glMatrixMode (GL_PROJECTION);
   glLoadIdentity ();
   gluPerspective(65.0, (GLfloat) w/(GLfloat) h, 1.0, 20.0);
   glMatrixMode(GL_MODELVIEW);
   glLoadIdentity();
   glTranslatef (0.0, 0.0, -5.0);
}

void keyboard (unsigned char key, int x, int y)
{
   switch (key) {
      case 's':
         shoulderRaise = (shoulderRaise + 5) % 360;
         if(shoulderRaise > 180)
            shoulderRaise = 180;
         glutPostRedisplay();
         break;
      case 'S':
         shoulderRaise = (shoulderRaise - 5) % 360;
         if(shoulderRaise < 0)
            shoulderRaise = 0;
         glutPostRedisplay();
         break;
      case 'a':
         shoulderTwist = (shoulderTwist + 5) % 360;
         glutPostRedisplay();
         break;
      case 'A':
         shoulderTwist = (shoulderTwist - 5) % 360;
         glutPostRedisplay();
         break;
      case 'e':
         elbowRaise = (elbowRaise + 5) % 360;
         if(elbowRaise > 135)
            elbowRaise = 135;
         glutPostRedisplay();
         break;
      case 'E':
         elbowRaise = (elbowRaise - 5) % 360;
         if(elbowRaise < -135)
            elbowRaise = -135;
         glutPostRedisplay();
         break;
      case 'r':
         elbowTwist = (elbowTwist + 5) % 360;
         glutPostRedisplay();
         break;
      case 'R':
         elbowTwist = (elbowTwist - 5) % 360;
         glutPostRedisplay();
         break;
      case 'w':
         whrist = (whrist + 5) % 360;
         if(whrist > 135)
            whrist = 135;
         glutPostRedisplay();
         break;
      case 'W':
         whrist = (whrist - 5) % 360;
         if(whrist < -135)
            whrist = -135;
         glutPostRedisplay();
         break;     
      case 'f':
         upperFinger = (upperFinger + 5) % 360;
         if(upperFinger > 90)
            upperFinger = 90;

         lowerFinger = (lowerFinger - 5) % 360;
         if(lowerFinger < -90)
            lowerFinger = -90;

         glutPostRedisplay();
         break;
      case 'F':
         upperFinger = (upperFinger - 5) % 360;
         if(upperFinger < 0)
            upperFinger = 0;

         lowerFinger = (lowerFinger + 5) % 360;
         if(lowerFinger > 0)
            lowerFinger = 0;
         
         glutPostRedisplay();
         break;   
      case 27:
         exit(0);
         break;
      default:
         break;
   }
}

int main(int argc, char** argv)
{
   glutInit(&argc, argv);
   glutInitDisplayMode (GLUT_DOUBLE | GLUT_RGB);
   glutInitWindowSize (500, 500); 
   glutInitWindowPosition (100, 100);
   glutCreateWindow (argv[0]);
   init ();
   glutDisplayFunc(display); 
   glutReshapeFunc(reshape);
   glutKeyboardFunc(keyboard);
   glutMainLoop();
   return 0;
}
