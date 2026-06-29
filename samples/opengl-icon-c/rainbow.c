// @file rainbow.c — WeaveFFI opengl-icon-c sample: rainbow cube rendered to BMP.
// Implements the C ABI declared in generated/c/weaveffi.h.

// // -------------------------------------------------------
// // Includes and GL API
// // -------------------------------------------------------

#include <stdint.h>
#ifdef __EMSCRIPTEN__
    #include <emscripten/html5_webgl.h>
    #include <GLES3/gl3.h>
#else // native: OpenGL 3.3 via glheadless.h
    #define GLHEADLESS_IMPLEMENTATION_STATIC
    #include "glheadless.h"

    #ifdef __APPLE__
    // glheadless.h pulled in <OpenGL/gl3.h>; all GL symbols are direct ABI calls.
    static void load_gl_procs(void) { }

    #else // Linux / Windows
        #include <stddef.h> // ptrdiff_t

        // GL types: guarded so they don't conflict with <GL/gl.h> on Windows.
        #ifndef GL_FALSE
        typedef unsigned int   GLenum;
        typedef unsigned int   GLbitfield;
        typedef unsigned char  GLboolean;
        typedef int            GLint;
        typedef unsigned int   GLuint;
        typedef int            GLsizei;
        typedef float          GLfloat;
        typedef char           GLchar;
        #endif
        // GLsizeiptr is a GL 1.5 type absent from old Windows gl.h; always define it.
        #ifndef GL_SIZEIPTR_DEFINED
        typedef ptrdiff_t GLsizeiptr;
        #define GL_SIZEIPTR_DEFINED
        #endif

        // GL 1.x constants (skip if a platform GL header already provided them).
        #ifndef GL_FALSE
        #define GL_FALSE              0
        #define GL_TRUE               1
        #define GL_DEPTH_TEST         0x0B71
        #define GL_LESS               0x0201
        #define GL_LEQUAL             0x0203
        #define GL_COLOR_BUFFER_BIT   0x00004000
        #define GL_DEPTH_BUFFER_BIT   0x00000100
        #define GL_RGBA               0x1908
        #define GL_UNSIGNED_BYTE      0x1401
        #define GL_UNSIGNED_SHORT     0x1403
        #define GL_FLOAT              0x1406
        #define GL_TRIANGLES          0x0004
        #define GL_LINES              0x0001
        #define GL_TEXTURE_2D         0x0DE1
        #define GL_TEXTURE_WRAP_S     0x2802
        #define GL_TEXTURE_WRAP_T     0x2803
        #define GL_TEXTURE_MIN_FILTER 0x2801
        #define GL_TEXTURE_MAG_FILTER 0x2800
        #define GL_LINEAR             0x2601
        #endif

        // GL 2.0+ constants: individually guarded since old gl.h may not have them.
        #ifndef GL_CLAMP_TO_EDGE
        #define GL_CLAMP_TO_EDGE 0x812F
        #endif
        #ifndef GL_DEPTH_COMPONENT16
        #define GL_DEPTH_COMPONENT16 0x81A5
        #endif
        #ifndef GL_FRAMEBUFFER
        #define GL_FRAMEBUFFER          0x8D40
        #define GL_RENDERBUFFER         0x8D41
        #define GL_COLOR_ATTACHMENT0    0x8CE0
        #define GL_DEPTH_ATTACHMENT     0x8D00
        #define GL_FRAMEBUFFER_COMPLETE 0x8CD5
        #endif
        #ifndef GL_ARRAY_BUFFER
        #define GL_ARRAY_BUFFER         0x8892
        #define GL_ELEMENT_ARRAY_BUFFER 0x8893
        #define GL_STATIC_DRAW          0x88E4
        #endif
        #ifndef GL_VERTEX_SHADER
        #define GL_VERTEX_SHADER  0x8B31
        #define GL_FRAGMENT_SHADER 0x8B30
        #define GL_COMPILE_STATUS 0x8B81
        #define GL_LINK_STATUS    0x8B82
        #endif

        /*
         * Function pointers use a gl_ prefix to avoid redefinition errors against
         * GL 1.x declarations that platform headers (e.g. Windows gl.h) may provide.
         * #define aliases below restore the standard names for the rest of this file.
         */
        static void   (*gl_Viewport)(GLint, GLint, GLsizei, GLsizei);
        static void   (*gl_ClearColor)(GLfloat, GLfloat, GLfloat, GLfloat);
        static void   (*gl_Clear)(GLbitfield);
        static void   (*gl_Enable)(GLenum);
        static void   (*gl_DepthFunc)(GLenum);
        static void   (*gl_ReadPixels)(GLint, GLint, GLsizei, GLsizei, GLenum, GLenum, void*);
        static void   (*gl_GenTextures)(GLsizei, GLuint*);
        static void   (*gl_BindTexture)(GLenum, GLuint);
        static void   (*gl_TexImage2D)(GLenum, GLint, GLint, GLsizei, GLsizei, GLint, GLenum, GLenum, const void*);
        static void   (*gl_TexParameteri)(GLenum, GLenum, GLint);
        static void   (*gl_DeleteTextures)(GLsizei, const GLuint*);
        static void   (*gl_DrawElements)(GLenum, GLsizei, GLenum, const void*);
        static GLuint (*gl_CreateShader)(GLenum);
        static void   (*gl_ShaderSource)(GLuint, GLsizei, const GLchar* const*, const GLint*);
        static void   (*gl_CompileShader)(GLuint);
        static void   (*gl_GetShaderiv)(GLuint, GLenum, GLint*);
        static GLuint (*gl_CreateProgram)(void);
        static void   (*gl_AttachShader)(GLuint, GLuint);
        static void   (*gl_BindAttribLocation)(GLuint, GLuint, const GLchar*);
        static void   (*gl_LinkProgram)(GLuint);
        static void   (*gl_GetProgramiv)(GLuint, GLenum, GLint*);
        static void   (*gl_UseProgram)(GLuint);
        static void   (*gl_DeleteShader)(GLuint);
        static void   (*gl_DeleteProgram)(GLuint);
        static GLint  (*gl_GetUniformLocation)(GLuint, const GLchar*);
        static void   (*gl_UniformMatrix4fv)(GLint, GLsizei, GLboolean, const GLfloat*);
        static void   (*gl_Uniform1f)(GLint, GLfloat);
        static void   (*gl_GenBuffers)(GLsizei, GLuint*);
        static void   (*gl_BindBuffer)(GLenum, GLuint);
        static void   (*gl_BufferData)(GLenum, GLsizeiptr, const void*, GLenum);
        static void   (*gl_DeleteBuffers)(GLsizei, const GLuint*);
        static void   (*gl_VertexAttribPointer)(GLuint, GLint, GLenum, GLboolean, GLsizei, const void*);
        static void   (*gl_EnableVertexAttribArray)(GLuint);
        static void   (*gl_GenVertexArrays)(GLsizei, GLuint*);
        static void   (*gl_BindVertexArray)(GLuint);
        static void   (*gl_DeleteVertexArrays)(GLsizei, const GLuint*);
        static void   (*gl_GenFramebuffers)(GLsizei, GLuint*);
        static void   (*gl_BindFramebuffer)(GLenum, GLuint);
        static void   (*gl_FramebufferTexture2D)(GLenum, GLenum, GLenum, GLuint, GLint);
        static GLenum (*gl_CheckFramebufferStatus)(GLenum);
        static void   (*gl_DeleteFramebuffers)(GLsizei, const GLuint*);
        static void   (*gl_GenRenderbuffers)(GLsizei, GLuint*);
        static void   (*gl_BindRenderbuffer)(GLenum, GLuint);
        static void   (*gl_RenderbufferStorage)(GLenum, GLenum, GLsizei, GLsizei);
        static void   (*gl_FramebufferRenderbuffer)(GLenum, GLenum, GLenum, GLuint);
        static void   (*gl_DeleteRenderbuffers)(GLsizei, const GLuint*);

        #define glViewport               gl_Viewport
        #define glClearColor             gl_ClearColor
        #define glClear                  gl_Clear
        #define glEnable                 gl_Enable
        #define glDepthFunc              gl_DepthFunc
        #define glReadPixels             gl_ReadPixels
        #define glGenTextures            gl_GenTextures
        #define glBindTexture            gl_BindTexture
        #define glTexImage2D             gl_TexImage2D
        #define glTexParameteri          gl_TexParameteri
        #define glDeleteTextures         gl_DeleteTextures
        #define glDrawElements           gl_DrawElements
        #define glCreateShader           gl_CreateShader
        #define glShaderSource           gl_ShaderSource
        #define glCompileShader          gl_CompileShader
        #define glGetShaderiv            gl_GetShaderiv
        #define glCreateProgram          gl_CreateProgram
        #define glAttachShader           gl_AttachShader
        #define glBindAttribLocation     gl_BindAttribLocation
        #define glLinkProgram            gl_LinkProgram
        #define glGetProgramiv           gl_GetProgramiv
        #define glUseProgram             gl_UseProgram
        #define glDeleteShader           gl_DeleteShader
        #define glDeleteProgram          gl_DeleteProgram
        #define glGetUniformLocation     gl_GetUniformLocation
        #define glUniformMatrix4fv       gl_UniformMatrix4fv
        #define glUniform1f              gl_Uniform1f
        #define glGenBuffers             gl_GenBuffers
        #define glBindBuffer             gl_BindBuffer
        #define glBufferData             gl_BufferData
        #define glDeleteBuffers          gl_DeleteBuffers
        #define glVertexAttribPointer    gl_VertexAttribPointer
        #define glEnableVertexAttribArray gl_EnableVertexAttribArray
        #define glGenVertexArrays        gl_GenVertexArrays
        #define glBindVertexArray        gl_BindVertexArray
        #define glDeleteVertexArrays     gl_DeleteVertexArrays
        #define glGenFramebuffers        gl_GenFramebuffers
        #define glBindFramebuffer        gl_BindFramebuffer
        #define glFramebufferTexture2D   gl_FramebufferTexture2D
        #define glCheckFramebufferStatus gl_CheckFramebufferStatus
        #define glDeleteFramebuffers     gl_DeleteFramebuffers
        #define glGenRenderbuffers       gl_GenRenderbuffers
        #define glBindRenderbuffer       gl_BindRenderbuffer
        #define glRenderbufferStorage    gl_RenderbufferStorage
        #define glFramebufferRenderbuffer gl_FramebufferRenderbuffer
        #define glDeleteRenderbuffers    gl_DeleteRenderbuffers

        // void* → function-pointer cast is technically impl-defined per C11 but
        // required by POSIX (dlsym) and supported by every GL platform loader.
        #define LOAD(fn) (*(void**)&gl_##fn = (GLHeadless_GetProcAddress)("gl" #fn))
        static void load_gl_procs(void) {
            LOAD(Viewport); LOAD(ClearColor); LOAD(Clear);
            LOAD(Enable); LOAD(DepthFunc); LOAD(ReadPixels);
            LOAD(GenTextures); LOAD(BindTexture); LOAD(TexImage2D);
            LOAD(TexParameteri); LOAD(DeleteTextures); LOAD(DrawElements);
            LOAD(CreateShader); LOAD(ShaderSource); LOAD(CompileShader);
            LOAD(GetShaderiv); LOAD(CreateProgram); LOAD(AttachShader);
            LOAD(BindAttribLocation); LOAD(LinkProgram); LOAD(GetProgramiv);
            LOAD(UseProgram); LOAD(DeleteShader); LOAD(DeleteProgram);
            LOAD(GetUniformLocation); LOAD(UniformMatrix4fv); LOAD(Uniform1f);
            LOAD(GenBuffers); LOAD(BindBuffer); LOAD(BufferData); LOAD(DeleteBuffers);
            LOAD(VertexAttribPointer); LOAD(EnableVertexAttribArray);
            LOAD(GenVertexArrays); LOAD(BindVertexArray); LOAD(DeleteVertexArrays);
            LOAD(GenFramebuffers); LOAD(BindFramebuffer);
            LOAD(FramebufferTexture2D); LOAD(CheckFramebufferStatus); LOAD(DeleteFramebuffers);
            LOAD(GenRenderbuffers); LOAD(BindRenderbuffer);
            LOAD(RenderbufferStorage); LOAD(FramebufferRenderbuffer); LOAD(DeleteRenderbuffers);
        }
        #undef LOAD
    #endif // __APPLE__
