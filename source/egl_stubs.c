/**
 * @file egl_stubs.c
 * @brief EGL stub implementations for Switch SDL2
 *
 * The Switch SDL2 port was compiled with EGL code that won't be used
 * at runtime (the deko3d backend is used instead). These stubs satisfy
 * the linker without pulling in the full Mesa/nouveau dependency chain.
 */

#include <stddef.h>

// --- EGL types (minimal) ---
typedef unsigned int EGLBoolean;
typedef int EGLint;
typedef void* EGLDisplay;
typedef void* EGLConfig;
typedef void* EGLContext;
typedef void* EGLSurface;
typedef long long EGLAttrib;

#define EGL_FALSE 0
#define EGL_TRUE  1

// --- EGL stubs ---
EGLDisplay eglGetDisplay(void* native_display) {
    (void)native_display;
    return NULL;
}

EGLDisplay eglGetPlatformDisplay(unsigned int platform, void* native_display,
                                  const EGLAttrib* attrib_list) {
    (void)platform; (void)native_display; (void)attrib_list;
    return NULL;
}

EGLBoolean eglInitialize(EGLDisplay dpy, EGLint* major, EGLint* minor) {
    (void)dpy; (void)major; (void)minor;
    return EGL_FALSE;
}

EGLBoolean eglTerminate(EGLDisplay dpy) {
    (void)dpy;
    return EGL_FALSE;
}

void* eglGetProcAddress(const char* procname) {
    (void)procname;
    return NULL;
}

EGLBoolean eglChooseConfig(EGLDisplay dpy, const EGLint* attrib_list,
                            EGLConfig* configs, EGLint config_size,
                            EGLint* num_config) {
    (void)dpy; (void)attrib_list; (void)configs; (void)config_size; (void)num_config;
    return EGL_FALSE;
}

EGLBoolean eglGetConfigAttrib(EGLDisplay dpy, EGLConfig config,
                               EGLint attribute, EGLint* value) {
    (void)dpy; (void)config; (void)attribute; (void)value;
    return EGL_FALSE;
}

EGLContext eglCreateContext(EGLDisplay dpy, EGLConfig config,
                             EGLContext share_context, const EGLint* attrib_list) {
    (void)dpy; (void)config; (void)share_context; (void)attrib_list;
    return NULL;
}

EGLBoolean eglDestroyContext(EGLDisplay dpy, EGLContext ctx) {
    (void)dpy; (void)ctx;
    return EGL_FALSE;
}

EGLSurface eglCreatePbufferSurface(EGLDisplay dpy, EGLConfig config,
                                    const EGLint* attrib_list) {
    (void)dpy; (void)config; (void)attrib_list;
    return NULL;
}

EGLSurface eglCreateWindowSurface(EGLDisplay dpy, EGLConfig config,
                                   void* native_window, const EGLint* attrib_list) {
    (void)dpy; (void)config; (void)native_window; (void)attrib_list;
    return NULL;
}

EGLBoolean eglDestroySurface(EGLDisplay dpy, EGLSurface surface) {
    (void)dpy; (void)surface;
    return EGL_FALSE;
}

EGLBoolean eglMakeCurrent(EGLDisplay dpy, EGLSurface draw,
                           EGLSurface read, EGLContext ctx) {
    (void)dpy; (void)draw; (void)read; (void)ctx;
    return EGL_FALSE;
}

EGLBoolean eglSwapBuffers(EGLDisplay dpy, EGLSurface surface) {
    (void)dpy; (void)surface;
    return EGL_FALSE;
}

EGLBoolean eglSwapInterval(EGLDisplay dpy, EGLint interval) {
    (void)dpy; (void)interval;
    return EGL_FALSE;
}

EGLBoolean eglWaitNative(EGLint engine) {
    (void)engine;
    return EGL_FALSE;
}

EGLBoolean eglWaitGL(void) {
    return EGL_FALSE;
}

EGLBoolean eglBindAPI(unsigned int api) {
    (void)api;
    return EGL_FALSE;
}

unsigned int eglQueryAPI(void) {
    return 0;
}

const char* eglQueryString(EGLDisplay dpy, EGLint name) {
    (void)dpy; (void)name;
    return NULL;
}

EGLint eglGetError(void) {
    return 0;
}
