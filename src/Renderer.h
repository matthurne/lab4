/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/Renderer.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 26 October 2005
 * Version: 1.0
 *
 */

#ifndef GUARD_RENDERER_H
#define GUARD_RENDERER_H

#include <vector>
#include <libxml++/libxml++.h> // for Glib::ustring
#include "SDL2/SDL.h"
#include "SDL_opengl.h"
#include "Poly.h"
#include "SceneParser.h"
#include "Camera.h"

/**
 * @brief An OpenGL scene renderer which renders a scene loaded from an XML
 *        scene description.
 */
class Renderer {
	public:
		/**
		 * @brief Default constructor.
		 */
		Renderer();

		/**
		 * @brief Destructor.
		 */
		~Renderer();

		/**
		 * @brief Loads the scene described by an XML description file into
		 *        this Renderer.
		 *
		 * @param filename the XML description file to load
		 * @return an integer indicating whether the scene was successfully
		 *         loaded: -1 indicates an error, while any other integer
		 *         indicates success
		 */
		int loadScene( Glib::ustring filename );

		/**
		 * @brief Redraws this Renderer's scene.
		 */
		void redraw();

		/**
		 * @brief Modifies the rotation vector this Renderer's scene is to be
		 *        rotated around.
		 *
		 * @param rvx a two-dimensional array containing the x-coordinates of
		 *            the two endpoints of the rotation vector
		 * @param rvy a two-dimensional array containing the y-coordinates of
		 *            the two endpoints of the rotation vector
		 * @param rvz a two-dimensional array containing the z-coordinates of
		 *            the two endpoints of the rotation vector
		 */
		void setRotationVector( Point rvPtOne, Point rvPtTwo );

		/**
		 * @brief Modifies the angle this Renderer's scene is to be rotated
		 *        around its rotation vector.
		 *
		 * @param the angle to rotate the scene
		 */
		void setRotationAngle( double angle );

		/**
		 * @brief Modifies the camera view of this Renderer's scene.
		 *
		 * @param camera the new camera view
		 */
		void setCamera( Camera camera );
		
	private:
		/**
		 * @brief XML scene description parser.
		 */
		SceneParser parser;

		/**
		 * @brief This Renderer's scene, which is a collection of Polys.
		 */
		std::vector<Poly*> scene;

		/**
		 * @brief The first endpoint of the rotation vector to rotate this
		 *        Renderer's scene around.
		 */
		Point rvPtOne;

		/**
		 * @brief The second endpoint of the rotation vector to rotate this
		 *        Renderer's scene around.
		 */
		Point rvPtTwo;

		/**
		 * @brief The angle to rotate this Renderer's scene around its
		 *        rotation vector.
		 */
		double rAngle;

		/**
		 * @brief The camera view to be rendered.
		 */
		Camera camera;
};

#endif