#endif // __EMSCRIPTEN__

#define WEAVEFFI_PUBLIC_EXPORT
#include "generated/c/weaveffi.h"
#include <stdlib.h>
#include <string.h>

// // -------------------------------------------------------
// // State
// // -------------------------------------------------------

#define BMP_HEADER_SIZE 70 ///< 14-byte BITMAPFILEHEADER + 56-byte BITMAPV3INFOHEADER.

static struct {
    int32_t width, height, bmp_size;
    #ifdef __EMSCRIPTEN__
    EMSCRIPTEN_WEBGL_CONTEXT_HANDLE ctx;
    #else
    GLHeadless_State gl;
    #endif
    GLuint fbo, color_tex, depth_rbo;
    GLuint vao, vbo, ebo, edge_ebo, wire_vao;
    GLuint prog;
    GLint  u_mvp, u_wire;
    uint8_t *bmp_buf;
} s;

// // -------------------------------------------------------
// // Shaders
// // -------------------------------------------------------

/*
 * #version 100 + #ifndef GL_ES remapping — compatible with OpenGL 3.3 and GLES 3.0.
 * On desktop GL, GL_ES is undefined so the block redefines legacy attribute/varying
 * keywords to their modern in/out equivalents before the compiler processes them.
 */
static const char cVertSrc[] =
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

