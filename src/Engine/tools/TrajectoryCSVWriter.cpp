/* UMANS: Unified Microscopic Agent Navigation Simulator
** MIT License
** Copyright (C) 2018-2020  Centre Inria de l'Université de Rennes - Rainbow - Julien Pettré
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

#include <tools/TrajectoryCSVWriter.h>
#include <tools/HelperFunctions.h>

#include <filesystem>
#include <fstream>
#include <iostream>

bool TrajectoryCSVWriter::SetOutputDirectory(const std::string &dirname)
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

bool TrajectoryCSVWriter::Flush()
{
	if (dirname_.empty())
		return false;

    AgentTrajectories pos_log_copy;
    {
        std::lock_guard<std::mutex> lock(mtx_);
        pos_log_copy = pos_log_;
        pos_log_.clear();
    }

    // If we fail to write for some agents (e.g. directory not writable), keep the data
    // so it can be flushed later instead of silently losing it.
    AgentTrajectories failed;
    bool all_ok = true;

    for (auto& data : pos_log_copy)
	{
        // Ensure output directory still exists (it could have been deleted after StartCSVOutput)
        if (!HelperFunctions::DirectoryExists(this->dirname_))
            HelperFunctions::CreateDirectoryIfNonExistent(this->dirname_);

        size_t id = data.first;
        std::string file_name = dirname_ + "output_" + std::to_string(id) + ".csv";

        std::error_code ec;
        const bool file_exists = std::filesystem::exists(file_name, ec);
        const auto file_size = (!ec && file_exists) ? std::filesystem::file_size(file_name, ec) : 0ULL;
        const bool needs_header = (!file_exists) || (!ec && file_size == 0ULL);

        std::ofstream file_i(file_name, std::ios::out | std::ios::app);
        if (!file_i.is_open())
        {
            all_ok = false;
            failed.emplace(id, std::move(data.second));
            std::cerr << "TrajectoryCSVWriter::Flush(): failed to open '" << file_name << "' for writing" << std::endl;
            continue;
        }

        if (needs_header)
            file_i << "time,position_x,position_y,orientation_x,orientation_y\n";
        
		for (const TrajectoryPoint& record : data.second)
		{
			file_i << record.time << ","
				<< record.position.x << "," << record.position.y << ","
				<< record.orientation.x << "," << record.orientation.y << "\n";
		}
        if (!file_i.good())
        {
            all_ok = false;
            failed.emplace(id, std::move(data.second));
            std::cerr << "TrajectoryCSVWriter::Flush(): write failed for '" << file_name << "'" << std::endl;
        }
    }

    if (!failed.empty())
    {
        std::lock_guard<std::mutex> lock(mtx_);
        for (auto& kv : failed)
        {
            auto& dest = pos_log_[kv.first];
            dest.insert(dest.end(), kv.second.begin(), kv.second.end());
        }
    }

    return all_ok;
}
void TrajectoryCSVWriter::AppendAgentData(const AgentTrajectoryPoints& data)
{
    mtx_.lock();
    for (const auto& d : data)
        pos_log_[d.first].push_back(d.second);
    mtx_.unlock();

	if (flushImmediately)
		Flush();
}

TrajectoryCSVWriter::~TrajectoryCSVWriter()
{
	Flush();
}