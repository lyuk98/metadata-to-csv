#include "file/detect_mime.hpp"

#include <cerrno>
#include <string>
#include <system_error>

#include <magic.h>

#include "file/photo.hpp"
#include "file/video.hpp"

/**
 * Class to help make use of magic_t
 */
class magic_adaptor
{
public:
	/**
	 * Construct magic_adaptor with given flags
	 */
	explicit magic_adaptor(
		int flags = MAGIC_MIME_TYPE | MAGIC_ERROR | MAGIC_SYMLINK
	);
	/**
	 * Destructor
	 */
	~magic_adaptor();
	
	/**
	 * Get description of the type of given path
	 */
	std::string_view file(const std::filesystem::path& path);

private:
	magic_t cookie;
};

/**
 * Check if a given string starts with given prefix
 */
constexpr bool starts_with(
	const std::string_view& string, const std::string_view& prefix
) noexcept
{
	if(string.length() < prefix.length())
		return false;
	
	auto string_iterator = string.cbegin();
	for(
		auto prefix_iterator = prefix.cbegin();
		prefix_iterator != prefix.cend();
		++prefix_iterator
	)
	{
		if(*prefix_iterator != *(string_iterator++))
			return false;
	}
	
	return true;
}

namespace file
{
	std::string_view detect_mime(const std::filesystem::path& path)
	{
		static magic_adaptor adaptor;
		return adaptor.file(path);
	}
	
	std::unique_ptr<file> get_file(const std::filesystem::path& path)
	{
		using namespace std::literals;
	
		const auto mime = detect_mime(path);
		
		if(starts_with(mime, "image/"sv))
			return std::make_unique<photo>(path);
		else if(starts_with(mime, "video/"sv))
			return std::make_unique<video>(path);
		
		return std::make_unique<file>(path);
	}
}

magic_adaptor::magic_adaptor(int flags) : cookie(magic_open(flags))
{
	if(cookie == NULL)
	{
		throw std::system_error(
			std::error_code(errno, std::generic_category())
		);
	}
	
	if(magic_load(cookie, NULL) != 0)
	{
		magic_close(cookie);
		throw std::system_error(
			std::error_code(errno, std::generic_category())
		);
	}
}

magic_adaptor::~magic_adaptor()
{
	magic_close(cookie);
}

std::string_view magic_adaptor::file(const std::filesystem::path& path)
{
	auto result = magic_file(cookie, path.string().c_str());
	
	if(result == NULL)
	{
		throw std::filesystem::filesystem_error(
			std::string("cannot open file"),
			path,
			std::error_code(magic_errno(cookie), std::generic_category())
		);
	}
	
	return std::string_view(result);
}