// u_wire=0 → vertex color; u_wire=1 → solid black for wireframe edges.
static const char cFragSrc[] =
    "#version 100\n"
    "#ifndef GL_ES\n"
    "    #define varying in\n"
    "    out highp vec4 pc_fragColor;\n"
    "    #define gl_FragColor pc_fragColor\n"
    "#endif\n"
    "precision highp float;\n"
    "varying vec3 v_color;\n"
    "uniform float u_wire;\n"
    "void main() {\n"
    "    gl_FragColor = mix(vec4(v_color, 1.0), vec4(0.0, 0.0, 0.0, 1.0), u_wire);\n"
    "}\n";

// // -------------------------------------------------------
// // Cube geometry
// // -------------------------------------------------------

/// 8 vertices: position (xyz) and color (rgb), interleaved. Stride = 24 bytes.
static const float cCubeVerts[] = {
//  x      y      z      r     g     b
   -0.5f, -0.5f, -0.5f,  1.0f, 0.0f, 0.0f, // 0 red
    0.5f, -0.5f, -0.5f,  1.0f, 1.0f, 0.0f, // 1 yellow
    0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 0.0f, // 2 green
   -0.5f,  0.5f, -0.5f,  0.0f, 1.0f, 1.0f, // 3 cyan
   -0.5f, -0.5f,  0.5f,  0.0f, 0.0f, 1.0f, // 4 blue
    0.5f, -0.5f,  0.5f,  1.0f, 0.0f, 1.0f, // 5 magenta
    0.5f,  0.5f,  0.5f,  1.0f, 1.0f, 1.0f, // 6 white
   -0.5f,  0.5f,  0.5f,  1.0f, 0.5f, 0.0f, // 7 orange
};

