#include <cstdlib>
#include <iostream>
#include <string>
#include <cstring>
#include <vector>
#include "SDL2/SDL.h"
#include "GLHeaders.h"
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
	std::string filename;
	const char* screenshotPath = NULL; // optional: --screenshot out.bmp
	for( int i = 2; i + 1 < argc; ++i ) {
		if( std::string( argv[i] ) == "--screenshot" ) {
			screenshotPath = argv[i + 1];
		}
	}
	if( argc > 1 ) {
		filename = argv[1];
	} else {
		cout << "You must specify a scene file on the command line" << endl;
		return -1;
	}

	// Input the arbitrary rotation vector and angle
	Point rv1, rv2;
	double rAngle;
	// cout <<
	//        "Enter scene rotation vector (x1 y1 z1): ";

	// cin >> rv1.x >> rv1.y >> rv1.z;

	rv1.x = 55;
	rv1.y = 55;
	rv1.z = -92.5;

	// cout <<
	//        "Enter scene rotation vector (x2 y2 z2): ";

	// cin >> rv2.x >> rv2.y >> rv2.z;
	
	rv2.x = 56;
	rv2.y = 56.5;
	rv2.z = -92.5;
	
	// cout << "Enter scene rotation angle (in degrees): ";
	// cin >> rAngle;

	rAngle = 15;

	// Input initial camera position and look-at-point
	Point eye, lookAtPt, upVec;
	
	// cout << "Enter camera's initial position (x y z): ";
	// cin >> eye.x >> eye.y >> eye.z;
	
	eye.x = 55;
	eye.y = 55;
	eye.z = 300;
	
	// cout << "Enter camera's initial look-at point (x y z): ";
	// cin >> lookAtPt.x >> lookAtPt.y >> lookAtPt.z;
	
	lookAtPt.x = 55;
	lookAtPt.y = 55;
	lookAtPt.z = -92.5;

	// cout << "Enter camera's initial up vector (x y z): ";
	// cin >> upVec.x >> upVec.y >> upVec.z;
	
	upVec.x = 0;
	upVec.y = 1;
	upVec.z = 0;
	
	Camera camera( eye, lookAtPt, upVec );

	// Initialize SDL
	if ( SDL_Init(SDL_INIT_VIDEO) == -1 ) {
		cerr << "Failed to initialize SDL: " << SDL_GetError() << endl;
		return -1;
	}

	// Tell SDL what kind of OpenGL surface we want.
	// Either we'll get a surface at least as "good" as what we ask for, or
	// SDL_SetVideoMode() will fail
	// SDL_GL_SetAttribute( SDL_GL_RED_SIZE,     8 );
	// SDL_GL_SetAttribute( SDL_GL_GREEN_SIZE,   8 );
	// SDL_GL_SetAttribute( SDL_GL_BLUE_SIZE,    8 );
	// SDL_GL_SetAttribute( SDL_GL_ALPHA_SIZE,   8 );
	// SDL_GL_SetAttribute( SDL_GL_DOUBLEBUFFER, 1 );

	// Ask for a modern GL context: OpenGL 3.3 core on desktop, OpenGL ES 3.0
	// (WebGL2) when built with Emscripten
#ifdef __EMSCRIPTEN__
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_ES );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 3 );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 0 );
#else
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_PROFILE_MASK, SDL_GL_CONTEXT_PROFILE_CORE );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MAJOR_VERSION, 3 );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_MINOR_VERSION, 3 );
	SDL_GL_SetAttribute( SDL_GL_CONTEXT_FLAGS, SDL_GL_CONTEXT_FORWARD_COMPATIBLE_FLAG );
#endif
	SDL_GL_SetAttribute( SDL_GL_DEPTH_SIZE, 24 );

	// Create the OpenGL surface
	SDL_Window *screen = SDL_CreateWindow("Lab 4",
                          SDL_WINDOWPOS_UNDEFINED,
                          SDL_WINDOWPOS_UNDEFINED,
                          800, 600,
                          SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI);

	if ( screen == NULL ) {
    	cerr << "Can't set OpenGL mode: " << SDL_GetError() << endl;
    	SDL_Quit();
    	return -1;
	}

	// SDL2 requires an explicit OpenGL context; without one every gl* call
	// is a no-op and the window stays blank.
	SDL_GLContext glContext = SDL_GL_CreateContext( screen );
	if ( glContext == NULL ) {
		cerr << "Can't create OpenGL context: " << SDL_GetError() << endl;
		SDL_DestroyWindow( screen );
		SDL_Quit();
		return -1;
	}
	SDL_GL_SetSwapInterval( 1 ); // vsync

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
	int frames = 0;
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

		// Draw the scene!  (Viewport follows the real pixel size, which on
		// high-DPI displays is larger than the 800x600 window)
		int dw, dh;
		SDL_GL_GetDrawableSize( screen, &dw, &dh );
		glViewport( 0, 0, dw, dh );
		renderer.redraw();

		// Optionally save a frame to disk and quit (useful for testing)
		if( screenshotPath && ++frames == 5 ) {
			int w, h;
			SDL_GL_GetDrawableSize( screen, &w, &h );
			SDL_Surface* shot = SDL_CreateRGBSurfaceWithFormat( 0, w, h, 32, SDL_PIXELFORMAT_RGBA32 );
			std::vector<unsigned char> px( (size_t)w * h * 4 );
			glReadPixels( 0, 0, w, h, GL_RGBA, GL_UNSIGNED_BYTE, px.data() );
			for( int y = 0; y < h; ++y ) { // flip vertically
				memcpy( (unsigned char*)shot->pixels + (size_t)y * shot->pitch,
				        &px[(size_t)(h - 1 - y) * w * 4], (size_t)w * 4 );
			}
			SDL_SaveBMP( shot, screenshotPath );
			SDL_FreeSurface( shot );
			done = true;
		}

		// Flip the back buffer to the primary
		SDL_GL_SwapWindow(screen);
	}

	// Cleanup and exit
	SDL_GL_DeleteContext( glContext );
	SDL_DestroyWindow( screen );
	SDL_Quit();
	return 0;
}
