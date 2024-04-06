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
#include <libxml++/libxml++.h>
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
 * @brief A SAX XML parser which builds a collection of Polygons with the XML
 *        data it parses.
 *
 * Note that any Polys created while parsing must be destroyed from the heap
 * by the user!
 */
class SceneParser : public xmlpp::SaxParser {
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

	protected:
		/**
		 * @brief This method is called each time the parser encounters an
		 *        opening XML tag.
		 *
		 * It overrides a method of the base class.
		 *
		 * @param name the name of the element whose start tag has been
		 *        reached
		 * @param attributes the attributes of the start tag
		 */
		virtual void on_start_element(const Glib::ustring& name,
		                              const AttributeList& attributes);

		/**
		 * @brief This method is called each time the parser encounters a
		 *        closing XML tag.
		 *
		 * It overrides a method of the base class.
		 *
		 * @param name the name of the element whose end tag has been reached
		 */
		virtual void on_end_element(const Glib::ustring& name);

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
};

inline std::vector<Poly*>& SceneParser::getScene() {
	return scene;
}

#endif
