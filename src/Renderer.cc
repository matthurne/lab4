/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * Renderer.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 31 October 2005
 * Version: 1.0
 *
 * Modernized: the fixed-function pipeline (glBegin/glEnd, glFrustum, GLU,
 * glLight*, glMaterial*) is replaced by one small shader program, a vertex
 * buffer and hand-built matrices, so the same code runs on desktop OpenGL 3.3
 * core and on OpenGL ES 3.0 / WebGL2.  The shader reproduces the old lighting
 * model (one positional spotlight, per-vertex Gouraud shading, white
 * material, GL_MODULATE texturing).
 */

#include <cstdlib>
#include <iostream>
#include <string>
#include <vector>
#include "SDL2/SDL.h"
#include "GLHeaders.h"
#include "Mat4.h"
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
using std::string;
using std::vector;

#ifdef __EMSCRIPTEN__
	#define GLSL_VERSION "#version 300 es\nprecision highp float;\n"
#else
	#define GLSL_VERSION "#version 330 core\n"
#endif

static const char* VERTEX_SRC = GLSL_VERSION R"(
layout(location = 0) in vec3 aPos;
layout(location = 1) in vec3 aNormal;
layout(location = 2) in vec2 aUV;

uniform mat4 uProj;
uniform mat4 uMV;
uniform vec3 uLightPos;   // object space
uniform vec3 uLightDir;   // object space spot direction

out vec3 vLit;
out vec2 vUV;

void main() {
	vec4 viewPos = uMV * vec4(aPos, 1.0);
	// The model-view matrix is rigid (rotation + translation), so the upper
	// 3x3 transforms normals correctly.
	vec3 n = normalize(mat3(uMV) * aNormal);

	vec3 lightEye = (uMV * vec4(uLightPos, 1.0)).xyz;
	vec3 spotDir  = normalize(mat3(uMV) * uLightDir);
	vec3 L = normalize(lightEye - viewPos.xyz);

	// Spotlight: 45 degree cutoff, exponent 1
	float spotCos = dot(-L, spotDir);
	float spot = spotCos >= cos(radians(45.0)) ? pow(spotCos, 1.0) : 0.0;

	float diff = max(dot(n, L), 0.0);
	vec3 H = normalize(L + vec3(0.0, 0.0, 1.0)); // non-local viewer
	float spec = diff > 0.0 ? pow(max(dot(n, H), 0.0), 25.0) : 0.0;

	// 0.2 = default global ambient * white ambient material; light ambient
	// and all other terms are white, as in the original fixed-function setup
	vLit = clamp(vec3(0.2 + spot * (diff + spec)), 0.0, 1.0);
	vUV = aUV;
	gl_Position = uProj * viewPos;
}
)";

static const char* FRAGMENT_SRC = GLSL_VERSION R"(
in vec3 vLit;
in vec2 vUV;
uniform sampler2D uTex;
uniform bool uUseTex;
out vec4 fragColor;

void main() {
	vec4 c = vec4(vLit, 1.0);
	if (uUseTex) c *= texture(uTex, vUV);
	fragColor = c;
}
)";

static GLuint compileShader( GLenum type, const char* src ) {
	GLuint s = glCreateShader( type );
	glShaderSource( s, 1, &src, NULL );
	glCompileShader( s );
	GLint ok = 0;
	glGetShaderiv( s, GL_COMPILE_STATUS, &ok );
	if( !ok ) {
		char log[1024];
		glGetShaderInfoLog( s, sizeof log, NULL, log );
		cerr << "Shader compile error: " << log << endl;
		glDeleteShader( s );
		return 0;
	}
	return s;
}

Renderer::Renderer()
:
	rAngle(0.0),
	program(0),
	vao(0),
	vbo(0),
	whiteTexture(0)
{
	// Same viewing volume the old glFrustum() call set up
	projection = Mat4::frustum( -100.0, 100.0, -75.0, 75.0, 150.0, 600.0 );

	glClearColor( 0.0, 0.0, 0.0, 1.0 );
	glEnable( GL_DEPTH_TEST );
	glEnable( GL_CULL_FACE );

	if( !buildProgram() ) {
		cerr << "Could not build shader program." << endl;
	}

	// 1x1 white texture for faces without an image
	const unsigned char white[4] = { 255, 255, 255, 255 };
	glGenTextures( 1, &whiteTexture );
	glBindTexture( GL_TEXTURE_2D, whiteTexture );
	glTexImage2D( GL_TEXTURE_2D, 0, GL_RGBA, 1, 1, 0, GL_RGBA, GL_UNSIGNED_BYTE, white );

	// Core profile and WebGL2 want a VAO bound for any vertex-attribute use
	glGenVertexArrays( 1, &vao );
	glGenBuffers( 1, &vbo );
}

Renderer::~Renderer() {
	// Destroy the Polys that were allocated on the heap by the parser
	for(vector<Poly*>::size_type i = 0; i < scene.size(); ++i) {
		delete scene[i];
	}
	glDeleteBuffers( 1, &vbo );
	glDeleteVertexArrays( 1, &vao );
	glDeleteTextures( 1, &whiteTexture );
	glDeleteProgram( program );
}

