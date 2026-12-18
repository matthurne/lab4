/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * SceneParser.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 8 October 2005
 * Version: 2.0
 *
 */

#ifndef GUARD_SCENE_PARSER_H
#define GUARD_SCENE_PARSER_H

#include <vector>
#include <string>
#include "Point.h"
#include "Poly.h"

/**
 * @brief Identifies the two faces of a Poly.
 */
enum PolySide {
	/**
	 * @brief Indicates the front face of a Poly.
	 */
	POLY_FRONT,
	/**
	 * @brief Indicates the back face of a Poly.
	 */
	POLY_BACK
};

/**
 * @brief An XML parser (pugixml) which builds a collection of Polygons with
 *        the XML data it parses.
 *
 * Note that any Polys created while parsing must be destroyed from the heap
 * by the user!
 */
class SceneParser {
	public:
		/**
		 * @brief Default constructor.
		 */
		SceneParser();

		/**
		 * @brief Destructor.
		 */
		virtual ~SceneParser();

		/**
		 * @brief Gets the collection of Polys built from the parsed XML.
		 *
		 * @return the vector of Polys built from the parsed XML.
		 */
		std::vector<Poly*>& getScene();

		/**
		 * @brief Parses the given scene description file, replacing any Polys
		 *        previously built.
		 *
		 * @param filename path to the XML scene file
		 * @return true on success, false (with message in getError()) on failure
		 */
		bool parseFile(const std::string& filename);

		/**
		 * @brief Description of the last parse failure.
		 */
		const std::string& getError() const;

	private:
		/**
		 * @brief The collection of Polys built from the XML data being
		 *        parsed.
		 */
		std::vector<Poly*> scene;

		/**
		 * @brief At any given time during the parsing of the XML, this is
		 *        the current Poly data read from the XML.
		 */
		Poly* poly;

		/**
		 * @brief Which of the current Poly's faces the color and texture
		 *        attributes should be applied to.
		 */
		PolySide side;

		std::string error;
};

inline std::vector<Poly*>& SceneParser::getScene() {
	return scene;
}

inline const std::string& SceneParser::getError() const {
	return error;
}

#endif
