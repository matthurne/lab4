/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Camera.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 29 October 2005
 * Version: 1.0
 *
 */

#ifndef GUARD_CAMERA_H
#define GUARD_CAMERA_H

#include "Point.h"

class Camera {
	public:
		/**
		 * @brief Default constructor.
		 */
		Camera();

		/**
		 * @brief Constructor; creates this Camera with the given position,
		 *        look-at point and up vector.
		 *
		 * @param position the position for this Camera
		 * @param lookAtPoint the point this Camera is looking at
		 * @param upVector the vector indicating up for this Camera
		 */
		Camera( Point position, Point lookAtPoint, Point upVector );

		/**
		 * @brief Destructor.
		 */
		~Camera();

		/**
		 * @brief Gets the position of this Camera.
		 *
		 * @return this Camera's position
		 */
		Point getPosition();

		/**
		 * @brief Modifies the position of this Camera.
		 *
		 * @param position the new position for this Camera
		 */
		void setPosition( Point position );

		/**
		 * @brief Gets the point this Camera is looking at.
		 *
		 * @return this Camera's look-at point
		 */
		Point getLookAtPoint();

		/**
		 * @brief Modifies the point this Camera is looking at.
		 *
		 * @param lookAtPoint the new look-at point for this Camera
		 */
		void setLookAtPoint( Point lookAtPoint );

		/**
		 * @brief Gets the vector which indicates the up direction for this
		 *        Camera.
		 *
		 * @return this Camera's up vector
		 */
		Point getUpVector();

		/**
		 * @brief Modifies the vector which indicates the up direction for
		 *        this Camera.
		 *
		 * @param upVector the new up vector for this Camera
		 */
		void setUpVector( Point upVector );

	private:
		/**
		 * @brief This camera's position in the world-coordinate system.
		 */
		Point position;

		/**
		 * @brief The point in the world-coordinate system this camera is
		 *        pointed at.
		 */
		Point lookAtPoint;

		/**
		 * @brief The vector from the origin that is "up" for this camera.
		 */
		Point upVector;
};

inline Point Camera::getPosition() {
	return position;
}

inline void Camera::setPosition( Point position ) {
	this->position = position;
}

inline Point Camera::getLookAtPoint() {
	return lookAtPoint;
}

inline void Camera::setLookAtPoint( Point lookAtPoint ) {
	this->lookAtPoint = lookAtPoint;
}

inline Point Camera::getUpVector() {
	return upVector;
}

inline void Camera::setUpVector( Point upVector ) {
	this->upVector = upVector;
}

#endif