/// 36 indices: two triangles per face × 6 faces.
/// Winding is reversed (2nd and 3rd verts swapped) to compensate for the Y flip
/// in cMvp, which would otherwise invert the perceived winding order.
static const uint16_t cCubeIdx[] = {
    4, 6, 5,   4, 7, 6, // +z face
    0, 1, 2,   0, 2, 3, // -z face
    0, 7, 3,   0, 4, 7, // -x face
    1, 6, 5,   1, 2, 6, // +x face
    3, 6, 7,   3, 2, 6, // +y face
    0, 5, 4,   0, 1, 5, // -y face
};

/// 24 indices: the 12 edges of the cube, each as a GL_LINES pair.
static const uint16_t cEdgeIdx[] = {
    0,1, 1,2, 2,3, 3,0, // back face edges
    4,5, 5,6, 6,7, 7,4, // front face edges
    0,4, 1,5, 2,6, 3,7, // connecting edges
};

/*
 * Pre-computed MVP: camera at (2, 1.5, 2) looking at origin, 45° FOV, 1:1 aspect,
 * near=0.1, far=10. Column-major float[16]. Derived offline: MVP = P * lookAt(V).
 *
 * Y row (index [1] in each column) is negated so the scene renders inverted in the
 * framebuffer. glReadPixels reads bottom-to-top, so the top of the image ends up
 * at the start of the pixel buffer — matching the top-down row order of a BMP with
 * negative biHeight. No CPU flip, no header tricks.
 */
