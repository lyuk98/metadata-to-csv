#ifndef DETECT_MIME_HPP_INCLUDED
#define DETECT_MIME_HPP_INCLUDED

#include <memory>
#include <string_view>

#include "file/file.hpp"

namespace file
{
	/**
	 * Check MIME from the path given
	 */
	std::string_view detect_mime(const std::filesystem::path& path);
	
	/**
	 * Get appropriate type of file::file from the given path
	 */
	std::unique_ptr<file> get_file(const std::filesystem::path& path);
}

#endif