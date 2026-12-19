// Minimal GLES fill-rate / bandwidth benchmark (offscreen FBO), for Adreno 405 checks.
#include <EGL/egl.h>
#include <EGL/eglext.h>
#include <GLES2/gl2.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

static double now(void){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec+t.tv_nsec*1e-9;}
static GLuint sh(GLenum t,const char*s){GLuint o=glCreateShader(t);glShaderSource(o,1,&s,0);glCompileShader(o);return o;}
static GLuint prog(const char*fs){GLuint p=glCreateProgram();
 glAttachShader(p,sh(GL_VERTEX_SHADER,"attribute vec2 p;varying vec2 uv;void main(){uv=p*0.5+0.5;gl_Position=vec4(p,0,1);}"));
 glAttachShader(p,sh(GL_FRAGMENT_SHADER,fs));glBindAttribLocation(p,0,"p");glLinkProgram(p);return p;}

int main(int argc,char**argv){
 int W=1080,H=1920;
 EGLDisplay d=eglGetDisplay(EGL_DEFAULT_DISPLAY);eglInitialize(d,0,0);
 EGLint ca[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_NONE};
 EGLConfig c;EGLint n;eglChooseConfig(d,ca,&c,1,&n);
 EGLint pa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};EGLSurface s=eglCreatePbufferSurface(d,c,pa);
 EGLint xa[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};EGLContext x=eglCreateContext(d,c,0,xa);eglMakeCurrent(d,s,s,x);
 printf("%s / %s\n",glGetString(GL_RENDERER),glGetString(GL_VERSION));
 GLuint tex,fbo;glGenTextures(1,&tex);glBindTexture(GL_TEXTURE_2D,tex);
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,W,H,0,GL_RGBA,GL_UNSIGNED_BYTE,0);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glGenFramebuffers(1,&fbo);glBindFramebuffer(GL_FRAMEBUFFER,fbo);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,tex,0);
 // source texture for sampling test
 GLuint src;glGenTextures(1,&src);glBindTexture(GL_TEXTURE_2D,src);
 unsigned *buf=malloc(W*H*4);for(int i=0;i<W*H;i++)buf[i]=i*2654435761u;
 glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,W,H,0,GL_RGBA,GL_UNSIGNED_BYTE,buf);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glViewport(0,0,W,H);
 float q[]={-1,-1,1,-1,-1,1,1,1};glVertexAttribPointer(0,2,GL_FLOAT,0,0,q);glEnableVertexAttribArray(0);
 GLuint pc=prog("precision mediump float;void main(){gl_FragColor=vec4(0.2,0.4,0.6,0.5);}");
 GLuint pt=prog("precision mediump float;varying vec2 uv;uniform sampler2D t;void main(){gl_FragColor=texture2D(t,uv);}");
 struct {const char*name;GLuint p;int blend;} tests[]={{"flat opaque",pc,0},{"flat blend",pc,1},{"texture opaque",pt,0},{"texture blend",pt,1}};
 int layers=argc>1?atoi(argv[1]):10;
 for(int k=0;k<4;k++){
  glUseProgram(tests[k].p);if(tests[k].blend){glEnable(GL_BLEND);glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA);}else glDisable(GL_BLEND);
  for(int w=0;w<3;w++){glClear(GL_COLOR_BUFFER_BIT);glDrawArrays(GL_TRIANGLE_STRIP,0,4);glFinish();}
  double best=1e9;
  for(int r=0;r<5;r++){double t0=now();
   for(int f=0;f<10;f++){glClear(GL_COLOR_BUFFER_BIT);for(int l=0;l<layers;l++)glDrawArrays(GL_TRIANGLE_STRIP,0,4);
     glBindFramebuffer(GL_FRAMEBUFFER,0);glBindFramebuffer(GL_FRAMEBUFFER,fbo);glFlush();}
   glFinish();double dt=(now()-t0)/10;if(dt<best)best=dt;}
  printf("%-16s %2d layers: %6.2f ms/frame  %.2f Gpix/s\n",tests[k].name,layers,best*1e3,(double)W*H*layers/best/1e9);
 }
 // clear+resolve only
 double t0=now();for(int f=0;f<30;f++){glClear(GL_COLOR_BUFFER_BIT);glBindFramebuffer(GL_FRAMEBUFFER,0);glBindFramebuffer(GL_FRAMEBUFFER,fbo);glFlush();}glFinish();
 printf("clear+resolve only: %.2f ms/frame\n",(now()-t0)/30*1e3);
 return 0;
}
