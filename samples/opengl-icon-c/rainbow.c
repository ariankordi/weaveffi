// @file rainbow.c — WeaveFFI opengl-icon-c sample: rainbow cube rendered to BMP.
// Implements the C ABI declared in generated/c/weaveffi.h.

// // -------------------------------------------------------
// // Includes and GL API
// // -------------------------------------------------------

#ifdef __EMSCRIPTEN__
#  include <emscripten/html5_webgl.h>
#  include <GLES3/gl3.h>
#else /* native: OpenGL 3.3 via glheadless.h */
#  define GLHEADLESS_IMPLEMENTATION_STATIC
#  include "glheadless.h"
#  include <stddef.h> /* ptrdiff_t */

/* Minimal GL types (pasted from GLES3/gl3.h / glad — avoid pulling a GL header). */
typedef unsigned int  GLenum;
typedef unsigned int  GLbitfield;
typedef unsigned char GLboolean;
typedef int           GLint;
typedef unsigned int  GLuint;
typedef int           GLsizei;
typedef float         GLfloat;
typedef char          GLchar;
typedef ptrdiff_t     GLsizeiptr;

/* GL constants used here. */
#define GL_FALSE                  0
#define GL_TRUE                   1
#define GL_DEPTH_TEST             0x0B71
#define GL_LESS                   0x0201
#define GL_COLOR_BUFFER_BIT       0x00004000
#define GL_DEPTH_BUFFER_BIT       0x00000100
#define GL_RGBA                   0x1908
#define GL_UNSIGNED_BYTE          0x1401
#define GL_UNSIGNED_SHORT         0x1403
#define GL_FLOAT                  0x1406
#define GL_TRIANGLES              0x0004
#define GL_TEXTURE_2D             0x0DE1
#define GL_TEXTURE_WRAP_S         0x2802
#define GL_TEXTURE_WRAP_T         0x2803
#define GL_TEXTURE_MIN_FILTER     0x2801
#define GL_TEXTURE_MAG_FILTER     0x2800
#define GL_LINEAR                 0x2601
#define GL_CLAMP_TO_EDGE          0x812F
#define GL_FRAMEBUFFER            0x8D40
#define GL_RENDERBUFFER           0x8D41
#define GL_COLOR_ATTACHMENT0      0x8CE0
#define GL_DEPTH_ATTACHMENT       0x8D00
#define GL_FRAMEBUFFER_COMPLETE   0x8CD5
#define GL_DEPTH_COMPONENT16      0x81A5
#define GL_ARRAY_BUFFER           0x8892
#define GL_ELEMENT_ARRAY_BUFFER   0x8893
#define GL_STATIC_DRAW            0x88B4
#define GL_VERTEX_SHADER          0x8B31
#define GL_FRAGMENT_SHADER        0x8B30
#define GL_COMPILE_STATUS         0x8B81
#define GL_LINK_STATUS            0x8B82

