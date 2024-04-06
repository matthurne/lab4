/*
 * Filename:
 * //myfiles/classfiles/StudentFiles/CS/chase/Graphics/MH1252/Lab4/
 * GameTimer.cc
 * 
 * Author: Matthew R. Hurne
 * Last Modified: 31 October 2005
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

#include "SDL2/SDL.h"
#include "GameTimer.h"

GameTimer::GameTimer()
:
	m_StartTime(0),
	m_CurrentTime(0),
	m_Running(false)
{
}

GameTimer::~GameTimer() {
}

void GameTimer::start() {
	if(!m_Running) {
		m_StartTime = SDL_GetTicks();
		m_Running = true;
	}
}

void GameTimer::stop() {
	if(m_Running) {
		m_Running = false;
	}
}

void GameTimer::reset() {
	m_CurrentTime = 0;
}

double GameTimer::getTime() {
	if(m_Running) {
		m_CurrentTime += SDL_GetTicks() - m_StartTime;
		m_StartTime = SDL_GetTicks();
	}
	// Return the value in seconds
	return static_cast<double>(m_CurrentTime) / 1000;
}

bool GameTimer::isRunning() {
	return m_Running;
}

bool GameTimer::isStopped() {
	return !m_Running;
}