static const float cMvp[16] = {
     1.7069f,  0.7998f, -0.6374f, -0.6247f, // col 0  (Y row negated)
     0.0f,    -2.1320f, -0.4780f, -0.4685f, // col 1  (Y row negated)
    -1.7069f,  0.7998f, -0.6374f, -0.6247f, // col 2  (Y row negated)
     0.0f,     0.0f,    3.0646f,   3.2016f, // col 3  (Y row was 0; sign irrelevant)
};

// // -------------------------------------------------------
// // BMP helpers
// // -------------------------------------------------------

// Writes a 32-bit little-endian value without alignment assumptions.
static void write_u32(uint8_t* dst, uint32_t v) {
    dst[0] = (uint8_t)(v);
    dst[1] = (uint8_t)(v >> 8);
    dst[2] = (uint8_t)(v >> 16);
    dst[3] = (uint8_t)(v >> 24);
}

static void write_u16(uint8_t* dst, uint16_t v) {
    dst[0] = (uint8_t)(v);
    dst[1] = (uint8_t)(v >> 8);
}

/// Fills dst[0..BMP_HEADER_SIZE) with the BITMAPFILEHEADER + BITMAPV3INFOHEADER.
/// biHeight is positive (bottom-up) to match glReadPixels' natural row order.
static void write_bmp_header(uint8_t* dst, int32_t w, int32_t h) {
    uint32_t pixel_bytes = (uint32_t)(w * h * 4);
    uint32_t file_size   = (uint32_t)BMP_HEADER_SIZE + pixel_bytes;
    memset(dst, 0, BMP_HEADER_SIZE);
    dst[0] = 0x42; dst[1] = 0x4D;        // 'BM' signature
    write_u32(dst +  2, file_size);       // bfSize
    write_u32(dst + 10, BMP_HEADER_SIZE); // bfOffBits
    write_u32(dst + 14, 56);             // biSize = BITMAPV3INFOHEADER
    write_u32(dst + 18, (uint32_t)w);    // biWidth
    // Negative biHeight = top-down row order. GL renders with Y flipped (see cMvp),
    // so glReadPixels fills memory top-to-bottom, matching top-down BMP storage.
    write_u32(dst + 22, (uint32_t)(int32_t)-h); // biHeight, negative = top-down
    write_u16(dst + 26, 1);              // biPlanes
    write_u16(dst + 28, 32);             // biBitCount
    write_u32(dst + 30, 3);              // biCompression = BI_BITFIELDS
    write_u32(dst + 34, pixel_bytes);    // biSizeImage
    write_u32(dst + 38, 2835);           // biXPelsPerMeter (~72 dpi)
    write_u32(dst + 42, 2835);           // biYPelsPerMeter
    write_u32(dst + 54, 0x000000FFu);    // RedMask
    write_u32(dst + 58, 0x0000FF00u);    // GreenMask
    write_u32(dst + 62, 0x00FF0000u);    // BlueMask
    write_u32(dst + 66, 0xFF000000u);    // AlphaMask
}

// // -------------------------------------------------------
// // Shader helpers
// // -------------------------------------------------------

