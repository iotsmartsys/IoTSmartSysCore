#pragma once
#include <string>

namespace iotsmartsys::core::settings
{

    struct ApiConfig
    {
        std::string url;
        std::string key;
        std::string basic_auth; // Legacy member retained for source compatibility.

        bool isValid() const
        {
            return (!url.empty() && !key.empty());
        }

        bool hasChanged(const ApiConfig &other) const
        {
            return (key != other.key || url != other.url);
        }
    };

} // namespace iotsmartsys::core::settings