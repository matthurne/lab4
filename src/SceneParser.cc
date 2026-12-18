/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * SceneParser.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 7 October 2005
 * Version: 1.0
 *
 * Modernized: parsing now uses pugixml (DOM) instead of libxml++ (SAX).
 */

#include <string>
#include <pugixml.hpp>
#include "Point.h"
#include "Poly.h"
#include "SceneParser.h"

using std::string;

SceneParser::SceneParser()
:
poly(NULL),
side(POLY_FRONT)
{
}

SceneParser::~SceneParser() {
}

static Point readPoint( const pugi::xml_node& n, bool withTexCoords ) {
	double x = n.attribute("x").as_double();
	double y = n.attribute("y").as_double();
	double z = n.attribute("z").as_double();
	if( withTexCoords ) {
		return Point( x, y, z, n.attribute("s").as_double(), n.attribute("t").as_double() );
	}
	return Point( x, y, z );
}

bool SceneParser::parseFile( const string& filename ) {
	error.clear();
	pugi::xml_document doc;
	pugi::xml_parse_result result = doc.load_file( filename.c_str() );
	if( !result ) {
		error = string( "XML error in " ) + filename + ": " + result.description();
		return false;
	}

	// Every <polygon> element anywhere in the document becomes a Poly
	for( pugi::xpath_node xn : doc.select_nodes( "//polygon" ) ) {
		pugi::xml_node polyNode = xn.node();
		poly = new Poly();
		for( pugi::xml_node child : polyNode.children() ) {
			string name = child.name();
			if( name == "vertex" ) {
				poly->addVertex( readPoint( child, true ) );
			} else if( name == "normal" ) {
				poly->setNormal( readPoint( child, false ) );
			} else if( name == "side" ) {
				side = string( child.attribute("name").value() ) == "back" ? POLY_BACK : POLY_FRONT;
				for( pugi::xml_node attr : child.children() ) {
					string aname = attr.name();
					if( aname == "color" ) {
						Color color;
						color.red   = attr.attribute("r").as_double();
						color.green = attr.attribute("g").as_double();
						color.blue  = attr.attribute("b").as_double();
						color.alpha = attr.attribute("a").as_double();
						if( side == POLY_FRONT ) poly->frontColor = color;
						else poly->backColor = color;
					} else if( aname == "texture" ) {
						string src = attr.attribute("src").value();
						if( side == POLY_FRONT ) poly->setFrontTexture( src );
						else poly->setBackTexture( src );
					}
				}
			}
		}
		scene.push_back( poly );
		poly = NULL;
	}
	return true;
}
