/* Crowd Simulator Engine
** Copyright (C) 2018 - Inria Rennes - Rainbow - Julien Pettre
** 
** This program is free software; you can redistribute it and/or
** modify it under the terms of the GNU General Public License
** as published by the Free Software Foundation; either version 2
** of the License, or (at your option) any later version.
** 
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
** 
** You should have received a copy of the GNU General Public License
** along with this program; if not, write to the Free Software
** Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA  02110-1301, USA.
**
**
**
** Authors: Axel Lopez Gandia, Javad Amirian, Florian Berton,
** Julien Legros, Lucas Pelerin, Beatriz Cabrero Daniel, Fabien Grzeskowiak
** 
** Contact: crowd_group@inria.fr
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

class CSVWriter
{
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
    CSVWriter() {}

    /*!
     * @warning: dirname should end with slash     *
     */
    void setDirectory(const std::string &dirname);
    /*!
     * @todo implement a policy for calling flush
     */
    void flush();

    void appendPedPosition(int pid, const Vector2D& pos, float t);
    void appendPedPositions(std::map<int, Vector2D> &poss, float t);

    void appendPedTrajectort(int pid, const std::vector<Vector2D>& traj);
    void appendTrajectories(const std::vector<std::vector<Vector2D> >& trajs);

	~CSVWriter();
};

#endif // _CSV_WRITER_H
