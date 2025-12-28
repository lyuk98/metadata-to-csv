#ifndef PARAMETERS_HPP_INCLUDED
#define PARAMETERS_HPP_INCLUDED

#include <filesystem>
#include <optional>

namespace application
{
	/**
	 * Parameters needed for operation
	 */
	struct parameters
	{
		/**
		 * Directory to scan
		 */
		std::optional<std::filesystem::path> directory;
		/*
		 * Destination file
		 */
		std::optional<std::filesystem::path> output;
	};
}

#endif