static GLuint compile_shader(GLenum type, const char* src) {
    GLuint sh = glCreateShader(type);
    glShaderSource(sh, 1, &src, NULL);
    glCompileShader(sh);
    return sh;
}

static GLuint link_program(const char* vert, const char* frag) {
    GLuint vs   = compile_shader(GL_VERTEX_SHADER,   vert);
    GLuint fs   = compile_shader(GL_FRAGMENT_SHADER, frag);
    GLuint prog = glCreateProgram();
    glAttachShader(prog, vs);
    glAttachShader(prog, fs);
    // Bind attribute locations before linking so VAO setup can use fixed indices.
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
    s.width    = width;
    s.height   = height;
    s.bmp_size = BMP_HEADER_SIZE + width * height * 4;

    #ifdef __EMSCRIPTEN__
    EmscriptenWebGLContextAttributes attrs;
    emscripten_webgl_init_context_attributes(&attrs);
    attrs.alpha              = EM_TRUE;
    attrs.depth              = EM_TRUE;
    attrs.antialias          = EM_FALSE;
    attrs.majorVersion       = 2; // WebGL 2 = GLES 3.0
    attrs.preserveDrawingBuffer = EM_TRUE;
    s.ctx = emscripten_webgl_create_context("#canvas", &attrs);
    if (s.ctx <= 0) return -1;
    emscripten_webgl_make_context_current(s.ctx);
    #else
    if (GLHeadless_InitializeWithSurface(&s.gl,
                GLHEADLESS_VERSION(3, 3), width, height) != 0)
        return -1;
    load_gl_procs();
    #endif

    s.prog  = link_program(cVertSrc, cFragSrc);
    s.u_mvp = glGetUniformLocation(s.prog, "u_mvp");
    s.u_wire = glGetUniformLocation(s.prog, "u_wire");

    // VAO + VBO (interleaved positions and colors) + face EBO.
    glGenVertexArrays(1, &s.vao);
    glBindVertexArray(s.vao);

    glGenBuffers(1, &s.vbo);
    glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
    glBufferData(GL_ARRAY_BUFFER, (GLsizeiptr)sizeof(cCubeVerts), cCubeVerts, GL_STATIC_DRAW);

    glGenBuffers(1, &s.ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s.ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)sizeof(cCubeIdx), cCubeIdx, GL_STATIC_DRAW);

    // a_pos @ location 0, a_color @ location 1. Stride = 24 bytes (6 floats).
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 24, (const void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 24, (const void*)12);
    glEnableVertexAttribArray(1);

    glBindVertexArray(0);

    // Wire VAO: same VBO and vertex attribs, but edge_ebo as the element buffer.
    // Using a separate VAO avoids mutating s.vao's stored EBO during the wire pass.
    glGenBuffers(1, &s.edge_ebo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s.edge_ebo);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, (GLsizeiptr)sizeof(cEdgeIdx), cEdgeIdx, GL_STATIC_DRAW);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);

    glGenVertexArrays(1, &s.wire_vao);
    glBindVertexArray(s.wire_vao);
    glBindBuffer(GL_ARRAY_BUFFER, s.vbo);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, s.edge_ebo);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 24, (const void*)0);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 24, (const void*)12);
    glEnableVertexAttribArray(1);
    glBindVertexArray(0);

    // Offscreen FBO: RGBA color texture + 16-bit depth renderbuffer.
    glGenTextures(1, &s.color_tex);
    glBindTexture(GL_TEXTURE_2D, s.color_tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, width, height, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, NULL);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, 0);

    glGenRenderbuffers(1, &s.depth_rbo);
    glBindRenderbuffer(GL_RENDERBUFFER, s.depth_rbo);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT16, width, height);
    glBindRenderbuffer(GL_RENDERBUFFER, 0);

    glGenFramebuffers(1, &s.fbo);
    glBindFramebuffer(GL_FRAMEBUFFER, s.fbo);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0,
                           GL_TEXTURE_2D, s.color_tex, 0);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT,
                              GL_RENDERBUFFER, s.depth_rbo);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    s.bmp_buf = (uint8_t*)malloc((size_t)s.bmp_size);
    if (!s.bmp_buf) return -1;

    return 0;
}

