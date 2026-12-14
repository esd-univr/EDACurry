/// @file   utility.cpp
/// @author Enrico Fraccaroli (enrico.fraccaroli@gmail.com)
/// @copyright Copyright (c) 2021 sydelity.net (info@sydelity.com)
/// Distributed under the MIT License (MIT) (See accompanying LICENSE file or
///  copy at http://opensource.org/licenses/MIT)

#include "edacurry/utility/utility.hpp"

#include <cstdio>
#include <cstdlib>

namespace edacurry::utility
{
std::string format_double(double value)
{
    char buffer[64];
    std::snprintf(buffer, sizeof(buffer), "%g", value);
    if (std::strtod(buffer, nullptr) == value)
        return buffer;
    for (int precision = 7; precision <= 17; ++precision) {
        std::snprintf(buffer, sizeof(buffer), "%.*g", precision, value);
        if (std::strtod(buffer, nullptr) == value)
            break;
    }
    return buffer;
}

double scale_decimal(const std::string &number, int exponent)
{
    std::string mantissa = number;
    long base            = 0;
    const auto e         = number.find_first_of("eE");
    if (e != std::string::npos) {
        mantissa = number.substr(0, e);
        base     = std::strtol(number.c_str() + e + 1, nullptr, 10);
    }
    const std::string scaled = mantissa + "e" + std::to_string(base + exponent);
    return std::strtod(scaled.c_str(), nullptr);
}

bool starts_with(const std::string &source, const std::string &prefix, bool sensitive, int n)
{
    if (&prefix == &source) {
        return true;
    }
    if (prefix.length() > source.length()) {
        return false;
    }
    if (source.empty() || prefix.empty()) {
        return false;
    }
    std::string::const_iterator it0 = source.begin(), it1 = prefix.begin();
    if (sensitive) {
        while ((it1 != prefix.end()) && ((*it1) == (*it0))) {
            if ((n > 0) && (--n <= 0)) {
                return true;
            }
            ++it0, ++it1;
        }
    } else {
        while ((it1 != prefix.end()) && (tolower(*it1) == tolower(*it0))) {
            if ((n > 0) && (--n <= 0)) {
                return true;
            }
            ++it0, ++it1;
        }
    }
    return it1 == prefix.end();
}

} // namespace edacurry::utility