#include <cstdlib>
#include <cstring>
#include <cmath>
#include <iostream>
#include <string>
#include <vector>
#include "SDL2/SDL.h"
#include "GLHeaders.h"
#include "Point.h"
#include "Renderer.h"
#include "GameTimer.h"
#ifdef __EMSCRIPTEN__
	#include <emscripten.h>
#endif

using std::cout;
using std::cerr;
using std::endl;

// Everything the per-frame function needs.  A struct (rather than locals in
// main) because a browser main loop is a callback: main() returns before the
// loop runs.
struct App {
	SDL_Window* window;
	SDL_GLContext glContext;
	Renderer* renderer;
	GameTimer timer;
	Camera camera;
	Point eye, lookAtPt, upVec;
	double rAngle;
	bool rotating;
	bool done;
	const char* screenshotPath; // optional: --screenshot out.bmp
	int frames;

	// Mouse / touch gesture state (SDL synthesizes mouse events from touch)
	bool pressed;
	bool dragged;
	int pressX, pressY;
	double yaw, pitch, radius; // camera orbit around the look-at point

	App() : window(NULL), glContext(NULL), renderer(NULL), rAngle(0),
	        rotating(true), done(false), screenshotPath(NULL), frames(0),
	        pressed(false), dragged(false), pressX(0), pressY(0),
	        yaw(0), pitch(0), radius(1) {}
};

// Place the camera on a sphere around the look-at point
static void applyOrbit( App& app ) {
	const double limit = 1.5; // just short of straight up/down
	if( app.pitch >  limit ) app.pitch =  limit;
	if( app.pitch < -limit ) app.pitch = -limit;
	Point p( app.lookAtPt.x + app.radius * std::cos( app.pitch ) * std::sin( app.yaw ),
	         app.lookAtPt.y + app.radius * std::sin( app.pitch ),
	         app.lookAtPt.z + app.radius * std::cos( app.pitch ) * std::cos( app.yaw ) );
	app.camera.setPosition( p );
	app.renderer->setCamera( app.camera );
}

static void handleEvent( App& app, const SDL_Event& event ) {
	const int tapSlop = 6; // pixels of movement before a press becomes a drag
	switch( event.type ) {
		case SDL_KEYDOWN:
			if( event.key.keysym.sym == SDLK_ESCAPE ) {
				app.done = true;
			} else if( event.key.keysym.sym == SDLK_SPACE ) {
				app.rotating = !app.rotating;
			}
			break;
		case SDL_MOUSEBUTTONDOWN:
			if( event.button.button == SDL_BUTTON_LEFT ) {
				app.pressed = true;
				app.dragged = false;
				app.pressX = event.button.x;
				app.pressY = event.button.y;
			}
			break;
		case SDL_MOUSEMOTION:
			if( app.pressed ) {
				if( !app.dragged
				    && std::abs( event.motion.x - app.pressX ) < tapSlop
				    && std::abs( event.motion.y - app.pressY ) < tapSlop ) {
					break;
				}
				app.dragged = true;
				// Drag right/down to turn the scene toward you
				app.yaw   -= event.motion.xrel * 0.01;
				app.pitch += event.motion.yrel * 0.01;
				applyOrbit( app );
			}
			break;
		case SDL_MOUSEBUTTONUP:
			if( event.button.button == SDL_BUTTON_LEFT && app.pressed ) {
				app.pressed = false;
				if( !app.dragged ) {
					app.rotating = !app.rotating; // a tap/click toggles rotation
				}
			}
			break;
		case SDL_QUIT:
			app.done = true;
			break;
		default:
			break;
	}
}

