#include "file/parse_date.hpp"

#include <array>
#include <charconv>
#include <iterator>
#include <stdexcept>
#include <system_error>

#include <boost/date_time/gregorian/greg_date.hpp>
#include <boost/date_time/posix_time/posix_time_config.hpp>

std::invalid_argument get_exception(std::errc ec = std::errc::invalid_argument)
{
	return std::invalid_argument(std::make_error_code(ec).message());
};

namespace file
{
	boost::posix_time::ptime parse_date(const char* first, const char* last)
	{
		// throw if the string is not 19 characters long
		if(std::distance(first, last) != 19)
			throw get_exception();
	
		return parse_date(std::string_view(first, std::distance(first, last)));
	}

	boost::posix_time::ptime parse_date(const std::string& string)
	{
		return parse_date(std::string_view(string.c_str(), string.length()));
	}
	
	boost::posix_time::ptime parse_date(const std::string_view& string)
	{
		// throw if the string is not 19 characters long
		if(string.length() != 19)
			throw get_exception();
		
		// check if the format is correct (on non-numeric parts)
		if(
			(string[4] != ':' && string[4] != '-') ||
			(string[7] != ':' && string[7] != '-') ||
			string[10] != ' ' ||
			string[13] != ':' ||
			string[16] != ':'
		)
			throw get_exception();
		
		// prepare conversion
		std::array string_date = {
			string.substr(0, 4),
			string.substr(5, 2),
			string.substr(8, 2),
			string.substr(11, 2),
			string.substr(14, 2),
			string.substr(17, 2)
		};
		std::array<int, std::size(string_date)> int_date;
		
		{
			auto iterator_string = std::begin(string_date);
			auto iterator_int = std::begin(int_date);
			
			while(
				iterator_string != std::end(string_date) &&
				iterator_int != std::end(int_date)
			)
			{
				// perform the conversion to integer
				auto result = std::from_chars(
					iterator_string->data(),
					std::next(iterator_string->data(), iterator_string->length()),
					*iterator_int
				);
				
				// check if there was any error during conversion
				if(
					result.ec == std::errc::invalid_argument ||
					result.ec == std::errc::result_out_of_range
				)
					throw get_exception(result.ec);
				
				++iterator_string;
				++iterator_int;
			}
		}
		
		// return the date
		return boost::posix_time::ptime(
			boost::gregorian::date(int_date[0], int_date[1], int_date[2]),
			boost::posix_time::time_duration(
				int_date[3], int_date[4], int_date[5]
			)
		);
	}
}
