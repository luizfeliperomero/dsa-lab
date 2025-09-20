#ifndef SHARED_ERROR_H_
#define SHARED_ERROR_H_

#include <format>
#include <string_view>

namespace dsa {
	enum class Error {
		kInvalidIndex,
		kNotFound
	};
}

template <>
struct std::formatter<dsa::Error>
{
    constexpr auto parse(std::format_parse_context& ctx)
    {
        return ctx.begin();
    }

    auto format(const dsa::Error& e, std::format_context& ctx) const
    {
        std::string_view name = "Unknown";
        switch(e)
        {
            case dsa::Error::kNotFound:    name = "Not Found"; break;
            case dsa::Error::kInvalidIndex: name = "Invalid Index"; break;
        }
        return std::format_to(ctx.out(), "{}", name);
    }
};

#endif
