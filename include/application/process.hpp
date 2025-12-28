#ifndef PROCESS_HPP_INCLUDED
#define PROCESS_HPP_INCLUDED

#include <vector>

#include "file/file.hpp"

namespace application
{
	/**
	 * Process the list of files
	 */
	std::vector<file::file_information> process(
		const std::filesystem::path& path
	);
}

#endif