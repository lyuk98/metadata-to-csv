#ifndef FILE_HPP_INCLUDED
#define FILE_HPP_INCLUDED

#include <cstdint>
#include <filesystem>
#include <ostream>
#include <string_view>

#include <boost/date_time/posix_time/ptime.hpp>

namespace file
{
	class file
	{
	public:
		/**
		 * Information of a file
		 */
		struct information
		{
			/**
			 * Filename
			 */
			std::filesystem::path filename;
			/**
			 * File size
			 */
			std::uintmax_t file_size;
			/**
			 * Timestamp
			 */
			boost::posix_time::ptime timestamp;
			
			friend bool operator==(const information& lhs, const information& rhs);
			friend bool operator!=(const information& lhs, const information& rhs);
			friend bool operator<(const information& lhs, const information& rhs);
			friend bool operator<=(const information& lhs, const information& rhs);
			friend bool operator>(const information& lhs, const information& rhs);
			friend bool operator>=(const information& lhs, const information& rhs);
		};

		/**
		 * Constructs the file from given path
		 */
		file(const std::filesystem::path& path);
		/**
		 * Constructs the file from given path (move constructor)
		 */
		file(std::filesystem::path&& path) noexcept;
		/**
		 * Constructs the file from another file
		 */
		file(const file& f);
		/**
		 * Constructs the file from another file (move constructor)
		 */
		file(file&& f) noexcept;
		/**
		 * Destructor
		 */
		virtual ~file() = default;
		
		/**
		 * Get information of a file
		 */
		virtual information get_information() const;
		
		/**
		 * Get the type of the file in string_view
		 */
		virtual std::string_view type() const noexcept;
		
	protected:
		/**
		 * Path of a given file
		 */
		std::filesystem::path path;
	};
	
	using file_information = file::information;
	
	/**
	 * Format file::file_information into std::ostream
	 */
	std::ostream& operator<<(std::ostream& stream, const file_information& information);
}

#endif