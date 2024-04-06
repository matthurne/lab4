/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * SceneParser.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 7 October 2005
 * Version: 1.0
 *
 */

#include <cstdlib>
#include <string>
#include <libxml++/libxml++.h>
#include "OpenGL/gl.h"
#include "Point.h"
#include "Poly.h"
#include "SceneParser.h"

using std::atof;
using std::string;

SceneParser::SceneParser()
:
poly(NULL),
side(POLY_FRONT)
{
}

SceneParser::~SceneParser() {
}

void SceneParser::on_start_element( const Glib::ustring& name,
	                                const AttributeList& attributes )
{
	// We are at the opening tag for an element
	if( name == "polygon" ) {
		// Build a new Polygon
		poly = new Poly();
	} else if( name == "vertex" ) {
		// Build a new Vertex and add it to the current Poly.  The x, y,
		// and z-coordinates of the Vertex are attributes of its tag, as well
		// as the texture s and t-coordinates to map to the current vertex
		GLdouble x, y, z, s, t;
		// Read and process each of the Vertex tag's attributes
		for( xmlpp::SaxParser::AttributeList::const_iterator iter = attributes.begin(); iter != attributes.end(); ++iter )
		{
			// For the attributes x, y, and z, convert the string value to a
			// double
			if( iter->name == "x" ) {
				x = atof( iter->value.c_str() );
			} else if( iter->name == "y" ) {
				y = atof(iter->value.c_str() );
			} else if( iter->name == "z" ) {
				z = atof(iter->value.c_str() );
			} else if( iter->name == "s" ) {
				s = atof(iter->value.c_str() );
			} else if( iter->name == "t" ) {
				t = atof(iter->value.c_str() );
			}
		}
		poly->addVertex( Point(x, y, z, s, t) );
	} else if( name == "side" ) {
		for( xmlpp::SaxParser::AttributeList::const_iterator iter = attributes.begin(); iter != attributes.end(); ++iter )
		{
			if( iter->name == "name" ) {
				if( iter->value == "front" ) {
					side = POLY_FRONT;
				} else if( iter->value == "back" ) {
					side = POLY_BACK;
				}
			}
		}
	} else if( name == "color" ) {
		// Set the current Poly's color to the RGBA value in the color tag
		Color color;
		// Read and process each of the color tag's attributes
		for( xmlpp::SaxParser::AttributeList::const_iterator iter = attributes.begin(); iter != attributes.end(); ++iter )
		{
			// For the attributes r, g, b, and a, convert the string value to
			// a double
			if( iter->name == "r" ) {
				color.red = atof(  iter->value.c_str() );
			} else if( iter->name == "g" ) {
				color.green = atof( iter->value.c_str() );
			} else if( iter->name == "b" ) {
				color.blue = atof( iter->value.c_str() );
			} else if( iter->name == "a" ) {
				color.alpha = atof( iter->value.c_str() );
			}
		}
		if( side == POLY_FRONT ) {
			poly->frontColor = color;
		} else {
			poly->backColor = color;
		}
	} else if( name == "texture" ) {
		// Set the current Poly's texture to the image in the texture tag
		// Read and process each of the texture tag's attributes
		string filename;
		for( xmlpp::SaxParser::AttributeList::const_iterator iter = attributes.begin(); iter != attributes.end(); ++iter )
		{
			// The only attribute we're interested in is the image "src"
			if( iter->name == "src" ) {
				filename = iter->value;
			}
		}
		if( side == POLY_FRONT ) {
			poly->setFrontTexture( filename );
		} else {
			poly->setBackTexture( filename );
		}
	} else if( name == "normal" ) {
		// Get the current Poly's normal.  The x, y, and z-coordinates of the
		// Normal are attributes of its tag
		GLdouble x, y, z, s, t;
		// Read and process each of the Normal tag's attributes
		for( xmlpp::SaxParser::AttributeList::const_iterator iter = attributes.begin(); iter != attributes.end(); ++iter )
		{
			// For the attributes x, y, and z, convert the string value to a
			// double
			if( iter->name == "x" ) {
				x = atof( iter->value.c_str() );
			} else if( iter->name == "y" ) {
				y = atof(iter->value.c_str() );
			} else if( iter->name == "z" ) {
				z = atof(iter->value.c_str() );
			}
		}
		poly->setNormal( Point(x, y, z) );
	}
}

void SceneParser::on_end_element( const Glib::ustring& name ) {
	// We are at the ending tag for an element
	if( name == "polygon" ) {
		// The current Polygon's Vertices (should) have all been read from
		// the XML, so add the Polygon to the collection
		scene.push_back(poly);
		poly = NULL;
	}
}
