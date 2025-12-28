#include "file/video.hpp"

#include <algorithm>
#include <cstdint>
#include <iterator>
#include <stdexcept>
#include <system_error>
#include <type_traits>
#include <utility>

#include <boost/date_time/posix_time/posix_time_duration.hpp>
#include <MediaInfo/MediaInfo.h>

#include "file/parse_date.hpp"

constexpr std::string_view file_type = "video";

/**
 * Apply time difference to the given time
 */
boost::posix_time::ptime apply_time_difference(const boost::posix_time::ptime& time);

/**
 * String types other than std::string and std::wstring and their views are not
 * supported
 */
template<typename string_type>
std::string to_string(const string_type& string) = delete;

/**
 * Convert std::string to type of std::string
 */
template<>
std::string to_string(const std::string& string);

/**
 * Convert std::string_view to type of std::string
 */
template<>
std::string to_string(const std::string_view& string);

/**
 * Convert std::wstring to type of std::string
 */
template<>
std::string to_string(const std::wstring& string);

/**
 * Convert std::wstring_view to type of std::string
 */
template<>
std::string to_string(const std::wstring_view& string);

namespace file
{
	video::video(const std::filesystem::path& path) : file(path) {}
	video::video(std::filesystem::path&& path) noexcept : file(path) {}
	video::video(const video& v) : file(v.path) {}
	video::video(video&& v) noexcept : file(std::move(v.path)) {}
	
	video::information video::get_information() const
	{
		[[maybe_unused]] static const auto no_internet =
			MediaInfoLib::MediaInfo::Option_Static(__T("Internet"), __T("No"));
	
		// open the media
		MediaInfoLib::MediaInfo media;
		if(!media.Open(path.string<MediaInfoLib::Char>()))
		{
			// file was not opened - throw
			throw std::system_error(std::make_error_code(std::errc::io_error));
		}
		
		auto timestamp_string = media.Get(
			MediaInfoLib::stream_t::Stream_General,
			0,
			__T("Encoded_Date")
		);
		media.Close();
		
		// check if the length of the string is in line with expected format
		if(timestamp_string.length() != 23)
		{
			throw std::invalid_argument(
				std::make_error_code(std::errc::invalid_argument).message()
			);
		}
		
		{
			constexpr std::basic_string_view<MediaInfoLib::Char> utc = __T("UTC ");
			if(
				!std::equal(
					std::begin(utc),
					std::end(utc),
					std::begin(timestamp_string)
				)
			)
			{
				// does not start with "UTC " - throw
				throw std::invalid_argument(
					std::make_error_code(std::errc::invalid_argument).message()
				);
			}
		}
		
		auto timestamp = to_string(
			std::basic_string_view<MediaInfoLib::Char>(
				std::next(timestamp_string.c_str(), 4),
				timestamp_string.length() - 4
			)
		);
	
	 	return {
	 		path.filename(),
	 		std::filesystem::file_size(path),
	 		apply_time_difference(parse_date(timestamp))
	 	};
	}
	
	std::string_view video::type() const noexcept
	{
		return file_type;
	}
}

boost::posix_time::ptime apply_time_difference(const boost::posix_time::ptime& time)
{
	static const auto local_time_t = std::time(nullptr);
	static const auto local_tm = std::gmtime(&local_time_t);
	static const auto current_time_t = std::mktime(local_tm);
	
	static const auto current_time = std::chrono::system_clock::from_time_t(
		current_time_t
	);
	static const auto local_time = std::chrono::system_clock::from_time_t(
		local_time_t
	);
	
	auto offset = std::chrono::duration_cast<std::chrono::minutes>(
		local_time - current_time
	).count();
	
	if(offset < 0)
		return time - boost::posix_time::minutes(-offset);
	
	return time + boost::posix_time::minutes(offset);
}

template<>
std::string to_string(const std::string& string)
{
	return string;
}

template<>
std::string to_string(const std::string_view& string)
{
	return std::string(string);
}

template<>
std::string to_string(const std::wstring& string)
{
	return to_string(std::wstring_view(string.c_str(), string.length()));
}

template<>
std::string to_string(const std::wstring_view& string)
{
	constexpr auto substitute = [](wchar_t c){
		switch(c)
		{
		case L' ':
			return ' ';
		case L'-':
			return '-';
		case L'0':
			return '0';
		case L'1':
			return '1';
		case L'2':
			return '2';
		case L'3':
			return '3';
		case L'4':
			return '4';
		case L'5':
			return '5';
		case L'6':
			return '6';
		case L'7':
			return '7';
		case L'8':
			return '8';
		case L'9':
			return '9';
		case L':':
			return ':';
		default:
			throw std::invalid_argument(
				std::make_error_code(std::errc::invalid_argument).message()
			);
		}
	};
	
	std::string result;
	result.reserve(string.length());
	
	std::transform(
		std::begin(string),
		std::end(string),
		std::back_inserter(result),
		substitute
	);
	
	return result;
}
