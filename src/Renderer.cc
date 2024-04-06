/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * Renderer.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 31 October 2005
 * Version: 1.0
 *
 */

#include <cstdlib>
#include <iostream>
#include <vector>
#include <libxml++/libxml++.h>
#include "SDL2/SDL.h"
#include "SDL_opengl.h"
#include "OpenGL/glu.h"
#include "Color.h"
#include "Point.h"
#include "Poly.h"
#include "SceneParser.h"
#include "Camera.h"
#include "Renderer.h"

using std::cout;
using std::cin;
using std::cerr;
using std::endl;
using std::vector;

Renderer::Renderer()
:
	rAngle(0.0)
{
	// Select the projection matrix for manipulation
	glMatrixMode( GL_PROJECTION );
	glLoadIdentity();
	// Set the dimensions of the frustum viewing volume
	glFrustum( -100.0, // near clipping plane left
	           100.0,  // near clipping plane right
	           -75.0,  // near clipping plane bottom
	           75.0,   // near clipping plane top
	           150.0,  // near clipping plane distance from camera
	           600.0   // far clipping plane distance from camera
	         );

	// Set the color to clear the display window with
	//             R    G    B    A
	glClearColor( 0.0, 0.0, 0.0, 1.0 );
	// Enable depth testing
	glEnable( GL_DEPTH_TEST );
	// Specify how polygons should be drawn
	glPolygonMode( GL_FRONT_AND_BACK, GL_FILL );
	// Enable lighting
	glEnable( GL_LIGHTING );
}

Renderer::~Renderer() {
	// Destroy the Polys that were allocated on the heap by the parser
	for(vector<Poly*>::size_type i = 0; i < scene.size(); ++i) {
		delete scene[i];
	}
}

int Renderer::loadScene( Glib::ustring filename ) {
	// Parse the scene description file and build the CGM
	try {
		parser.parse_file( filename );
	} catch( const xmlpp::exception& ex ) {
		cerr << "libxml++ exception: " << ex.what() << endl;
		return -1;
	}
	// Get the CGM from the parser
	scene = parser.getScene();
}

