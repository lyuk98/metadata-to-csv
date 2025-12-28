#include "application/path.hpp"

#include <algorithm>
#include <array>
#include <iostream>
#include <iterator>
#include <locale>
#include <string>
#include <string_view>
#include <system_error>

/**
 * Get whitespace characters except newline
 */
void get_whitespace();

/**
 * Ask the user for confirmation of overwriting the output file and handle the
 * given input
 */
void prompt_overwrite(const std::filesystem::path& path);

/**
 * Quit application::transform_path() and throw std::filesystem::filesystem_error
 */
void quit_transform(const std::filesystem::path& problematic_path);

namespace application
{
	void transform_path(parameters& values)
	{
		// check if directory exists
		if(!values.directory)
		{
			// assign current path to the directory
			values.directory = std::filesystem::current_path();
		}
		
		// check if output exists
		// if it does not, do nothing (and output to stdout)
		if(values.output)
		{		
			// check if something exists in the path
			if(std::filesystem::exists(values.output.value()))
				prompt_overwrite(values.output.value());
		}
	}
}

void get_whitespace()
{
	while(
		!std::char_traits<char>::eq_int_type(
			std::cin.peek(),
			std::char_traits<char>::eof()
		)
	)
	{
		auto peek = std::char_traits<char>::to_char_type(std::cin.peek());
		
		// break if non-whitespace character or newline was encountered
		if(peek == '\n' || !std::isspace(peek, std::locale::classic()))
			break;
		
		// extract a character
		std::cin.get();
	}
}

void prompt_overwrite(const std::filesystem::path& path)
{
			
	using namespace std::literals;

	constexpr std::array<std::string_view, 2> valid_responses = {
		"y"sv, "yes"sv
	};
	std::array<char, 4> response = { '\0', '\0', '\0', '\0' };

	// ask the user what to do
	std::cerr << path << " already exists. Overwrite? ";
	std::cin.exceptions(
		std::ios_base::badbit | std::ios_base::eofbit | std::ios_base::failbit
	);
	
	// disregard leading spaces
	get_whitespace();

	auto response_iterator = std::begin(response);
	
	// copy input to response
	while(
		!std::char_traits<char>::eq_int_type(
			std::cin.peek(),
			std::char_traits<char>::eof()
		) &&
		response_iterator != std::next(std::begin(response), 3)
	)
	{
		// assign a character if the extracted character is not whitespace
		if(
			std::isspace(
				std::char_traits<char>::to_char_type(std::cin.peek()),
				std::locale::classic()
			)
		)
			break;
		*(response_iterator++) = std::tolower(
			std::char_traits<char>::to_char_type(std::cin.get()),
			std::locale::classic()
		);
	}
	
	// check if there is more left in the input
	if(
		!std::char_traits<char>::eq_int_type(
			std::cin.peek(),
			std::char_traits<char>::eof()
		)
	)
	{
		auto c = std::char_traits<char>::to_char_type(std::cin.peek());
	
		// check if the following character is not a whitespace
		if(!std::isspace(c, std::locale::classic()))
		{
			// even without checking, the input is guaranteed to be invalid
			// quit the process and throw
			quit_transform(path);
		}
		
		// ignore following spaces except newline
		get_whitespace();
		
		// check if there is still some more input left
		if(
			!std::char_traits<char>::eq_int_type(
				std::cin.peek(),
				std::char_traits<char>::eof()
			)
		)
		{
			// check if the remaining sequence starts with something other than
			// a newline character
			if(std::char_traits<char>::to_char_type(std::cin.peek()) != '\n')
			{
				// input contains more than one word - quit and throw
				quit_transform(path);
			}
		}
	}
	
	// construct std::string_view from response and compare it
	const std::string_view response_view(std::data(response));
	if(
		std::none_of(
			std::begin(valid_responses),
			std::end(valid_responses),
			[&response_view](const std::string_view& view) {
				return response_view == view;
			}
		)
	)
	{
		// not a valid response - quit and throw
		quit_transform(path);
	}
}

void quit_transform(const std::filesystem::path& problematic_path)
{
	throw std::filesystem::filesystem_error(
		std::string("cannot write to \'")
			+ problematic_path.string()
			+ std::string("\'"),
		problematic_path,
		std::make_error_code(
			std::errc::file_exists
		)
	);
}

