/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Poly.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 1 November 2005
 * Version: 1.0
 *
 */

#ifndef GUARD_POLY_H
#define GUARD_POLY_H

#include <vector>
#include "SDL2/SDL.h"
#include "Color.h"
#include "Point.h"

/**
 * @brief A closed plane figure bounded by line segments between three or
 *        more vertices.
 *
 * A Poly also has front and back face colors and textures.
 */
class Poly {
	public:
		/* Iterators for moving through this Poly's vertices in the same
		 * order which they were loaded into the Poly
		 */
		typedef std::vector<Point>::iterator iterator;
		typedef std::vector<Point>::const_iterator const_iterator;

		/**
		 * @brief Default constructor.
		 */
		Poly();

		/**
		 * @brief Destructor.
		 */
		~Poly();

		/**
		 * @brief Adds a new vertex to this Poly.
		 *
		 * @param pt the Point to add to this Poly
		 */
		void addVertex(Point pt);

		/**
		 * @brief Gets an iterator to the first Point of this Poly.
		 *
		 * @return an iterator to the first Point of this Poly's vertices
		 */
		iterator firstVertex();

		/**
		 * @brief Gets a const_iterator to the first Point of this Poly.
		 *
		 * @return a const_iterator to the first Point of this Poly's
		 *         vertices
		 */
		const_iterator firstVertex() const;

		/**
		 * @brief Gets an iterator to the last Point of this Poly.
		 *
		 * @return an iterator to the last Point of this Poly's vertices
		 */
		iterator lastVertex();

		/**
		 * @brief Gets a const_iterator to the last Point of this Poly.
		 *
		 * @return a const_iterator to the last point of this Poly's vertices
		 */
		const_iterator lastVertex() const;

		/**
		 * @brief Gets the OpenGL identifier for this Poly's front face
		 *        texture.
		 *
		 * @return the OpenGL identifier for this Poly's front face texture
		 */
		GLuint getFrontTexture();

		/**
		 * @brief Sets this Poly's front face texture to the image in a file.
		 *
		 * @param filename the image file to load the texture from
		 */
		void setFrontTexture( std::string filename );

		/**
		 * @brief Gets the OpenGL identifier for this Poly's back face
		 *        texture.
		 *
		 * @return the OpenGL identifier for this Poly's back face texture
		 */
		GLuint getBackTexture();

		/**
		 * @brief Sets this Poly's back face texture to the image in a file.
		 *
		 * @param filename the image file to load the texture from
		 */
		void setBackTexture( std::string filename );

		/**
		 * @brief Gets the vector normal to this Poly's plane.
		 *
		 * @return the Point specifying the vector normal
		 */
		const Point getNormal() const;

		/**
		 * @brief Sets this Poly's normal vector.
		 *
		 * @param normal a Point indicating the new direction for this Poly's
		 *               normal
		 */
		void setNormal( Point normal );

		/**
		 * @brief This Poly's front face color.
		 */
		Color frontColor;
		/**
		 * @brief This Poly's back face color.
		 */
		Color backColor;

	private:
		/**
		 * @brief This Poly's collection of vertices.
		 */
		std::vector<Point> vertex;
		/**
		 * @brief This Poly's front face OpenGL texture identifier.
		 */
		GLuint frontTexture;
		/**
		 * @brief This Poly's back face OpenGL texture identifier.
		 */
		GLuint backTexture;
		/**
		 * @brief The normal vector to this Poly's plane.
		 */
		Point normal;

		/**
		 * @brief Loads an image file into an OpenGL texture and returns the
		 *        texture's identifier.
		 *
		 * @param filename the image file to load the texture from
		 * @return the OpenGL identifier for the loaded texture
		 */
		GLuint loadTexture( std::string filename );
};

inline Poly::iterator Poly::firstVertex() {
	return vertex.begin();
}

inline Poly::const_iterator Poly::firstVertex() const {
	return vertex.begin();
}

inline Poly::iterator Poly::lastVertex() {
	return vertex.end();
}

inline Poly::const_iterator Poly::lastVertex() const {
	return vertex.end();
}

inline GLuint Poly::getFrontTexture() {
	return frontTexture;
}

inline GLuint Poly::getBackTexture() {
	return backTexture;
}

inline const Point Poly::getNormal() const {
	return normal;
}

inline void Poly::setNormal( Point normal ) {
	this->normal = normal;
}

#endif
