// Repro for threaded-context rendering: VBO update + draw + texture upload + readback.
#include <EGL/egl.h>
#include <GLES2/gl2.h>
#include <stdio.h>
static GLuint sh(GLenum t,const char*s){GLuint o=glCreateShader(t);glShaderSource(o,1,&s,0);glCompileShader(o);return o;}
#include <stdlib.h>
int main(int argc,char**argv){int mode=argc>1?atoi(argv[1]):0;EGLDisplay d=eglGetDisplay(EGL_DEFAULT_DISPLAY);eglInitialize(d,0,0);
EGLint ca[]={EGL_RENDERABLE_TYPE,EGL_OPENGL_ES2_BIT,EGL_SURFACE_TYPE,EGL_PBUFFER_BIT,EGL_RED_SIZE,8,EGL_GREEN_SIZE,8,EGL_BLUE_SIZE,8,EGL_ALPHA_SIZE,8,EGL_STENCIL_SIZE,8,EGL_NONE};
EGLConfig c;EGLint n;eglChooseConfig(d,ca,&c,1,&n);EGLint pa[]={EGL_WIDTH,64,EGL_HEIGHT,64,EGL_NONE};EGLSurface s=eglCreatePbufferSurface(d,c,pa);
EGLint xa[]={EGL_CONTEXT_CLIENT_VERSION,2,EGL_NONE};EGLContext x=eglCreateContext(d,c,0,xa);eglMakeCurrent(d,s,s,x);
GLuint p=glCreateProgram();glAttachShader(p,sh(GL_VERTEX_SHADER,"attribute vec2 a;varying vec2 uv;void main(){uv=a*0.5+0.5;gl_Position=vec4(a,0,1);}"));
glAttachShader(p,sh(GL_FRAGMENT_SHADER, mode==3 ? "precision mediump float;void main(){gl_FragColor=vec4(0,1,0,1);}" : mode==4 ? "precision mediump float;uniform vec4 col;void main(){gl_FragColor=col;}" : "precision mediump float;varying vec2 uv;uniform sampler2D t;uniform vec4 col;void main(){gl_FragColor=col*texture2D(t,uv);}"));
glBindAttribLocation(p,0,"a");glLinkProgram(p);glUseProgram(p);
GLuint tex;glGenTextures(1,&tex);glBindTexture(GL_TEXTURE_2D,tex);unsigned white[16];for(int i=0;i<16;i++)white[i]=0xffffffff;
glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,4,4,0,GL_RGBA,GL_UNSIGNED_BYTE,white);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
GLuint vbo;glGenBuffers(1,&vbo);glBindBuffer(GL_ARRAY_BUFFER,vbo);glBufferData(GL_ARRAY_BUFFER,1024,0,GL_DYNAMIC_DRAW);
glEnableVertexAttribArray(0);glVertexAttribPointer(0,2,GL_FLOAT,0,0,0);
int bad=0;
for(int f=0;f<6;f++){
  glClearColor(0,0,1,1);glClear(GL_COLOR_BUFFER_BIT|GL_STENCIL_BUFFER_BIT);
  float q[]={-1,-1,1,-1,-1,1,1,1};
  if(mode==1){glBindBuffer(GL_ARRAY_BUFFER,0);glVertexAttribPointer(0,2,GL_FLOAT,0,0,q);}
  else if(mode==2){if(f==0)glBufferSubData(GL_ARRAY_BUFFER,0,sizeof q,q);}
  else glBufferSubData(GL_ARRAY_BUFFER,0,sizeof q,q);           /* rewrite VBO every frame */
  float cr=(f&1)?1:0, cg=(f&1)?0:1; if(mode==3){cr=0;cg=1;}
  glUniform4f(glGetUniformLocation(p,"col"),cr,cg,0,1);
  glDrawArrays(GL_TRIANGLE_STRIP,0,4);
  unsigned char px[4];glReadPixels(10,10,1,1,GL_RGBA,GL_UNSIGNED_BYTE,px);
  printf("frame %d px=%u,%u,%u expect %u,%u,0\n",f,px[0],px[1],px[2],(unsigned)(cr*255),(unsigned)(cg*255));
  if(px[0]!=(unsigned)(cr*255)||px[1]!=(unsigned)(cg*255))bad++;
}
printf(bad?"FAIL\n":"OK\n");return 0;}
