#ifndef PROGRAM_OPTIONS_HPP_INCLUDED
#define PROGRAM_OPTIONS_HPP_INCLUDED

#include <ostream>

#include "application/parameters.hpp"

namespace application
{	
	/**
	 * Parse user-provided command-line arguments
	 */
	std::optional<parameters> parse_command_line(int argc, char** argv);
	
	/**
	 * Print help message to given stream
	 */
	void display_help(std::ostream& os);
}

#endif