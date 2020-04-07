#pragma once

#include <vector>
#include <string>
#include <chrono>

namespace HelperFunctions
{
	typedef std::chrono::time_point<std::chrono::steady_clock> Timestamp;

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
};