/* All GL functions go through proc-loading — avoids any link-time ABI concern. */
static void       (*glViewport)(GLint, GLint, GLsizei, GLsizei);
static void       (*glClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
static void       (*glClear)(GLbitfield);
static void       (*glEnable)(GLenum);
static void       (*glDepthFunc)(GLenum);
static void       (*glReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*);
static void       (*glGenTextures)(GLsizei, GLuint*);
static void       (*glBindTexture)(GLenum, GLuint);
static void       (*glTexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
static void       (*glTexParameteri)(GLenum, GLenum, GLint);
static void       (*glDeleteTextures)(GLsizei, const GLuint*);
static void       (*glDrawElements)(GLenum, GLsizei, GLenum, const void*);
static GLuint     (*glCreateShader)(GLenum);
static void       (*glShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
static void       (*glCompileShader)(GLuint);
static void       (*glGetShaderiv)(GLuint, GLenum, GLint*);
static GLuint     (*glCreateProgram)(void);
static void       (*glAttachShader)(GLuint, GLuint);
static void       (*glBindAttribLocation)(GLuint, GLuint, const GLchar*);
static void       (*glLinkProgram)(GLuint);
static void       (*glGetProgramiv)(GLuint, GLenum, GLint*);
static void       (*glUseProgram)(GLuint);
static void       (*glDeleteShader)(GLuint);
static void       (*glDeleteProgram)(GLuint);
static GLint      (*glGetUniformLocation)(GLuint, const GLchar*);
static void       (*glUniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat*);
static void       (*glGenBuffers)(GLsizei, GLuint*);
static void       (*glBindBuffer)(GLenum, GLuint);
static void       (*glBufferData)(GLenum, GLsizeiptr, const void*, GLenum);
static void       (*glDeleteBuffers)(GLsizei, const GLuint*);
static void       (*glVertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
static void       (*glEnableVertexAttribArray)(GLuint);
static void       (*glGenVertexArrays)(GLsizei, GLuint*);
static void       (*glBindVertexArray)(GLuint);
static void       (*glDeleteVertexArrays)(GLsizei, const GLuint*);
static void       (*glGenFramebuffers)(GLsizei, GLuint*);
static void       (*glBindFramebuffer)(GLenum, GLuint);
static void       (*glFramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
static GLenum     (*glCheckFramebufferStatus)(GLenum);
static void       (*glDeleteFramebuffers)(GLsizei, const GLuint*);
static void       (*glGenRenderbuffers)(GLsizei, GLuint*);
static void       (*glBindRenderbuffer)(GLenum, GLuint);
static void       (*glRenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
static void       (*glFramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
static void       (*glDeleteRenderbuffers)(GLsizei, const GLuint*);

/* Suppress -Wpedantic: C99/C11 allow void* → function pointer via POSIX (dlsym). */
#define LOAD(fn) (*(void**)&gl##fn = (GLHeadless_GetProcAddress)("gl" #fn))

static void load_gl_procs(void) {
    LOAD(Viewport); LOAD(ClearColor); LOAD(Clear);
    LOAD(Enable); LOAD(DepthFunc); LOAD(ReadPixels);
    LOAD(GenTextures); LOAD(BindTexture); LOAD(TexImage2D);
    LOAD(TexParameteri); LOAD(DeleteTextures); LOAD(DrawElements);
    LOAD(CreateShader); LOAD(ShaderSource); LOAD(CompileShader);
    LOAD(GetShaderiv); LOAD(CreateProgram); LOAD(AttachShader);
    LOAD(BindAttribLocation); LOAD(LinkProgram); LOAD(GetProgramiv);
    LOAD(UseProgram); LOAD(DeleteShader); LOAD(DeleteProgram);
    LOAD(GetUniformLocation); LOAD(UniformMatrix4fv);
    LOAD(GenBuffers); LOAD(BindBuffer); LOAD(BufferData); LOAD(DeleteBuffers);
    LOAD(VertexAttribPointer); LOAD(EnableVertexAttribArray);
    LOAD(GenVertexArrays); LOAD(BindVertexArray); LOAD(DeleteVertexArrays);
    LOAD(GenFramebuffers); LOAD(BindFramebuffer);
    LOAD(FramebufferTexture2D); LOAD(CheckFramebufferStatus); LOAD(DeleteFramebuffers);
    LOAD(GenRenderbuffers); LOAD(BindRenderbuffer);
    LOAD(RenderbufferStorage); LOAD(FramebufferRenderbuffer); LOAD(DeleteRenderbuffers);
}
#undef LOAD
#endif /* __EMSCRIPTEN__ */

#include "generated/c/weaveffi.h"
#include <stdlib.h>
#include <string.h>

// // -------------------------------------------------------
// // State
// // -------------------------------------------------------

#define BMP_HEADER_SIZE 70 ///< 14-byte BITMAPFILEHEADER + 56-byte BITMAPV3INFOHEADER.

static struct {
    int width, height, bmpSize;
#ifdef __EMSCRIPTEN__
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx;
#else
    GLHeadless_State gl;
#endif
    GLuint fbo, colorTex, depthRbo;
    GLuint vao, vbo, ebo;
    GLuint prog;
    GLint  uMvp;
    unsigned char *bmpBuf;
} sState;

// // -------------------------------------------------------
// // Shaders
// // -------------------------------------------------------

/* #version 100 + #ifndef GL_ES remapping — compatible with OpenGL 3.3 and GLES 3.0.
   On desktop GL, GL_ES is not defined so the block redefines legacy keywords to
   their modern equivalents before the compiler processes them. */
static const char kVertSrc[] =
    "#version 100\n"
    "#ifndef GL_ES\n"
    "    #define attribute in\n"
    "    #define varying out\n"
    "#endif\n"
    "precision highp float;\n"
    "attribute vec3 a_pos;\n"
    "attribute vec3 a_color;\n"
    "varying vec3 v_color;\n"
    "uniform mat4 u_mvp;\n"
    "void main() {\n"
    "    v_color = a_color;\n"
    "    gl_Position = u_mvp * vec4(a_pos, 1.0);\n"
    "}\n";

static const char kFragSrc[] =
    "#version 100\n"
    "#ifndef GL_ES\n"
    "    #define varying in\n"
    "    out highp vec4 pc_fragColor;\n"
    "    #define gl_FragColor pc_fragColor\n"
    "#endif\n"
    "precision highp float;\n"
    "varying vec3 v_color;\n"
    "void main() {\n"
    "    gl_FragColor = vec4(v_color, 1.0);\n"
    "}\n";

// // -------------------------------------------------------
// // Cube geometry
// // -------------------------------------------------------

/* 8 vertices: position (xyz) and color (rgb), interleaved. Stride = 24 bytes. */
static const float kCubeVerts[] = {
/*  x      y      z      r     g     b   */
   -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, /* 0 red     */
    0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f, /* 1 yellow  */
    0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, /* 2 green   */
   -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f, /* 3 cyan    */
   -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, /* 4 blue    */
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f, /* 5 magenta */
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 1.0f, /* 6 white   */
   -0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.0f, /* 7 orange  */
};

/* 36 indices: two triangles per face × 6 faces. No backface culling needed;
   the depth buffer resolves front/back ordering correctly. */
static const unsigned short kCubeIdx[] = {
    4, 5, 6,   4, 6, 7, /* +z face */
    0, 2, 1,   0, 3, 2, /* -z face */
    0, 3, 7,   0, 7, 4, /* -x face */
    1, 5, 6,   1, 6, 2, /* +x face */
    3, 7, 6,   3, 6, 2, /* +y face */
    0, 4, 5,   0, 5, 1, /* -y face */
};

/* Pre-computed MVP: camera at (2, 1.5, 2) looking at origin, 45° FOV, 1:1 aspect,
   near=0.1, far=10. Column-major. Derived: P=perspective(45°,1,0.1,10), V=lookAt. */
static const float kMvp[16] = {
     1.7069f, -0.7998f, -0.6374f, -0.6247f, /* col 0 */
     0.0f,    2.1320f,  -0.4780f, -0.4685f, /* col 1 */
    -1.7069f, -0.7998f, -0.6374f, -0.6247f, /* col 2 */
     0.0f,    0.0f,     3.0646f,   3.2016f, /* col 3 */
};

// // -------------------------------------------------------
// // BMP helpers
// // -------------------------------------------------------

/* Writes a 32-bit value little-endian into dst without alignment assumptions. */
static void write_u32(unsigned char* dst, unsigned int v) {
    dst[0] = (unsigned char)(v);
    dst[1] = (unsigned char)(v >> 8);
    dst[2] = (unsigned char)(v >> 16);
    dst[3] = (unsigned char)(v >> 24);
}

static void write_u16(unsigned char* dst, unsigned short v) {
    dst[0] = (unsigned char)(v);
    dst[1] = (unsigned char)(v >> 8);
}

/* Fills dst[0..BMP_HEADER_SIZE) with the BMP file + BITMAPV3INFOHEADER.
   Pixels are RGBA, top-down (negative biHeight). Matches IconExportUtility.hpp. */
static void write_bmp_header(unsigned char* dst, int w, int h) {
    const unsigned int pixelBytes = (unsigned int)(w * h * 4);
    const unsigned int fileSize   = (unsigned int)BMP_HEADER_SIZE + pixelBytes;
    memset(dst, 0, BMP_HEADER_SIZE);
    dst[0] = 0x42; dst[1] = 0x4D;              /* 'BM' signature          */
    write_u32(dst +  2, fileSize);              /* bfSize                  */
    write_u32(dst + 10, BMP_HEADER_SIZE);       /* bfOffBits               */
    write_u32(dst + 14, 56);                    /* biSize = V3INFOHEADER   */
    write_u32(dst + 18, (unsigned int)w);       /* biWidth                 */
    write_u32(dst + 22, (unsigned int)-h);      /* biHeight, negative → top-down */
    write_u16(dst + 26, 1);                     /* biPlanes                */
    write_u16(dst + 28, 32);                    /* biBitCount              */
    write_u32(dst + 30, 3);                     /* biCompression=BI_BITFIELDS */
    write_u32(dst + 34, pixelBytes);            /* biSizeImage             */
    write_u32(dst + 38, 2835);                  /* biXPelsPerMeter (~72dpi) */
    write_u32(dst + 42, 2835);                  /* biYPelsPerMeter         */
    write_u32(dst + 54, 0x000000FFu);           /* RedMask                 */
    write_u32(dst + 58, 0x0000FF00u);           /* GreenMask               */
    write_u32(dst + 62, 0x00FF0000u);           /* BlueMask                */
    write_u32(dst + 66, 0xFF000000u);           /* AlphaMask               */
}

// // -------------------------------------------------------
// // Shader helpers
// // -------------------------------------------------------

static GLuint compile_shader(GLenum type, const char* src) {
    GLuint s = glCreateShader(type);
    glShaderSource(s, 1, &src, NULL);
    glCompileShader(s);
    return s;
}

static GLuint link_program(const char* vert, const char* frag) {
    GLuint vs   = compile_shader(GL_VERTEX_SHADER,   vert);
    GLuint fs   = compile_shader(GL_FRAGMENT_SHADER, frag);
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    /* Bind attribute locations before linking so VAO setup can use fixed indices. */
    glBindAttribLocation(prog, 0, "a_pos");
    glBindAttribLocation(prog, 1, "a_color");
    glLinkProgram(prog);
    glDeleteShader(vs);
    glDeleteShader(fs);
    return prog;
}

// // -------------------------------------------------------
// // Exported API
// // -------------------------------------------------------

WEAVEFFI_PUBLIC int32_t weaveffi_cube_initialize(
        int32_t width, int32_t height, weaveffi_error* out_err) {
    (void)out_err;
    sState.width   = (int)width;
    sState.height  = (int)height;
    sState.bmpSize = BMP_HEADER_SIZE + (int)(width * height * 4);

#ifdef __EMSCRIPTEN__
    EmscriptenWebGLContextAttributes attrs;
    emscripten_webgl_init_context_attributes(&attrs);
    attrs.alpha             = EM_TRUE;
    attrs.depth             = EM_TRUE;
    attrs.antialias         = EM_FALSE;
    attrs.majorVersion      = 2; /* WebGL 2 = GLES 3.0 */
    attrs.preserveDrawingBuffer = EM_TRUE;
    sState.ctx = emscripten_webgl_create_context("#canvas", &attrs);
    if (sState.ctx <= 0) return -1;
    emscripten_webgl_make_context_current(sState.ctx);
#else
    if (GLHeadless_InitializeWithSurface(&sState.gl,
                GLHEADLESS_VERSION(3, 3), width, height) != 0)
        return -1;
    load_gl_procs();
#endif

    sState.prog = link_program(kVertSrc, kFragSrc);
    sState.uMvp = glGetUniformLocation(sState.prog, "u_mvp");

    /* VAO + VBO (interleaved positions and colors) + EBO. */
    glGenVertexArrays(1, &sState.vao);
    glBindVertexArray(sState.vao);

    glGenBuffers(1, &sState.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, sState.vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof(kCubeVerts), kCubeVerts, GL_STATIC_DRAW);

    glGenBuffers(1, &sState.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, sState.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)sizeof(kCubeIdx), kCubeIdx, GL_STATIC_DRAW);

    /* a_pos  @ location 0, stride = 24 bytes, offset 0.
       a_color @ location 1, stride = 24 bytes, offset 12. */
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 24, (const void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 24, (const void*)12);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    /* Offscreen FBO: RGBA color texture + 16-bit depth renderbuffer. */
    glGenTextures(1, &sState.colorTex);
    glBindTexture(GL_TEXTURE_2D, sState.colorTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &sState.depthRbo);
    glBindRenderbuffer(GL_RENDERBUFFER, sState.depthRbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glGenFramebuffers(1, &sState.fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, sState.fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D, sState.colorTex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, sState.depthRbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    sState.bmpBuf = (unsigned char*)malloc((size_t)sState.bmpSize);
    if (!sState.bmpBuf) return -1;

    return 0;
}

WEAVEFFI_PUBLIC void weaveffi_cube_finalize(weaveffi_error* out_err) {
    (void)out_err;
    free(sState.bmpBuf);
    sState.bmpBuf = NULL;
    glDeleteFramebuffers(1,  &sState.fbo);
    glDeleteRenderbuffers(1, &sState.depthRbo);
    glDeleteTextures(1,      &sState.colorTex);
    glDeleteBuffers(1,       &sState.vbo);
    glDeleteBuffers(1,       &sState.ebo);
    glDeleteVertexArrays(1,  &sState.vao);
    glDeleteProgram(sState.prog);
#ifdef __EMSCRIPTEN__
    emscripten_webgl_destroy_context(sState.ctx);
    sState.ctx = 0;
#else
    GLHeadless_Finalize(&sState.gl);
#endif
}

WEAVEFFI_PUBLIC const uint8_t* weaveffi_cube_render_bmp(
        size_t* out_len, weaveffi_error* out_err) {
    (void)out_err;

    glBindFramebuffer(GL_FRAMEBUFFER, sState.fbo);
    glViewport(0, 0, sState.width, sState.height);
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(sState.prog);
    glUniformMatrix4fv(sState.uMvp, 1, GL_FALSE, kMvp);
    glBindVertexArray(sState.vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);

    /* Read pixels directly into the BMP buffer after the header. */
    glReadPixels(0, 0, sState.width, sState.height,
                 GL_RGBA, GL_UNSIGNED_BYTE,
                 sState.bmpBuf + BMP_HEADER_SIZE);
    write_bmp_header(sState.bmpBuf, sState.width, sState.height);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    *out_len = (size_t)sState.bmpSize;
    return sState.bmpBuf;
}

// // -------------------------------------------------------
// // WeaveFFI ABI stubs
// // -------------------------------------------------------

/* weaveffi_free_bytes is a no-op: the BMP buffer is pre-allocated and lives
   until finalize. Callers must not free it independently. */
WEAVEFFI_PUBLIC void weaveffi_free_bytes(uint8_t* ptr, size_t len) {
    (void)ptr; (void)len;
}
WEAVEFFI_PUBLIC void weaveffi_error_clear(weaveffi_error* err) { (void)err; }
WEAVEFFI_PUBLIC void weaveffi_free_string(const char* ptr) { (void)ptr; }

WEAVEFFI_PUBLIC weaveffi_cancel_token* weaveffi_cancel_token_create(void) { return NULL; }
WEAVEFFI_PUBLIC void weaveffi_cancel_token_cancel(weaveffi_cancel_token* t) { (void)t; }
WEAVEFFI_PUBLIC bool weaveffi_cancel_token_is_cancelled(const weaveffi_cancel_token* t) {
    (void)t; return false;
}
WEAVEFFI_PUBLIC void weaveffi_cancel_token_destroy(weaveffi_cancel_token* t) { (void)t; }
