/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/main.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 31 October 2005
 * Version: 1.0
 *
 */

#include <cstdlib>
#include <iostream>
#include "SDL.h"
#include "SDL_opengl.h"
#include "Point.h"
#include "Renderer.h"
#include "GameTimer.h"

using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::freopen;

int main( int argc, char* argv[] ) {
	// Read in the path to the XML scene description file
	Glib::ustring filename;
	if( argc > 1 ) {
		filename = argv[1];
	} else {
		cout << "You must specify a scene file on the command line" << endl;
		return -1;
	}

	// Input the arbitrary rotation vector and angle
	Point rv1, rv2;
	double rAngle;
	cout <<
	       "Enter scene rotation vector (x1 y1 z1): ";

	cin >> rv1.x >> rv1.y >> rv1.z;
	cout <<
	       "Enter scene rotation vector (x2 y2 z2): ";

	cin >> rv2.x >> rv2.y >> rv2.z;
	cout << "Enter scene rotation angle (in degrees): ";
	cin >> rAngle;

	// Input initial camera position and look-at-point
	Point eye, lookAtPt, upVec;
	cout << "Enter camera's initial position (x y z): ";
	cin >> eye.x >> eye.y >> eye.z;
	cout << "Enter camera's initial look-at point (x y z): ";
	cin >> lookAtPt.x >> lookAtPt.y >> lookAtPt.z;
	cout << "Enter camera's initial up vector (x y z): ";
	cin >> upVec.x >> upVec.y >> upVec.z;
	Camera camera( eye, lookAtPt, upVec );

	// Initialize SDL
	if ( SDL_Init(SDL_INIT_VIDEO) == -1 ) {
		cerr << "Failed to initialize SDL: " << SDL_GetError() << endl;
		return -1;
	}

	// Tell SDL what kind of OpenGL surface we want.
	// Either we'll get a surface at least as "good" as what we ask for, or
	// SDL_SetVideoMode() will fail
	SDL_GL_SetAttribute( SDL_GL_RED_SIZE,     8 );
	SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE,   8 );
	SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE,    8 );
	SDL_GL_SetAttribute( SDL_GL_ALPHA_SIZE,   8 );
	SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1 );

	// Set the window caption and icon
	SDL_WM_SetCaption( "CSC487 - Lab 4", NULL );

	// Create the OpenGL surface
	SDL_Surface* screen = SDL_SetVideoMode( 800, 600, 0, SDL_OPENGL );
	if ( screen == NULL ) {
    	cerr << "Can't set OpenGL mode: " << SDL_GetError() << endl;
    	SDL_Quit();
    	return -1;
	}

	// Create and initialize the scene renderer
	Renderer renderer;
	if( renderer.loadScene( filename ) == -1 ) {
		cerr << "Could not load scene description." << endl;
		return -1;
	}

	// Give the renderer the rotation and camera settings to draw the scene
	// with
	renderer.setRotationVector( rv1, rv2 );
	renderer.setRotationAngle( rAngle );
	renderer.setCamera( camera );

	// The main program loop
	bool done = false;
	SDL_Event event;
	bool rotating = true;
	GameTimer timer;
	while( !done ) {
		// Get and process any and all events on the event queue
		while( !done && SDL_PollEvent( &event ) ) {
			switch( event.type ) {
				case SDL_KEYDOWN:
					switch( event.key.keysym.sym ) {
						case SDLK_ESCAPE:
							done = true;
							break;
						case SDLK_SPACE:
							rotating = !rotating;
							break;
						default:
							break;
					}
					break;
				case SDL_QUIT:
					done = true;
					break;
				default:
					break;
			}
		}

		// Set the (new) rotation for the scene and redraw
		if(rotating) {
			// Make sure the timer is going (if the user just turned the
			// rotation back on, rotating = true but the timer is stopped so
			// it needs to be started that way the scene will be rotated the
			// next time through the main loop...
			timer.start();

			// Rotate 0.5 degrees for each millisecond that has passed - this
			// gives us a framerate-independent rotatation speed
			rAngle += (timer.getTime() / 0.01) * 0.5;

			// Wrap around angles greater than 360 - this is just to avoid
			// the possibility of the angle getting so large that the variable
			// can't hold it properly
			if(rAngle > 360) {
				rAngle -= 360;
			}

			// Apply the rotation
			renderer.setRotationAngle( rAngle );

			// Reset the timer to 0 so that next time around we'll get how
			// much time has passed since the last time the scene was drawn
			timer.reset();
		} else {
			// The rotation is turned off, so we should make sure the timer
			// is off too
			timer.stop();
			timer.reset();
		}

		// Draw the scene!
		renderer.redraw();
		
		// Flush the OpenGL pipeline
		glFlush();

		// Flip the back buffer to the primary
		SDL_GL_SwapBuffers();
	}

	// Cleanup and exit
	SDL_Quit();
	return 0;
}