// One iteration of the main loop: input, animate, draw
static void frame( void* arg ) {
	App& app = *static_cast<App*>( arg );

	SDL_Event event;
	while( !app.done && SDL_PollEvent( &event ) ) {
		handleEvent( app, event );
	}

	// Set the (new) rotation for the scene
	if( app.rotating ) {
		// Make sure the timer is going (if the user just turned the
		// rotation back on, rotating = true but the timer is stopped)
		app.timer.start();

		// Rotate 0.5 degrees for each 0.01 s that has passed - this gives
		// us a framerate-independent rotation speed
		app.rAngle += ( app.timer.getTime() / 0.01 ) * 0.5;

		// Wrap around angles greater than 360 so the angle never gets huge
		if( app.rAngle > 360 ) {
			app.rAngle -= 360;
		}
		app.renderer->setRotationAngle( app.rAngle );

		// Reset the timer so next time around we get how much time has
		// passed since this frame
		app.timer.reset();
	} else {
		app.timer.stop();
		app.timer.reset();
	}

	// Draw the scene!  (Viewport follows the real pixel size, which on
	// high-DPI displays is larger than the 800x600 window)
	int dw, dh;
	SDL_GL_GetDrawableSize( app.window, &dw, &dh );
	glViewport( 0, 0, dw, dh );
	app.renderer->redraw();

	// Optionally save a frame to disk and quit (useful for testing)
	if( app.screenshotPath && ++app.frames == 5 ) {
		SDL_Surface* shot = SDL_CreateRGBSurfaceWithFormat( 0, dw, dh, 32, SDL_PIXELFORMAT_RGBA32 );
		std::vector<unsigned char> px( (size_t)dw * dh * 4 );
		glReadPixels( 0, 0, dw, dh, GL_RGBA, GL_UNSIGNED_BYTE, px.data() );
		for( int y = 0; y < dh; ++y ) { // flip vertically
			memcpy( (unsigned char*)shot->pixels + (size_t)y * shot->pitch,
			        &px[(size_t)( dh - 1 - y ) * dw * 4], (size_t)dw * 4 );
		}
		SDL_SaveBMP( shot, app.screenshotPath );
		SDL_FreeSurface( shot );
		app.done = true;
	}

	// Flip the back buffer to the primary
	SDL_GL_SwapWindow( app.window );
}

int main( int argc, char* argv[] ) {
	App app;

	// Read in the path to the XML scene description file
	std::string filename;
	for( int i = 2; i + 1 < argc; ++i ) {
		if( std::string( argv[i] ) == "--screenshot" ) {
			app.screenshotPath = argv[i + 1];
		}
	}
	if( argc > 1 ) {
		filename = argv[1];
	} else {
#ifdef __EMSCRIPTEN__
		filename = "scenes/house.xml";
#else
		cout << "You must specify a scene file on the command line" << endl;
		return -1;
#endif
	}

	// Scene rotation axis (through rv1 and rv2), initial angle, and camera.
	// (These used to be typed in at a prompt; see README.)
	Point rv1( 55, 55, -92.5 ), rv2( 56, 56.5, -92.5 );
	app.rAngle = 15;
	app.eye      = Point( 55, 55, 300 );
	app.lookAtPt = Point( 55, 55, -92.5 );
	app.upVec    = Point( 0, 1, 0 );
	app.camera = Camera( app.eye, app.lookAtPt, app.upVec );
	{
		double dx = app.eye.x - app.lookAtPt.x;
		double dy = app.eye.y - app.lookAtPt.y;
		double dz = app.eye.z - app.lookAtPt.z;
		app.radius = std::sqrt( dx*dx + dy*dy + dz*dz );
		app.yaw    = std::atan2( dx, dz );
		app.pitch  = std::asin( dy / app.radius );
	}

	// Initialize SDL
	if ( SDL_Init(SDL_INIT_VIDEO) == -1 ) {
		cerr << "Failed to initialize SDL: " << SDL_GetError() << endl;
		return -1;
	}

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

	// Create the OpenGL window
	app.window = SDL_CreateWindow( "Lab 4",
	                               SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED,
	                               800, 600,
	                               SDL_WINDOW_OPENGL | SDL_WINDOW_ALLOW_HIGHDPI );
	if ( app.window == NULL ) {
		cerr << "Can't set OpenGL mode: " << SDL_GetError() << endl;
		SDL_Quit();
		return -1;
	}

	// SDL2 requires an explicit OpenGL context
	app.glContext = SDL_GL_CreateContext( app.window );
	if ( app.glContext == NULL ) {
		cerr << "Can't create OpenGL context: " << SDL_GetError() << endl;
		SDL_DestroyWindow( app.window );
		SDL_Quit();
		return -1;
	}
	SDL_GL_SetSwapInterval( 1 ); // vsync

	// Create and initialize the scene renderer.  Heap-allocated so it lives
	// as long as the (possibly asynchronous) main loop.
	app.renderer = new Renderer();
	if( app.renderer->loadScene( filename ) == -1 ) {
		cerr << "Could not load scene description." << endl;
		return -1;
	}
	app.renderer->setRotationVector( rv1, rv2 );
	app.renderer->setRotationAngle( app.rAngle );
	app.renderer->setCamera( app.camera );

#ifdef __EMSCRIPTEN__
	// Hand control to the browser: frame() is called once per animation
	// frame (fps = 0 means use requestAnimationFrame) and main() returns.
	// With simulate_infinite_loop = 1 the stack is kept alive for `app`.
	emscripten_set_main_loop_arg( frame, &app, 0, 1 );
#else
	while( !app.done ) {
		frame( &app );
	}
	delete app.renderer;
	SDL_GL_DeleteContext( app.glContext );
	SDL_DestroyWindow( app.window );
	SDL_Quit();
#endif
	return 0;
}
