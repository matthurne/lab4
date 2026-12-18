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
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT );
	glTexParameteri( GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT );

	// Convert whatever the file held (RGB, RGBA, palette...) to tightly
	// packed RGBA so the upload below is always correct
	SDL_Surface *rgba = SDL_ConvertSurfaceFormat( image, SDL_PIXELFORMAT_RGBA32, 0 );
	SDL_FreeSurface( image );
	if( rgba == NULL ) {
		cerr << "Texture image could not be converted: " << SDL_GetError() << endl;
		glDeleteTextures( 1, &glTexture );
		return 0;
	}

	// RGBA32 pixels are 4 bytes each, so rows are 4-byte aligned
	glPixelStorei( GL_UNPACK_ALIGNMENT, 4 );

	// Load the texture data into video memory
	glTexImage2D( GL_TEXTURE_2D, 0, GL_RGBA, rgba->w, rgba->h, 0,
	              GL_RGBA, GL_UNSIGNED_BYTE, rgba->pixels );

	// Detailed textures shimmer (moire) when shrunk on screen without mipmaps
	glGenerateMipmap( GL_TEXTURE_2D );

	// We don't need this anymore
	SDL_FreeSurface( rgba );

	return glTexture;
}
