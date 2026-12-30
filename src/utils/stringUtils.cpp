#include "stringUtils.h"

namespace stringUtils {
    std::string trim(const std::string& str) {
        const std::string whitespace = " \t\n\r\f\v";
        const size_t first = str.find_first_not_of(whitespace);
        
        if (first == std::string::npos) {
            return "";
        }
        
        const size_t last = str.find_last_not_of(whitespace);
        return str.substr(first, (last - first + 1));
    }

    std::string tolower(const std::string& str) {
        std::string result;
        for (unsigned char c : str) {
            result += static_cast<char>(std::tolower(c));
        }
        return result;
    }
}
