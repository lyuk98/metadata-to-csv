#ifndef VIDEO_HPP_INCLUDED
#define VIDEO_HPP_INCLUDED

#include "file/file.hpp"

namespace file
{
	class video : public file
	{
	public:
		/**
		 * Constructs the video file from given path
		 */
		video(const std::filesystem::path& path);
		/**
		 * Constructs the video file from given path (move constructor)
		 */
		video(std::filesystem::path&& path) noexcept;
		/**
		 * Constructs the video file from another video file
		 */
		video(const video& v);
		/**
		 * Constructs the video file from another video file (move constructor)
		 */
		video(video&& v) noexcept;
		
		/**
		 * Get information of a video file
		 */
		information get_information() const override;
		
		/**
		 * Get the type of the video in string_view
		 */
		std::string_view type() const noexcept override;
	};
}

#endif