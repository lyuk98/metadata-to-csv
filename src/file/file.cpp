#include "file/file.hpp"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <locale>
#include <ratio>
#include <utility>

#include <boost/date_time/posix_time/posix_time_io.hpp>

constexpr std::string_view file_type = "file";

/**
 * Convert time point of an arbitrary clock to the one of
 * std::chrono::system_clock
 */
template<typename time_point_type>
std::tm to_tm(const time_point_type& time_point)
{
	static const auto now = std::make_pair(
		time_point_type::clock::now(),
		std::chrono::system_clock::now()
	);
	
	const auto intermediate = (
		std::chrono::time_point_cast<std::chrono::system_clock::duration>(
			time_point - now.first + now.second
		)
	);
	
	const auto result_time_t = std::chrono::system_clock::to_time_t(
		intermediate
	);
	
	const auto result = std::localtime(&result_time_t);
	
	return *result;
}

/**
 * Convert std::filesystem::file_time_type to boost::posix_time::ptime
 */
boost::posix_time::ptime file_time_to_ptime(
	const std::filesystem::file_time_type& file_time
);

namespace file
{
	file::file(const std::filesystem::path& path) : path(path) {}
	file::file(std::filesystem::path&& path) noexcept : path(path) {}
	file::file(const file& f) : path(f.path) {}
	file::file(file&& f) noexcept : path(std::move(f.path)) {}
	
	file::information file::get_information() const
	{
		return {
	 		path.filename(),
	 		std::filesystem::file_size(path),
	 		file_time_to_ptime(std::filesystem::last_write_time(path))
	 	};
	}
	
	std::string_view file::type() const noexcept
	{
		return file_type;
	}
	
	std::ostream& operator<<(std::ostream& stream, const file_information& information)
	{
		static const std::locale locale(
			std::locale::classic(),
			new boost::posix_time::time_facet("%Y-%m-%d %H:%M:%S")
		);

		stream
			<< std::quoted(information.filename.string(), '"', '"')
			<< ",\""
			<< information.file_size
			<< "\",\"";
		
		const auto previous_locale = stream.imbue(locale);
		stream << information.timestamp << '"';
		
		stream.imbue(previous_locale);
		
		return stream;
	}
	
	bool operator==(const file_information& lhs, const file_information& rhs)
	{
		return (
			(lhs.file_size == rhs.file_size) &&
			(lhs.timestamp == rhs.timestamp) &&
			(lhs.filename == rhs.filename)
		);
	}
	
	bool operator!=(const file_information& lhs, const file_information& rhs)
	{
		return !(lhs == rhs);
	}
	
	bool operator<(const file_information& lhs, const file_information& rhs)
	{
		return (
			(lhs.timestamp != rhs.timestamp) ?
			(lhs.timestamp < rhs.timestamp) :
			(lhs.filename < rhs.filename)
		);
	}
	
	bool operator<=(const file_information& lhs, const file_information& rhs)
	{
		return !(rhs < lhs);
	}
	
	bool operator>(const file_information& lhs, const file_information& rhs)
	{
		return rhs < lhs;
	}
	
	bool operator>=(const file_information& lhs, const file_information& rhs)
	{
		return !(lhs < rhs);
	}
}

boost::posix_time::ptime file_time_to_ptime(
	const std::filesystem::file_time_type& file_time
)
{
	auto time = to_tm(file_time);

	return boost::posix_time::ptime(
		boost::gregorian::date(
			1900 + time.tm_year,
			1 + time.tm_mon,
			time.tm_mday
		),
		boost::posix_time::time_duration(
			time.tm_hour, time.tm_min, time.tm_sec
		)
	);
}
