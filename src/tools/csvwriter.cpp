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
**	Alicia Nic�s Miquel, Alexandre Bonneau, Wouter Van toll, Benjamin Niay.
**
**	Contact : crowd_group@inria.fr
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

#include "tools/csvwriter.h"
//#include <boost/filesystem.hpp>
#include <fstream>
#if defined(_WIN32)
#include <direct.h>
#endif
#include <stdlib.h>
#include <stdio.h>
#include <sys/types.h> 
#include <sys/stat.h>
#include <iostream>
#include <cstdint>

bool dirExists(const std::string &path)
{
	struct stat info;

	if (stat(path.c_str(), &info) != 0)
		return false;
	else if (info.st_mode & S_IFDIR)
		return true;
	else
		return false;
}

void CSVWriter::setDirectory(const std::string &dirname)
{
    this->dirname_ = dirname;

	if (!dirExists(dirname)) {
		int nError = 0;
#if defined(_WIN32)
		nError = _mkdir(dirname.c_str()); // can be used on Windows
#else 
		mode_t nMode = 0733;
		nError = mkdir(dirname.c_str(), nMode); // can be used on non-Windows
#endif
		if (nError != 0) {
			// handle your error here
		}
	}
	
//	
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