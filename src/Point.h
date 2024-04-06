/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Point.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 8 October 2005
 * Version: 1.0
 *
 */

#ifndef GUARD_POINT_H
#define GUARD_POINT_H

#include "OpenGL/gl.h"
#include "Color.h"

/**
 * @brief A single point in 3-dimensional space whose coordinates are
 *        floating-point numbers.
 *
 */
struct Point {
	/**
	 * @brief Default constructor.
	 *
	 * @param x initial value for this point's x-coordinate
	 * @param y initial value for this point's y-coordinate
	 * @param z initial value for this point's z-coordinate
	 * @param s initial value for this point's s-coordinate (texture)
	 * @param t initial value for this point's t-coordinate (texture)
	 */
	Point( GLdouble x = 0.0,
	       GLdouble y = 0.0,
	       GLdouble z = 0.0,
	       GLdouble s = 0.0,
	       GLdouble t = 0.0 );

	/**
	 * @brief This point's x-coordinate.
	 */
	GLdouble x;
	/**
	 * @brief This point's y-coordinate.
	 */
	GLdouble y;
	/**
	 * @brief This point's z-coordinate.
	 */
	GLdouble z;
	/**
	 * @brief The texture s-coordinate to map to this point.
	 */
	GLdouble s;
	/**
	 * @brief The texture t-coordinate to map to this point.
	 */
	GLdouble t;
	/**
	 * @brief This point's color.
	 */
	Color color;
};

#endif
