/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Camera.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 26 October 2005
 * Version: 1.0
 *
 */

#include "Point.h"
#include "Camera.h"

Camera::Camera()
{
}

Camera::Camera( Point position, Point lookAtPoint, Point upVector )
:
	position(position),
	lookAtPoint(lookAtPoint),
	upVector(upVector)
{
}

Camera::~Camera() {
}
