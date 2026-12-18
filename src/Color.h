/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Color.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 8 October 2005
 * Version: 1.0
 *
 */

#ifndef GUARD_COLOR_H
#define GUARD_COLOR_H

#include "GLHeaders.h"

/**
 * @brief An RGBA color.
 */
struct Color {
	/**
	 * @brief Default constructor.
	 *
	 * @param r the red component for this Color
	 * @param g the green component for this Color
	 * @param b the blue component for this Color
	 * @param a the alpha component for this Color
	 */
	Color(double r = 0.0,
	      double g = 0.0,
	      double b = 0.0,
	      double a = 1.0);

	/**
	 * @brief This Color's red component.
	 *
	 * This should be a value between 0.0 and 1.0.
	 */
	double red;
	/**
	 * @brief This Color's green component.
	 *
	 * This should be a value between 0.0 and 1.0.
	 */
	double green;
	/**
	 * @brief This Color's blue component.
	 *
	 * This should be a value between 0.0 and 1.0.
	 */
	double blue;
	/**
	 * @brief This Color's alpha component.
	 *
	 * This should be a value between 0.0 and 1.0.
	 */
	double alpha;
};

#endif
