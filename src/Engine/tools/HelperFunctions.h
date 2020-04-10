/* UMANS: Unified Microscopic Agent Navigation Simulator
** Copyright (C) 2018-2020  Inria Rennes Bretagne Atlantique - Rainbow - Julien Pettr�
**
** This program is free software: you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation, either version 3 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License
** along with this program. If not, see <https://www.gnu.org/licenses/>.
**
** Contact: crowd_group@inria.fr
** Website: https://project.inria.fr/crowdscience/
** See the file AUTHORS.md for a list of all contributors.
*/

#ifndef HELPER_FUNCTIONS_H
#define HELPER_FUNCTIONS_H

#include <vector>
#include <string>
#include <chrono>

namespace HelperFunctions
{
	typedef std::chrono::time_point<std::chrono::high_resolution_clock> Timestamp;
	Timestamp GetCurrentTime();
	double GetIntervalMilliseconds(const Timestamp& startTime, const Timestamp& endTime);
	
	std::vector<std::string> SplitString(const std::string& str, const char delim);

	double ParseDouble(const std::string& str);
	int ParseInt(const std::string& str);
	bool ParseBool(const std::string& str);

	std::string ToString(int val);
	std::string ToStringWithLeadingZeros(int value, int length);

	double GetRandomNumber(double minValue, double maxValue);

	void HSVtoRGB(int H, double S, double V, int output[3]);

	template <typename T> inline T Clamp(T val, T minValue, T maxValue)
	{
		if (val < minValue)
			return minValue;

		if (val > maxValue)
			return maxValue;

		return val;
	}

	bool DirectoryExists(const std::string& dirname);
	bool CreateDirectoryIfNonExistent(const std::string& dirname);
};

#endif //HELPER_FUNCTIONS_H