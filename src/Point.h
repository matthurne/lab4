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

#include "GLHeaders.h"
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
	Point( double x = 0.0,
	       double y = 0.0,
	       double z = 0.0,
	       double s = 0.0,
	       double t = 0.0 );

	/**
	 * @brief This point's x-coordinate.
	 */
	double x;
	/**
	 * @brief This point's y-coordinate.
	 */
	double y;
	/**
	 * @brief This point's z-coordinate.
	 */
	double z;
	/**
	 * @brief The texture s-coordinate to map to this point.
	 */
	double s;
	/**
	 * @brief The texture t-coordinate to map to this point.
	 */
	double t;
	/**
	 * @brief This point's color.
	 */
	Color color;
};

#endif
