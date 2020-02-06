/* Crowd Simulator Engine
** Copyright(C) 2018 - Inria Rennes - Rainbow - Julien Pettre
**
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 3
** of the License, or (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program.If not, see < https://www.gnu.org/licenses/>.
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
**	Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak,
**	Alicia Nicás Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
*/


//========================================================================
/*!
  @file		csvwriter.h
  @class	CSVWriter
  @date    	24/8/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#ifndef _CSV_WRITER_H
#define _CSV_WRITER_H

#include <string>
#include <vector>
#include <mutex>
#include <map>
#include <iostream>
#include "tools/vector2D.h"

/// <summary>A class for writing agent trajectories to CSV files in a specified folder.</summary>
class CSVWriter
{
private:
    struct TimeAndPos
    {
        float t_, x_, y_;
        TimeAndPos(float t, float x, float y) {
            t_ = t; x_ = x; y_ = y;
        }
    };
    std::mutex mtx_;
    std::string dirname_;
    std::map<int, std::vector<TimeAndPos>> pos_log_;

public:
	/// <summary>Creates a CSVWriter object.</summary>
    CSVWriter() {}

	/// <summary>Tries to set the directory to which CSV output files will be written.
	/// If this directory does not yet exist, the program will try to create it, but this operation might fail.</summary>
	/// <param name="dirname">The path to the desired output directory.</param>
	/// <returns>true if the directory was successfully set (and created if necessary); 
	/// false otherwise, i.e. if the folder did not exist and could not be created for some reason.</returns>
    bool SetOutputDirectory(const std::string &dirname);

	/// <summary>Appends a set of agent positions to the output buffer. The result is not yet written to a file; you need to call Flush() for this.</summary>
	/// <param name="poss">A list of agent positions, ordered by agent ID in a map.</param>
	/// <param name="t">The current simulation time.</param>
    void AppendAgentPositions(std::map<int, Vector2D> &poss, float t);

	/// <summary>Writes all buffered output to CSV files, and then cleans the buffer.</summary>
	/// <remarks>Call this method whenever you have finished gathering trajectory data via AppendAgentPositions().</remarks>
	/// <returns>true if the output was successfully written; 
	/// false otherwise, e.g. if the output folder was never specified via SetOutputDirectory().</returns>
	bool Flush();

	/// <summary>Cleans up this CSVWriter for removal. This includes a final call to flush().</summary>
	~CSVWriter();
};

#endif // _CSV_WRITER_H