bool Renderer::buildProgram() {
	GLuint vs = compileShader( GL_VERTEX_SHADER, VERTEX_SRC );
	GLuint fs = compileShader( GL_FRAGMENT_SHADER, FRAGMENT_SRC );
	if( !vs || !fs ) return false;
	program = glCreateProgram();
	glAttachShader( program, vs );
	glAttachShader( program, fs );
	glLinkProgram( program );
	glDeleteShader( vs );
	glDeleteShader( fs );
	GLint ok = 0;
	glGetProgramiv( program, GL_LINK_STATUS, &ok );
	if( !ok ) {
		char log[1024];
		glGetProgramInfoLog( program, sizeof log, NULL, log );
		cerr << "Shader link error: " << log << endl;
		return false;
	}
	uProj     = glGetUniformLocation( program, "uProj" );
	uMV       = glGetUniformLocation( program, "uMV" );
	uLightPos = glGetUniformLocation( program, "uLightPos" );
	uLightDir = glGetUniformLocation( program, "uLightDir" );
	uUseTex   = glGetUniformLocation( program, "uUseTex" );
	uTex      = glGetUniformLocation( program, "uTex" );
	return true;
}

int Renderer::loadScene( const std::string& filename ) {
	// Parse the scene description file and build the CGM
	if( !parser.parseFile( filename ) ) {
		cerr << parser.getError() << endl;
		return -1;
	}
	// Get the CGM from the parser
	scene = parser.getScene();
	uploadScene();
	return 0;
}

// Pack every polygon into one interleaved buffer: position, normal, texcoord.
// Each polygon is drawn as a triangle fan (the scene's polygons are convex,
// as GL_POLYGON required).
void Renderer::uploadScene() {
	vector<float> data;
	polyFirst.clear();
	polyCount.clear();
	for( vector<Poly*>::iterator i = scene.begin(); i != scene.end(); ++i ) {
		Poly* poly = *i;
		Point n = poly->getNormal();
		polyFirst.push_back( (GLint)( data.size() / 8 ) );
		GLsizei count = 0;
		for( Poly::const_iterator v = poly->firstVertex(); v != poly->lastVertex(); ++v ) {
			float vert[8] = { (float)v->x, (float)v->y, (float)v->z,
			                  (float)n.x, (float)n.y, (float)n.z,
			                  (float)v->s, (float)v->t };
			data.insert( data.end(), vert, vert + 8 );
			++count;
		}
		polyCount.push_back( count );
	}

	glBindVertexArray( vao );
	glBindBuffer( GL_ARRAY_BUFFER, vbo );
	glBufferData( GL_ARRAY_BUFFER, data.size() * sizeof(float), data.data(), GL_STATIC_DRAW );
	const GLsizei stride = 8 * sizeof(float);
	glEnableVertexAttribArray( 0 );
	glVertexAttribPointer( 0, 3, GL_FLOAT, GL_FALSE, stride, (void*)0 );
	glEnableVertexAttribArray( 1 );
	glVertexAttribPointer( 1, 3, GL_FLOAT, GL_FALSE, stride, (void*)( 3 * sizeof(float) ) );
	glEnableVertexAttribArray( 2 );
	glVertexAttribPointer( 2, 2, GL_FLOAT, GL_FALSE, stride, (void*)( 6 * sizeof(float) ) );
	glBindVertexArray( 0 );
}

void Renderer::redraw() {
	// Clear the display window
	glClear( GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT );
	if( !program ) return;

	// Camera, then the rotation around an arbitrary axis (as before:
	// translate to the axis, rotate, translate back)
	Mat4 view = Mat4::lookAt( camera.getPosition().x, camera.getPosition().y, camera.getPosition().z,
	                          camera.getLookAtPoint().x, camera.getLookAtPoint().y, camera.getLookAtPoint().z,
	                          camera.getUpVector().x, camera.getUpVector().y, camera.getUpVector().z );
	Mat4 model = Mat4::translate( rvPtOne.x, rvPtOne.y, rvPtOne.z )
	           * Mat4::rotate( rAngle,
	                           rvPtTwo.x - rvPtOne.x,
	                           rvPtTwo.y - rvPtOne.y,
	                           rvPtTwo.z - rvPtOne.z )
	           * Mat4::translate( -rvPtOne.x, -rvPtOne.y, -rvPtOne.z );
	Mat4 mv = view * model;

	glUseProgram( program );
	glUniformMatrix4fv( uProj, 1, GL_FALSE, projection.m );
	glUniformMatrix4fv( uMV, 1, GL_FALSE, mv.m );
	// The light lives in object space: it turns with the scene, exactly as
	// the old code (which set it after applying the rotation)
	glUniform3f( uLightPos, -50.0f, 127.5f, 50.0f );
	glUniform3f( uLightDir, 0.5773502692f, -0.5773502692f, -0.5773502692f );
	glUniform1i( uTex, 0 );
	glActiveTexture( GL_TEXTURE0 );

	glBindVertexArray( vao );
	for( vector<Poly*>::size_type i = 0; i < scene.size(); ++i ) {
		Poly* poly = scene[i];

		// Front face: remove back-facing polygons, texture with the front image
		GLuint tex = poly->getFrontTexture();
		bool hasTex = glIsTexture( tex ) == GL_TRUE;
		glBindTexture( GL_TEXTURE_2D, hasTex ? tex : whiteTexture );
		glUniform1i( uUseTex, hasTex ? 1 : 0 );
		glCullFace( GL_BACK );
		glDrawArrays( GL_TRIANGLE_FAN, polyFirst[i], polyCount[i] );

		// Back face: remove front-facing polygons, texture with the back image
		tex = poly->getBackTexture();
		hasTex = glIsTexture( tex ) == GL_TRUE;
		glBindTexture( GL_TEXTURE_2D, hasTex ? tex : whiteTexture );
		glUniform1i( uUseTex, hasTex ? 1 : 0 );
		glCullFace( GL_FRONT );
		glDrawArrays( GL_TRIANGLE_FAN, polyFirst[i], polyCount[i] );
	}
	glBindVertexArray( 0 );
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
