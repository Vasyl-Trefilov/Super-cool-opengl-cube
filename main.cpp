#include <SDL2/SDL.h>
#include <SDL2/SDL_ttf.h>
#include <GLES2/gl2.h>
#include <iostream>

const char* VSH = R"(
attribute vec3 aPos;
attribute vec3 aColor;
varying vec3 vColor;
uniform mediump float uTime;
void main() {
    vec3 pos = aPos;
   pos.x += 0.2 * sin(uTime);
   pos.xy *= abs(sin(uTime)) + 0.2;
float angle = uTime; 
mat2 rot = mat2(cos(angle), -sin(angle),
                sin(angle),  cos(angle));
pos.xy = rot * pos.xy;
    pos.x *= 800.0 / 400.0; 
    gl_Position = vec4(pos, 1.0);
    vColor = aColor;
}
)";

const char* FSH = R"(
precision mediump float;
varying vec3 vColor;
uniform mediump float uTime;
void main() {
    vec3 animated = vColor * 0.5 + 0.5 * vec3(abs(sin(uTime)),
                                              abs(sin(uTime * 0.7)),
                                              abs(sin(uTime * 1.3)));
    gl_FragColor = vec4(animated, 1.0);
}

)";

GLuint compile(GLenum type, const char* src){
    GLuint sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, nullptr);
    glCompileShader(sh);
    return sh;
}

GLuint makeProgram(const char* vs, const char* fs){
    GLuint p = glCreateProgram();
    GLuint v = compile(GL_VERTEX_SHADER, vs);
    GLuint f = compile(GL_FRAGMENT_SHADER, fs);
    glAttachShader(p, v); glAttachShader(p, f);
    glLinkProgram(p);
    return p;
}


int main(){
    if (SDL_Init(SDL_INIT_VIDEO) < 0) return -1;
    if (TTF_Init() < 0) return -1;

    SDL_GL_SetAttribute(SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES);
    SDL_GL_SetAttribute(SDL_GL_CONTEXT_MAJOR_VERSION, 2);
    SDL_Window* win = SDL_CreateWindow("Gradient Triangle",
        SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, SDL_WINDOW_OPENGL);
    SDL_GLContext ctx = SDL_GL_CreateContext(win);

    GLuint prog = makeProgram(VSH, FSH);
    glUseProgram(prog);

    GLfloat verts[] = {
       -0.3f,  0.3f, 0,   1,0,0,
        0.3f,  0.3f, 0,   0,1,0,
       -0.3f, -0.3f, 0,   0,0,1,
        0.3f,  0.3f, 0,   0,1,0,
        0.3f, -0.3f, 0,   1,1,0,
       -0.3f, -0.3f, 0,   0,0,1
    };
    GLint aPosLoc = glGetAttribLocation(prog, "aPos");
    GLint aColorLoc = glGetAttribLocation(prog, "aColor");
    GLint uTimeLoc = glGetUniformLocation(prog, "uTime");

    GLuint vbo;
    glGenBuffers(1, &vbo);
    glBindBuffer(GL_ARRAY_BUFFER, vbo);
    glBufferData(GL_ARRAY_BUFFER, sizeof(verts), verts, GL_STATIC_DRAW);
    glEnableVertexAttribArray(aPosLoc);
    glVertexAttribPointer(aPosLoc,3,GL_FLOAT,GL_FALSE,6*sizeof(GLfloat),(void*)0);
    glEnableVertexAttribArray(aColorLoc);
    glVertexAttribPointer(aColorLoc,3,GL_FLOAT,GL_FALSE,6*sizeof(GLfloat),(void*)(3*sizeof(GLfloat)));

    bool run = true; SDL_Event e;
    float t = 0.0f;

    while(run){
        while(SDL_PollEvent(&e)) if(e.type==SDL_QUIT) run=false;

        t+=0.01f;
        glClearColor(0.08f,0.08f,0.12f,1.0f);
        glClear(GL_COLOR_BUFFER_BIT);

        glUseProgram(prog);
        glUniform1f(uTimeLoc, t);
        glDrawArrays(GL_TRIANGLES,0,6);
        
        SDL_GL_SwapWindow(win);
    }

    SDL_GL_DeleteContext(ctx);
    SDL_DestroyWindow(win);
    TTF_Quit();
    SDL_Quit();
    return 0;
}
