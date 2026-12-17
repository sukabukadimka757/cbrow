#pragma once
#include <string>

class BrowserCore {
public:
    static std::string getHomeUrl();
    static std::string urlEncode(const std::string& value);
    static std::string normalizeUrl(const std::string& rawInput);
    static std::string extractFirstJsonString(const std::string& jsonArray);
};
