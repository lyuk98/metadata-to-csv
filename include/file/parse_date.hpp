#ifndef PARSE_DATE_HPP_INCLUDED
#define PARSE_DATE_HPP_INCLUDED

#include <string>
#include <string_view>

#include <boost/date_time/posix_time/ptime.hpp>

namespace file
{
	/**
	 * Parse a range of characters containing date to ptime format
	 */
	boost::posix_time::ptime parse_date(const char* first, const char* last);

	/**
	 * Parse a string containing date to ptime format
	 */
	boost::posix_time::ptime parse_date(const std::string& string);

	/**
	 * Parse a string view containing date to ptime format
	 */
	boost::posix_time::ptime parse_date(const std::string_view& string);
}

#endif