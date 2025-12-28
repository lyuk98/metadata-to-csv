#ifndef PHOTO_HPP_INCLUDED
#define PHOTO_HPP_INCLUDED

#include "file/file.hpp"

namespace file
{
	class photo : public file
	{
	public:
		/**
		 * Constructs the photo file from given path
		 */
		photo(const std::filesystem::path& path);
		/**
		 * Constructs the photo file from given path (move constructor)
		 */
		photo(std::filesystem::path&& path) noexcept;
		/**
		 * Constructs the photo file from another photo file
		 */
		photo(const photo& p);
		/**
		 * Constructs the photo file from another photo file (move constructor)
		 */
		photo(photo&& p) noexcept;
		
		/**
		 * Get information of a video file
		 */
		information get_information() const override;
		
		/**
		 * Get the type of the photo in string_view
		 */
		std::string_view type() const noexcept override;
	};
}

#endif