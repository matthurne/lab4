/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/GameTimer.h
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 29 October 2005
 * Version: 1.0
 *
 */

/***************************************************************************
 *   Copyright (C) 2005 Matthew R. Hurne                                   *
 *                                                                         *
 *   This file is part of PNP's Not Pong.                                  *
 *                                                                         *
 *   PNP's Not Pong is free software; you can redistribute it and/or       *
 *   modify it under the terms of the GNU General Public License as        *
 *   published by the Free Software Foundation; either version 2 of the    *
 *   License, or (at your option) any later version.                       *
 *                                                                         *
 *   PNP's Not Pong is distributed in the hope that it will be useful, but *
 *   WITHOUT ANY WARRANTY; without even the implied warranty of            *
 *   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU     *
 *   General Public License for more details.                              *
 *                                                                         *
 *   You should have received a copy of the GNU General Public License     *
 *   along with PNP's Not Pong; if not, write to the                       *
 *   Free Software Foundation, Inc.                                        *
 *   59 Temple Place - Suite 330, Boston, MA  02111-1307, USA.             *
 ***************************************************************************/

#ifndef GUARD_GAME_TIMER_H
#define GUARD_GAME_TIMER_H

/**
 * @brief A stopwatch-like timer which uses SDL.
 */
class GameTimer {
	public:
		/**
		 * @brief Default constructor.
		 */
		GameTimer();
		/**
		 * @brief Destructor.
		 */
		~GameTimer();
		
		/**
		 * @brief Starts this GameTimer running.
		 */
		void start();
		
		/**
		 * @brief Stops this GameTimer, freezing its current time.
		 */
		void stop();
		
		/**
		 * @brief Resets this GameTimer's current time to 0.
		 */
		void reset();
		
		/**
		 * @brief Gets this GameTimer's current time in seconds.
		 *
		 * @return this GameTimer's current time in seconds
		 */
		double getTime();
		
		/**
		 * @brief Checks whether this GameTimer is currently running or not.
		 *
		 * @return true if this GameTimer is running, false otherwise
		 */
		bool isRunning();
		
		/**
		 * @brief Checks whether this GameTimer is currently stopped or not.
		 *
		 * @return true if this GameTimer is stopped, false otherwise
		 */
		bool isStopped();
		
	private:
		/**
		 * @brief The time in milliseconds the last time this GameTimer was
		 *        started.
		 */
		int m_StartTime;
		/**
		 * @brief The time in milliseconds between the start time and now.
		 */
		int m_CurrentTime;
		/**
		 * @brief Whether this GameTimer is currently running or not.
		 */
		bool m_Running;
};

#endif
