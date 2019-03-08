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
  @file		csvwriter.cpp
  @class	CSVWriter
  @date    	24/8/2018
  @brief
  @author  Javad Amirian, (C) 2018
*/
//========================================================================

#include "../include/tools/csvwriter.h"
//#include <boost/filesystem.hpp>
#include <fstream>

void CSVWriter::setDirectory(const std::string &dirname)
{
    this->dirname_ = dirname;
    /*
    if (!boost::filesystem::exists(dirname))
        boost::filesystem::create_directory(dirname);*/
}

void CSVWriter::flush()
{
    mtx_.lock();
    std::map<int, std::vector<TimeAndPos>> pos_log_copy = pos_log_;
    pos_log_.clear();
    mtx_.unlock();

    for (auto itr=pos_log_copy.begin(); itr != pos_log_copy.end(); itr++) {
        std::fstream file_i;
        int id = itr->first;
        std::string file_name = dirname_ + "output_" + std::to_string(id) + ".csv";
        file_i.open(file_name, std::ios::app);
        for (size_t i=0; i<itr->second.size(); i++)
            file_i << itr->second[i].t_ << "," << itr->second[i].x_ << "," << itr->second[i].y_ << "\n";
        file_i.close();
        itr->second.clear();
    }
}

void CSVWriter::appendPedPosition(int pid, const Vector2D &pos, float t)
{
    mtx_.lock();
    pos_log_[pid].push_back(TimeAndPos(t, pos.x(), pos.y()));
    mtx_.unlock();
}

void CSVWriter::appendPedPositions(std::map<int, Vector2D> &poss, float t)
{
    mtx_.lock();
    for(auto itr=poss.begin(); itr != poss.end(); itr++)
        pos_log_[itr->first].push_back(TimeAndPos(t, itr->second.x(), itr->second.y()));
    mtx_.unlock();
}

CSVWriter::~CSVWriter() {
	flush();
}