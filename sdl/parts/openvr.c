/* Windows inside of virtual reality. On Linux, SDL calls EGL there as if it were a part of the
   program. Not every system has it, so this finds it when it is needed, as SDL does elsewhere. */

#include "SDL_internal.h"

#ifdef SDL_VIDEO_DRIVER_OPENVR

#ifdef SDL_PLATFORM_LINUX
#include "../src/video/SDL_sysvideo.h"
#include "../src/video/SDL_egl_c.h"

#define FIND_EGL(type, name) ((type)SDL_EGL_GetProcAddress(#name))
#define eglBindAPI(...) FIND_EGL(PFNEGLBINDAPIPROC, eglBindAPI)(__VA_ARGS__)
#define eglCreateContext(...) FIND_EGL(PFNEGLCREATECONTEXTPROC, eglCreateContext)(__VA_ARGS__)
#define eglGetDisplay(...) FIND_EGL(PFNEGLGETDISPLAYPROC, eglGetDisplay)(__VA_ARGS__)
#define eglGetError() FIND_EGL(PFNEGLGETERRORPROC, eglGetError)()
#define eglInitialize(...) FIND_EGL(PFNEGLINITIALIZEPROC, eglInitialize)(__VA_ARGS__)
#define eglMakeCurrent(...) FIND_EGL(PFNEGLMAKECURRENTPROC, eglMakeCurrent)(__VA_ARGS__)
#define eglTerminate(...) FIND_EGL(PFNEGLTERMINATEPROC, eglTerminate)(__VA_ARGS__)
#endif

#include "../src/video/openvr/SDL_openvrvideo.c"

#endif
