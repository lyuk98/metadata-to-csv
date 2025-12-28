#include "application/program_options.hpp"

#include <string>

#include <boost/program_options/options_description.hpp>
#include <boost/program_options/parsers.hpp>
#include <boost/program_options/value_semantic.hpp>
#include <boost/program_options/variables_map.hpp>

/**
 * Check program options given upon program run
 */
boost::program_options::variables_map check_options(
	int argc,
	char** argv,
	const boost::program_options::options_description& description
);

/*
 * Populate and get program options available for this program
 */
boost::program_options::options_description get_description();

/**
 * Get a global instance of options_description instance
 */
const boost::program_options::options_description& get_description_global();

/**
 * Get the result from the map
 */
std::optional<application::parameters> get_values(
	const boost::program_options::variables_map& variables_map
);

namespace application
{
	std::optional<parameters> parse_command_line(int argc, char** argv)
	{
		// potentially useful variables
		std::filesystem::path directory;
		std::optional<std::filesystem::path> output;
	
		// parse options
		auto variables_map = check_options(argc, argv, get_description_global());
		
		return get_values(variables_map);
	}
	
	void display_help(std::ostream& os)
	{
		os << get_description_global() << '\n';
	}
}

boost::program_options::variables_map check_options(
	int argc,
	char** argv,
	const boost::program_options::options_description& description
)
{
	// parse command line
	boost::program_options::variables_map map;
	boost::program_options::store(
		boost::program_options::parse_command_line(
			argc,
			argv,
			description
		),
		map
	);
	boost::program_options::notify(map);
	
	return map;
}

boost::program_options::options_description get_description()
{
	// declare supported options
	boost::program_options::options_description description("Available options");
	description.add_options(
	)(
		"help,h",
		"Show this message"
	)(
		"directory,d",
		boost::program_options::value<std::string>(),
		"Directory to scan (defaults to current directory)"
	)(
		"output,o",
		boost::program_options::value<std::string>(),
		"Destination file (defaults to stdout)"
	);
	
	return description;
}

const boost::program_options::options_description& get_description_global()
{
	static auto description = get_description();
	return description;
}

std::optional<application::parameters> get_values(
	const boost::program_options::variables_map& variables_map
)
{
	// check if the user needs help
	if(variables_map.count("help"))
	{
		// return optional without value
		return std::nullopt;
	}
	
	application::parameters values;

	// look up the options entered
	auto directory_find = variables_map.find("directory");
	auto output_find = variables_map.find("output");
	
	if(directory_find != std::end(variables_map))
	{
		// directory was provided - assign the path
		values.directory = directory_find->second.as<std::string>();
	}
	
	if(output_find != std::end(variables_map))
	{
		// output path was provided - assign the variable
		values.output = output_find->second.as<std::string>();
	}
	
	return values;
}
