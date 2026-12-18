/*
 * One place to pull in OpenGL, whatever the platform:
 *   - macOS:       OpenGL 3.3+ core profile (gl3.h)
 *   - Emscripten:  OpenGL ES 3.0 (WebGL2)
 *   - other:       desktop GL via SDL_opengl.h with extension prototypes
 *                  (fine on Linux; Windows would need a loader such as glad)
 */
#ifndef GUARD_GLHEADERS_H
#define GUARD_GLHEADERS_H

#if defined(__APPLE__)
	#define GL_SILENCE_DEPRECATION
	#include <OpenGL/gl3.h>
#elif defined(__EMSCRIPTEN__)
	#include <GLES3/gl3.h>
#else
	#define GL_GLEXT_PROTOTYPES 1
	#include "SDL2/SDL_opengl.h"
#endif

#endif
