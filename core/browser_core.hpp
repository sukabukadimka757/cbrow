#pragma once
#include <string>

class BrowserCore {
public:
    static std::string getHomeUrl();
    static std::string urlEncode(const std::string& value);
    static std::string normalizeUrl(const std::string& rawInput);
    static std::string extractFirstJsonString(const std::string& jsonArray);
};#include "browser_core.hpp"
#include <algorithm>
#include <cctype>
#include <iomanip>
#include <sstream>

std::string BrowserCore::getHomeUrl() {
    return "https://duckduckgo.com";
}

std::string BrowserCore::urlEncode(const std::string& value) {
    std::ostringstream escaped;
    escaped.fill('0');
    escaped << std::hex;

    for (unsigned char c : value) {
        if (std::isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
            escaped << c;
        } else if (c == ' ') {
            escaped << '+';
        } else {
            escaped << '%' << std::uppercase << std::setw(2) << int(c) << std::nouppercase;
        }
    }
    return escaped.str();
}

std::string BrowserCore::normalizeUrl(const std::string& rawInput) {
    auto start = rawInput.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) {
        return getHomeUrl();
    }
    auto end = rawInput.find_last_not_of(" \t\r\n");
    std::string input = rawInput.substr(start, end - start + 1);

    std::string lower = input;
    std::transform(lower.begin(), lower.end(), lower.begin(),
                   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });

    if (lower.rfind("http://", 0) == 0 ||
        lower.rfind("https://", 0) == 0 ||
        lower.rfind("about:", 0) == 0) {
        return input;
    }

    bool hasSpace = (input.find(' ') != std::string::npos);
    bool hasDot = (input.find('.') != std::string::npos);
    bool isLocalhost = (lower.rfind("localhost", 0) == 0);

    if (!hasSpace && (hasDot || isLocalhost)) {
        return "https://" + input;
    }

    return "https://duckduckgo.com/?q=" + urlEncode(input);
}

std::string BrowserCore::extractFirstJsonString(const std::string& jsonArray) {
    std::size_t pos = jsonArray.find('"');
    if (pos == std::string::npos) {
        return "";
    }
    ++pos;

    std::string out;
    while (pos < jsonArray.size()) {
        char c = jsonArray[pos++];
        if (c == '\\' && pos < jsonArray.size()) {
            char next = jsonArray[pos++];
            switch (next) {
                case '"':  out.push_back('"');  break;
                case '\\': out.push_back('\\'); break;
                case '/':  out.push_back('/');  break;
                case 'n':  out.push_back('\n'); break;
                case 'r':  out.push_back('\r'); break;
                case 't':  out.push_back('\t'); break;
                default:   out.push_back(next); break;
            }
        } else if (c == '"') {
            break;
        } else {
            out.push_back(c);
        }
    }
    return out;
}
