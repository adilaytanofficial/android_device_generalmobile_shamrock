#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <stdio.h>
int main(){EGLDisplay d=eglGetDisplay(EGL_DEFAULT_DISPLAY);eglInitialize(d,0,0);
EGLint ca[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
EGLConfig c;EGLint n;eglChooseConfig(d,ca,&c,1,&n);EGLint pa[]={EGL_WIDTH,64,EGL_HEIGHT,64,EGL_NONE};EGLSurface s=eglCreatePbufferSurface(d,c,pa);
EGLint xa[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};EGLContext x=eglCreateContext(d,c,0,xa);eglMakeCurrent(d,s,s,x);
glClearColor(1,0,0,1);glClear(GL_COLOR_BUFFER_BIT);unsigned char p[4];glReadPixels(5,5,1,1,GL_RGBA,GL_UNSIGNED_BYTE,p);
printf("pbuffer px=%u,%u,%u,%u (expect 255,0,0,255)\n",p[0],p[1],p[2],p[3]);return 0;}
