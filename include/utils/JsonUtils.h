#pragma once

#include <json.hpp>

namespace my::json
{

using Json = nlohmann::json;


/// @param str string to parse
/// @param json output parameter
/// @note to be check `is_object` later
/// @return return true if json is valid
inline bool parse(const std::string& str, Json& json)
{
    json = nlohmann::json::parse(str, nullptr, false);
    if (json.is_discarded())
        return false;

    return true;
}
} // namespace my::json
