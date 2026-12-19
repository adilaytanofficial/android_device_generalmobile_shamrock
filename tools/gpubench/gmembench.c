// GMEM/tiling cost microbenchmark for Adreno 405 (freedreno a4xx).
// Renders into a 1080x1920 RGBA FBO and times frames with glFinish.
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
static double now(){struct timespec t;clock_gettime(CLOCK_MONOTONIC,&t);return t.tv_sec*1e3+t.tv_nsec/1e6;}
static GLuint sh(GLenum t,const char*s){GLuint o=glCreateShader(t);glShaderSource(o,1,&s,0);glCompileShader(o);return o;}
int main(int argc,char**argv){
 int W=argc>2?atoi(argv[2]):1080,H=argc>3?atoi(argv[3]):1920;
 EGLDisplay d=eglGetDisplay(EGL_DEFAULT_DISPLAY);eglInitialize(d,0,0);
 EGLint ca[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RED_SIZE,8,EGL_NONE};
 EGLConfig c;EGLint n;eglChooseConfig(d,ca,&c,1,&n);EGLint pa[]={EGL_WIDTH,16,EGL_HEIGHT,16,EGL_NONE};
 EGLSurface s=eglCreatePbufferSurface(d,c,pa);EGLint xa[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};
 EGLContext x=eglCreateContext(d,c,0,xa);eglMakeCurrent(d,s,s,x);
 GLuint rt,fb;glGenTextures(1,&rt);glBindTexture(GL_TEXTURE_2D,rt);glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,W,H,0,GL_RGBA,GL_UNSIGNED_BYTE,0);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 GLuint src;glGenTextures(1,&src);glBindTexture(GL_TEXTURE_2D,src);if(getenv("SMALLTEX"))glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,4,4,0,GL_RGBA,GL_UNSIGNED_BYTE,0);else glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,W,H,0,GL_RGBA,GL_UNSIGNED_BYTE,0);
 glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_LINEAR);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_LINEAR);
 glGenFramebuffers(1,&fb);glBindFramebuffer(GL_FRAMEBUFFER,fb);glFramebufferTexture2D(GL_FRAMEBUFFER,GL_COLOR_ATTACHMENT0,GL_TEXTURE_2D,rt,0);
 GLuint p=glCreateProgram();glAttachShader(p,sh(GL_VERTEX_SHADER,"attribute vec2 a;uniform vec4 r;varying vec2 uv;void main(){uv=a;gl_Position=vec4(r.xy+a*r.zw,0,1);}"));
 glAttachShader(p,sh(GL_FRAGMENT_SHADER,"precision mediump float;varying vec2 uv;uniform sampler2D t;uniform float tx;void main(){gl_FragColor=mix(vec4(uv,0.5,0.5),texture2D(t,uv),tx);}"));
 glBindAttribLocation(p,0,"a");glLinkProgram(p);glUseProgram(p);
 GLint ur=glGetUniformLocation(p,"r"),utx=glGetUniformLocation(p,"tx");
 float q[]={0,0,1,0,0,1,1,1};glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,0,0,q);
 glViewport(0,0,W,H);glBindTexture(GL_TEXTURE_2D,src);if(!getenv("NOBLEND"))glEnable(GL_BLEND);glBlendFunc(GL_ONE,GL_ONE_MINUS_SRC_ALPHA);
 const char*names[]={"clear only","noclear+1 small draw (restore)","clear+50 small draws","clear+1 fullscreen tex","clear+3 fullscreen tex","clear+50 small tex draws"};
 int only=argc>1?atoi(argv[1]):-1;
 for(int m=0;m<6;m++){ if(only>=0&&m!=only)continue;
  double best=1e9,sum=0;int N=40;
  for(int f=0;f<N+5;f++){
   double t0=now();
   if(m!=1){glClearColor(0,0,0,1);glClear(GL_COLOR_BUFFER_BIT);}
   int draws= m==1?1: m==2||m==5?(getenv("ND")?atoi(getenv("ND")):50): m==3?1: m==4?3:0;
   glUniform1f(utx,(m>=3)?1.0f:0.0f); if(getenv("NOUNI")&&f>0){} 
   for(int i=0;i<draws;i++){
     if(m==3||m==4) glUniform4f(ur,-1,-1,2,2);
     else if(getenv("SAME")) glUniform4f(ur,-0.5f,-0.5f,0.2f,0.12f); else glUniform4f(ur,-1+(i%7)*0.28f,-1+(i/7)*0.25f,0.2f,0.12f);
     glDrawArrays(GL_TRIANGLE_STRIP,0,4);}
   glFinish(); double dt=now()-t0;
   if(f>=5){sum+=dt;if(dt<best)best=dt;}
  }
  printf("%-34s avg %6.2f ms  best %6.2f ms\n",names[m],sum/N,best);
 }
 return 0;}