void Renderer::redraw() {
	// Clear the display window
	glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );

	// Select the model view matrix for manipulation
	glMatrixMode( GL_MODELVIEW );
	// Clear the matrix
	glLoadIdentity();

	// Position the OpenGL camera
	gluLookAt( camera.getPosition().x,
	           camera.getPosition().y,
	           camera.getPosition().z,
	           camera.getLookAtPoint().x,
	           camera.getLookAtPoint().y,
	           camera.getLookAtPoint().z,
	           camera.getUpVector().x,
	           camera.getUpVector().y,
	           camera.getUpVector().z
	         );

	// Enable culling
	glEnable( GL_CULL_FACE );

	// Apply rotation around arbitrary axis
	glTranslated( rvPtOne.x, rvPtOne.y, rvPtOne.z );
	glRotated( rAngle,
	           rvPtTwo.x - rvPtOne.x,
	           rvPtTwo.y - rvPtOne.y,
	           rvPtTwo.z - rvPtOne.z
	         );
	glTranslated( -rvPtOne.x, -rvPtOne.y, -rvPtOne.z );

	// The light source
	// Directional (distant) light
    const GLfloat light0Position[] = { -50.0, 127.5, 50.0, 1.0 };
	const GLfloat light0Direction[] = { 0.5773502692,
	                                   -0.5773502692,
	                                   -0.5773502692  };
	const GLfloat black[]  = { 0.0, 0.0, 0.0, 1.0 };
	const GLfloat white[]  = { 1.0, 1.0, 1.0, 1.0 };
	const GLfloat materialShininess = 25;

	// Apply the light's attributes
	glLightfv( GL_LIGHT0, GL_POSITION, light0Position );
	glLightfv( GL_LIGHT0, GL_AMBIENT,  black );
	glLightfv( GL_LIGHT0, GL_DIFFUSE,  white );
	glLightfv( GL_LIGHT0, GL_SPECULAR, white );
	glLightfv( GL_LIGHT0, GL_SPOT_DIRECTION, light0Direction );
	glLightf( GL_LIGHT0, GL_SPOT_CUTOFF, 45.0 );
	glLightf( GL_LIGHT0, GL_SPOT_EXPONENT, 1.0 );

	// The material (will apply to all polygons)
	glMaterialfv( GL_FRONT_AND_BACK, GL_AMBIENT,  white );
	glMaterialfv( GL_FRONT_AND_BACK, GL_DIFFUSE,  white );
	glMaterialfv( GL_FRONT_AND_BACK, GL_SPECULAR, white );
	glMaterialf( GL_FRONT_AND_BACK, GL_SHININESS, materialShininess );

	// Enable the light
	glEnable( GL_LIGHT0 );

	// Draw a point where the light source is located
	/*
	glPointSize(3.0);
	glColor4fv( white );
	glBegin( GL_POINTS );
		glVertex4fv( light0Position );
	glEnd();
	*/

	// Draw each polygon in the CGM
	for(vector<Poly*>::iterator i = scene.begin(); i != scene.end(); ++i) {
		Poly *poly = *i;

		// Give OpenGL the current polygon's normal vector
		glNormal3d( poly->getNormal().x,
		            poly->getNormal().y,
		            poly->getNormal().z
		          );

		// Set the current drawing color and alpha
		glColor4d( poly->frontColor.red,
		           poly->frontColor.green,
		           poly->frontColor.blue,
		           poly->frontColor.alpha );

		if( glIsTexture( poly->getFrontTexture() ) == GL_TRUE ) {
			// Enable texturing
			glEnable( GL_TEXTURE_2D );
			// Select which texture we are working on
			glBindTexture( GL_TEXTURE_2D, poly->getFrontTexture() );
		}

		// Remove / don't draw back-facing polygons
		// In other words, if a polygon is facing forward then we see its
		// front face, and we draw the polygon with its front face color
		glCullFace( GL_BACK );

		glBegin( GL_POLYGON );
			// Give OpenGL each vertex of the current Polygon
			for(Poly::const_iterator i = poly->firstVertex();
			    i != poly->lastVertex(); ++i)
			{
				glTexCoord2d( i->s, i->t );
				glVertex3d( i->x, i->y, i->z );
			}
		glEnd();

		// Disable texturing
		glDisable( GL_TEXTURE_2D );

		// Set the current drawing color and alpha
		glColor4d( poly->backColor.red,
		           poly->backColor.green,
		           poly->backColor.blue,
		           poly->backColor.alpha );

		if( glIsTexture( poly->getBackTexture() ) == GL_TRUE ) {
			// Enable texturing
			glEnable( GL_TEXTURE_2D );
			// Select which texture we are working on
			glBindTexture( GL_TEXTURE_2D, poly->getBackTexture() );
		}

		// Remove / don't draw front-facing polygons
		// In other words, if a polygon is facing backward then we see its
		// back face, and we draw the polygon with its back face color
		glCullFace( GL_FRONT );

		glBegin( GL_POLYGON );
			// Give OpenGL each vertex of the current Polygon
			for(Poly::const_iterator i = poly->firstVertex();
			    i != poly->lastVertex(); ++i)
			{
				glTexCoord2d( i->s, i->t );
				glVertex3d( i->x, i->y, i->z );
			}
		glEnd();

		// Disable texturing
		glDisable( GL_TEXTURE_2D );
	}
}

void Renderer::setRotationVector( Point rv1, Point rv2 ) {
	this->rvPtOne = rv1;
	this->rvPtTwo = rv2;
}

void Renderer::setRotationAngle( double angle ) {
	this->rAngle = angle;
}

void Renderer::setCamera( Camera camera ) {
	this->camera = camera;
}
