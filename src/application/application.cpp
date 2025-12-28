#include "application/application.hpp"

#include <cstdlib>
#include <exception>
#include <fstream>
#include <iostream>
#include <optional>
#include <string_view>

#include "application/path.hpp"
#include "application/process.hpp"
#include "application/program_options.hpp"

/**
 * Print the error message from the exception occurred
 */
void print_error(const std::exception& exception);

/**
 * Print help message
 */
void print_help();

/**
 * Print the result
 */
void print_result(
	const std::vector<file::file_information>& result,
	std::ostream& output = std::cout
);

namespace application
{
	constexpr std::string_view application_name = "metadata-to-csv";
	constexpr std::string_view application_version = "0.1.0";

	int run(int argc, char** argv)
	{
		std::optional<parameters> parse_result;
	
		// Try and parse the arguments
		try
		{
			parse_result = parse_command_line(argc, argv);
		}
		catch(const std::exception& exception)
		{
			print_error(exception);
			return EXIT_FAILURE;
		}
		
		std::cout.exceptions(
			std::ios_base::badbit | std::ios_base::failbit
		);
		
		// check if there is no data - entering help mode
		if(!parse_result)
		{
			// try and display help
			try
			{
				print_help();
				return EXIT_SUCCESS;
			}
			catch(const std::exception& exception)
			{
				std::cout.clear();
				print_error(exception);
				return EXIT_FAILURE;
			}
		}
		
		// check and transform paths to actually useful ones
		try
		{
			application::transform_path(parse_result.value());
		}
		catch(const std::exception& exception)
		{
			std::cin.clear();
			print_error(exception);
			return EXIT_FAILURE;
		}
		
		// do the actual work
		std::vector<file::file_information> result;
		try
		{
			result = application::process(
				parse_result.value().directory.value()
			);
		}
		catch(const std::exception& exception)
		{
			std::cout.clear();
			print_error(exception);
			return EXIT_FAILURE;
		}
		
		std::fstream output;
		try
		{
			// print to stdout if no output was given
			if(!parse_result.value().output)
				print_result(result, std::cout);
			else
			{
				output.exceptions(
					std::ios_base::badbit | std::ios_base::failbit
				);
				
				// try to open the file
				output.open(
					parse_result.value().output.value(),
					std::ios_base::out | std::ios_base::trunc
				);
				
				// print to file
				print_result(result, output);
			}
		}
		catch(const std::exception& exception)
		{
			std::cout.clear();
			output.clear();

			print_error(exception);
			return EXIT_FAILURE;
		}
		
		return EXIT_SUCCESS;
	}
	
	void print_error_message(const char* message)
	{
		std::cerr << application::application_name << ": " << message << '\n';
	}
}

void print_error(const std::exception& exception)
{
	application::print_error_message(exception.what());
}

void print_help()
{	
	std::cout
		<< application::application_name
		<< " version "
		<< application::application_version
		<< '\n';
	std::cout
		<< "Usage: "
		<< application::application_name
		<< " [-d|--directory directory] [-o|--output output]"
		<< '\n';
	std::cout << '\n';
	application::display_help(std::cout);
	std::cout.flush();
}

void print_result(
	const std::vector<file::file_information>& result, std::ostream& output
)
{
	if(result.empty())
		return;
	
	output << "\"File name\",\"File size\",\"Timestamp\"\n";
	
	for(auto i = std::begin(result); i != std::end(result); ++i)
		output << *i << '\n';
}
