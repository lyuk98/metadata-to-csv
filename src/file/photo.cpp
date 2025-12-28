#include "file/photo.hpp"

#include <system_error>
#include <utility>

#include <exiv2/bmffimage.hpp>
#include <exiv2/convert.hpp>
#include <exiv2/easyaccess.hpp>
#include <exiv2/exif.hpp>
#include <exiv2/image.hpp>

#include "file/parse_date.hpp"

constexpr std::string_view file_type = "photo";

/**
 * Parse string containing EXIF date to ptime format
 */
boost::posix_time::ptime parse_date(const std::string& string);

namespace file
{
	photo::photo(const std::filesystem::path& path) : file(path) {}
	photo::photo(std::filesystem::path&& path) noexcept : file(path) {}
	photo::photo(const photo& p) : file(p.path) {}
	photo::photo(photo&& p) noexcept : file(std::move(p.path)) {}
	
	photo::information photo::get_information() const
	{
		// enable support for BMFF files
		[[maybe_unused]] static const auto bmff_support = Exiv2::enableBMFF(true);

		// open the media
		auto image = Exiv2::ImageFactory::open(path.string<char>());
		
		// read and retrieve EXIF and XMP metadata
		image->readMetadata();
		const auto& exif = image->exifData();
		const auto& xmp = image->xmpData();
		
		// try to get timestamp from EXIF data
		auto exif_date = Exiv2::dateTimeOriginal(exif);
		
		// check if timestamp exists
		if(exif_date == exif.end())
		{
			// convert XMP to EXIF data
			Exiv2::ExifData exif_from_xmp;
			Exiv2::copyXmpToExif(xmp, exif_from_xmp);
			
			// try to get timestamp from the converted EXIF data
			exif_date = Exiv2::dateTimeOriginal(exif_from_xmp);
			
			// check if timestamp exists
			if(exif_date == exif_from_xmp.end())
			{
				// no valid data detected - throw
				throw std::system_error(
					std::make_error_code(std::errc::not_supported)
				);
			}
		}
	
	 	return {
	 		path.filename(),
	 		std::filesystem::file_size(path),
	 		parse_date(exif_date->value().toString())
	 	};
	}
	
	std::string_view photo::type() const noexcept
	{
		return file_type;
	}
}
