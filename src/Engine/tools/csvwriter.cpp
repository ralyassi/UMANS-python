/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettré
**
** Permission is hereby granted, free of charge, to any person obtaining
** a copy of this software and associated documentation files (the
** "Software"), to deal in the Software without restriction, including
** without limitation the rights to use, copy, modify, merge, publish,
** distribute, sublicense, and/or sell copies of the Software, and to
** permit persons to whom the Software is furnished to do so, subject
** to the following conditions:
**
** The above copyright notice and this permission notice shall be
** included in all copies or substantial portions of the Software.
**
** THE SOFTWARE IS PROVIDED "AS IS", WITHOUT WARRANTY OF ANY KIND,
** EXPRESS OR IMPLIED, INCLUDING BUT NOT LIMITED TO THE WARRANTIES
** OF MERCHANTABILITY, FITNESS FOR A PARTICULAR PURPOSE AND
** NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT HOLDERS BE
** LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN
** ACTION OF CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN
** CONNECTION WITH THE SOFTWARE OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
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

#include <tools/csvwriter.h>
#include <tools/HelperFunctions.h>

#include <fstream>

bool CSVWriter::SetOutputDirectory(const std::string &dirname)
{
	// if necessary, append a slash to the directory path
	if (dirname.back() == '/')
		this->dirname_ = dirname;
	else
		this->dirname_ = dirname + '/';

	// try to create the directory, and return if the directory exists
	HelperFunctions::CreateDirectoryIfNonExistent(this->dirname_);
	return HelperFunctions::DirectoryExists(this->dirname_);
}

bool CSVWriter::Flush()
{
	if (dirname_.empty())
		return false;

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

	return true;
}
void CSVWriter::AppendAgentPositions(std::map<int, Vector2D> &poss, double t)
{
    mtx_.lock();
    for(auto itr=poss.begin(); itr != poss.end(); itr++)
        pos_log_[itr->first].push_back(TimeAndPos(t, itr->second.x, itr->second.y));
    mtx_.unlock();

	if (flushImmediately)
		Flush();
}

CSVWriter::~CSVWriter()
{
	Flush();
}