WEAVEFFI_PUBLIC void weaveffi_cube_finalize(weaveffi_error* out_err) {
    (void)out_err;
    free(s.bmp_buf);
    s.bmp_buf = NULL;
    glDeleteFramebuffers(1,  &s.fbo);
    glDeleteRenderbuffers(1, &s.depth_rbo);
    glDeleteTextures(1,      &s.color_tex);
    glDeleteBuffers(1,       &s.vbo);
    glDeleteBuffers(1,       &s.ebo);
    glDeleteBuffers(1,       &s.edge_ebo);
    glDeleteVertexArrays(1,  &s.wire_vao);
    glDeleteVertexArrays(1,  &s.vao);
    glDeleteProgram(s.prog);
    #ifdef __EMSCRIPTEN__
    emscripten_webgl_destroy_context(s.ctx);
    s.ctx = 0;
    #else
    GLHeadless_Finalize(&s.gl);
    #endif
}

WEAVEFFI_PUBLIC const uint8_t* weaveffi_cube_render_bmp(
        size_t* out_len, weaveffi_error* out_err) {
    (void)out_err;

    glBindFramebuffer(GL_FRAMEBUFFER, s.fbo);
    glViewport(0, 0, s.width, s.height);
    glEnable(GL_DEPTH_TEST);
    glClearColor(0.15f, 0.15f, 0.15f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glUseProgram(s.prog);
    glUniformMatrix4fv(s.u_mvp, 1, GL_FALSE, cMvp);

    // Pass 1: filled faces with vertex colors.
    glDepthFunc(GL_LESS);
    glUniform1f(s.u_wire, 0.0f);
    glBindVertexArray(s.vao);
    glDrawElements(GL_TRIANGLES, 36, GL_UNSIGNED_SHORT, NULL);

    // Pass 2: wireframe edges in black.
    // GL_LEQUAL so edges at the same depth as faces are not clipped.
    glDepthFunc(GL_LEQUAL);
    glUniform1f(s.u_wire, 1.0f);
    glBindVertexArray(s.wire_vao); // owns edge_ebo; switching VAO avoids mutating s.vao
    glDrawElements(GL_LINES, 24, GL_UNSIGNED_SHORT, NULL);
    glBindVertexArray(0);

    // glReadPixels fills rows bottom-to-top; positive biHeight in the BMP header
    // also means bottom-up, so no CPU-side flip is needed.
    glReadPixels(0, 0, s.width, s.height,
                 GL_RGBA, GL_UNSIGNED_BYTE,
                 s.bmp_buf + BMP_HEADER_SIZE);
    write_bmp_header(s.bmp_buf, s.width, s.height);

    glBindFramebuffer(GL_FRAMEBUFFER, 0);

    *out_len = (size_t)s.bmp_size;
    return s.bmp_buf;
}

// // -------------------------------------------------------
// // WeaveFFI ABI stubs
// // -------------------------------------------------------

// weaveffi_free_bytes is a no-op: bmp_buf is pre-allocated and lives until finalize.
WEAVEFFI_PUBLIC void weaveffi_free_bytes(uint8_t* ptr, size_t len) { (void)ptr; (void)len; }
WEAVEFFI_PUBLIC void weaveffi_error_clear(weaveffi_error* err) { (void)err; }
WEAVEFFI_PUBLIC void weaveffi_free_string(const char* ptr) { (void)ptr; }

WEAVEFFI_PUBLIC weaveffi_cancel_token* weaveffi_cancel_token_create(void) { return NULL; }
WEAVEFFI_PUBLIC void weaveffi_cancel_token_cancel(weaveffi_cancel_token* t) { (void)t; }
WEAVEFFI_PUBLIC bool weaveffi_cancel_token_is_cancelled(const weaveffi_cancel_token* t) {
    (void)t; return false;
}
WEAVEFFI_PUBLIC void weaveffi_cancel_token_destroy(weaveffi_cancel_token* t) { (void)t; }
