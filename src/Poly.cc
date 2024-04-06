/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Poly.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 1 November 2005
 * Version: 1.0
 *
 */

#include <cstdlib>
#include <iostream>
#include <string>
#include "SDL2/SDL.h"
#include "SDL2/SDL_image.h"
#include "Point.h"
#include "Poly.h"

using std::string;
using std::cout;
using std::cerr;
using std::endl;

Poly::Poly()
:
	frontTexture(0),
	backTexture(0)
{
}

Poly::~Poly() {
	// Delete any textures for this Poly from OpenGL video memory
	if( glIsTexture( frontTexture ) == GL_TRUE ) {
		glDeleteTextures( 1, &frontTexture );
	}
	if( glIsTexture( backTexture ) == GL_TRUE ) {
		glDeleteTextures( 1, &backTexture );
	}
}

void Poly::addVertex(Point pt) {
	vertex.push_back(pt);
}

void Poly::setFrontTexture(string filename) {
	frontTexture = loadTexture( filename );
}

void Poly::setBackTexture(string filename) {
	backTexture = loadTexture( filename );
}

GLuint Poly::loadTexture( string filename ) {
	// Load the image file
	SDL_Surface *image = IMG_Load( filename.c_str() );
	if( image == NULL ) {
		cerr << "Texture image could not be loaded: "
		     << IMG_GetError()
		     << endl;
		return 0;
	}

	// Get a free identifier for the texture
	GLuint glTexture;
	glGenTextures(1, &glTexture);

	// Select the texture to use
	glBindTexture( GL_TEXTURE_2D, glTexture );

	// Set texture filtering, clamping/repeating options
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT );

	// Set texture drawing mode
	glTexEnvf( GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE );

	// Load the texture data into video memory
	glTexImage2D(    GL_TEXTURE_2D, // target
	                             0, // level of detail (used for textures
	                                //    with multiple resolutions)
	                        GL_RGB, // internal format (the number of color
	                                //    components in the texture)
	                      image->w, // width
	                      image->h, // height
	                             0, // border width (0 or 1)
	                        GL_RGB, // format of image data (RGB, RGBA...etc)
	              GL_UNSIGNED_BYTE, // type of image data
	                 image->pixels  // pixels (also known as texels)
	            );

	// We don't need this anymore
	SDL_FreeSurface( image );

	return glTexture;
}
