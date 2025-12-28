#ifndef PATH_HPP_INCLUDED
#define PATH_HPP_INCLUDED

#include "application/parameters.hpp" 

namespace application
{
	/**
	 * Check and transform path (if needed)
	 */
	void transform_path(parameters& values);
}

#endif