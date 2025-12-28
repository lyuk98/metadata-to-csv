#include "application/process.hpp"

#include <algorithm>
#include <exception>

#include "application/application.hpp"
#include "file/detect_mime.hpp"

namespace application
{
	std::vector<file::file_information> process(
		const std::filesystem::path& path
	)
	{
		std::vector<file::file::information> result;
		
		for(const auto& entry : std::filesystem::directory_iterator(path))
		{
			std::unique_ptr<file::file> entry_pointer;
			
			try
			{
				entry_pointer = file::get_file(entry);
				result.push_back(entry_pointer->get_information());
			}
			catch(const std::exception& exception_1)
			{
				if(entry_pointer)
				{
					if(entry_pointer->type() == "file")
					{
						application::print_error_message(exception_1.what());
						
						continue;
					}
				}

				try
				{
					result.push_back(file::file(entry).get_information());
				}
				catch(const std::exception& exception_2)
				{
					application::print_error_message(exception_2.what());
				}
			}
		}
		
		// sort the result
		std::sort(std::begin(result), std::end(result));
		
		return result;
	}
}
