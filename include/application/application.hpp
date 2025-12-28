#ifndef APPLICATION_HPP_INCLUDED
#define APPLICATION_HPP_INCLUDED

namespace application
{
	/**
	 * Run the application
	 */
	int run(int argc, char** argv);
	
	/**
	 * Print the error message
	 */
	void print_error_message(const char* message);
}

#endif