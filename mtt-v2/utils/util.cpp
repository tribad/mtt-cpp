//
//  Modul-Name     : util.cpp
//  Author(s)      : Hans-Juergen Lange
//
//  Copyrights 2026 by 'Hans-Jürgen Lange' <hjl@simulated-universe.de>. All rights reserved.
//
// Permission is hereby granted, free of charge, to any person obtaining a copy of
// this software and associated documentation files (the “Software”), to deal in the
// Software without restriction, including without limitation the rights to use, copy,
// modify, merge, publish, distribute, sublicense, and/or sell copies of the Software,
// and to permit persons to whom the Software is furnished to do so, subject to the
// following conditions:
//
// The above copyright notice and this permission notice shall be included in all
// copies or substantial portions of the Software.
//
// THE SOFTWARE IS PROVIDED “AS IS”, WITHOUT WARRANTY OF ANY KIND, EXPRESS OR IMPLIED,
// INCLUDING BUT NOT LIMITED TO THE WARRANTIES OF MERCHANTABILITY, FITNESS FOR A
// PARTICULAR PURPOSE AND NONINFRINGEMENT. IN NO EVENT SHALL THE AUTHORS OR COPYRIGHT
// HOLDERS BE LIABLE FOR ANY CLAIM, DAMAGES OR OTHER LIABILITY, WHETHER IN AN ACTION OF
// CONTRACT, TORT OR OTHERWISE, ARISING FROM, OUT OF OR IN CONNECTION WITH THE SOFTWARE
// OR THE USE OR OTHER DEALINGS IN THE SOFTWARE.
#include <string>
#include <string_view>
#include <vector>
#include <utility>
#include <filesystem>
#include <algorithm>
#include <cctype>
#include <cerrno>
#include <cstdlib>
#include <unistd.h>
#include <pwd.h>
#include <sys/stat.h>
#include "util.h"
namespace util
{
//
// @brief Remove leading and trailing whitespace from a string.
//
// @param[in]     aText  The input string.
//
// @return The trimmed string.
//
std::string trim(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibsSDscWAeYc=
    size_t start;
    size_t end;

    // Remove leading whitespace
    start = result.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) {
        result.clear();
    } else {
        // Remove trailing whitespace
        end = result.find_last_not_of(" \t\n\r\f\v");
        result = result.substr(start, end - start + 1);
    }
// End-Of-UDC:AAAAAAGibsSDscWAeYc=
    return  (result);
}

//
// @brief Convert all characters in a string to lowercase.
//
// @param[in]     aText  The input string.
//
// @return The lowercase string.
//
std::string tolower(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibt8lScWwevI=
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return std::tolower(c); });
// End-Of-UDC:AAAAAAGibt8lScWwevI=
    return  (result);
}

//
// @brief Convert all characters in a string to uppercase.
//
// @param[in]     aText  The input string.
//
// @return The uppercase string.
//
std::string toupper(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuBgbMW6DoU=
    if (!result.empty()) {
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char c){ return std::toupper(c); });
    }
// End-Of-UDC:AAAAAAGibuBgbMW6DoU=
    return  (result);
}

//
// @brief Replace special characters (.,;:/() -) with underscores.
//
// @param[in]     aText  The input string.
//
// @return The normalized string.
//
std::string normalize(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuBmMsXBx+w=
    std::string to_replace;

    to_replace = "_.,;:/() -";
    for (auto& c : result) {
        if (to_replace.find(c) != std::string::npos) {
            c = '_';
        }
    }
// End-Of-UDC:AAAAAAGibuBmMsXBx+w=
    return  (result);
}

//
// @brief Escape special characters (
//
// , \t, \\, ", \r, \b).
//
// @param[in]     aText  The input string.
//
// @return The escaped string.
//
std::string escape(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuBqc8XI4hk=
    std::string escaped;

    for (char c : result) {
        switch (c) {
            case '\n': escaped += "\\n"; break;
            case '\t': escaped += "\\t"; break;
            case '\\': escaped += "\\\\"; break;
            case '"':  escaped += "\\\""; break;
            case '\r': escaped += "\\r"; break;
            case '\b': escaped += "\\b"; break;
            default:   escaped += c; break;
        }
    }
    result = escaped;
// End-Of-UDC:AAAAAAGibuBqc8XI4hk=
    return  (result);
}

//
// @brief Escape HTML special characters (&, <, >, ", ').
//
// @param[in]     aText  The input string.
//
// @return The HTML-escaped string.
//
std::string escapeHTML(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuB5+8XPG3I=
    std::string escaped;

    for (char c : result) {
        switch (c) {
            case '&':  escaped += "&amp;";  break;
            case '<':  escaped += "&lt;";   break;
            case '>':  escaped += "&gt;";   break;
            case '"':  escaped += "&quot;"; break;
            case '\'': escaped += "&apos;"; break;
            default:   escaped += c;       break;
        }
    }
    result = escaped;
// End-Of-UDC:AAAAAAGibuB5+8XPG3I=
    return  (result);
}

//
// @brief Convert HTML entities ('&gt;', '&lt;', '&quot;', '&apos;', '&amp;') back to their character
//
// equivalents.
//
// @param[in]     aText  The input string.
//
// @return The unescaped string.
//
std::string fromHTML(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuB9U8XWjHk=
    size_t pos = 0;

    static const struct {
        std::string_view entity;
        char             replacement;
    } replacements[] = {
        {"&gt;",  '>'}, {"&lt;",  '<'}, {"&quot;", '"'},
        {"&apos;", '\''}, {"&amp;", '&'}
    };
    for (const auto& [entity, repl] : replacements) {
        while ((pos = result.find(entity, pos)) != std::string::npos) {
            // Check if entity is protected by single quotes
            bool protected_ = false;
            size_t quote_before = result.rfind('\'', pos);
            size_t quote_after = result.find('\'', pos + entity.size());
            if (quote_before != std::string::npos && quote_after != std::string::npos) {
                protected_ = true;
            }
            if (!protected_) {
                result.replace(pos, entity.size(), 1, repl);
                pos += 1;
            } else {
                pos += entity.size();
            }
        }
    }
// End-Of-UDC:AAAAAAGibuB9U8XWjHk=
    return  (result);
}

//
// @brief Replace spaces and slashes with dashes.
//
// @param[in]     aText  The input string.
//
// @return The string with dashes.
//
std::string toDash(std::string_view aText) {
    std::string result (aText);
// User-Defined-Code:AAAAAAGibuCAYcXdir4=
    for (auto& c : result) {
        if (c == ' ' || c == '/') {
            c = '-';
        }
    }
// End-Of-UDC:AAAAAAGibuCAYcXdir4=
    return  (result);
}

//
// @brief Split a string into tokens using the specified delimiter characters.
//
// Empty tokens are removed. Each token is trimmed of leading and trailing whitespace.
//
// @param[in]     aLine      The input string.
// @param[in]     aDelimiter The delimiter characters.
//
// @return The vector of tokens.
//
std::vector<std::string> tokenize(std::string_view aLine, std::string_view aDelimiter) {
    std::vector<std::string> result;
// User-Defined-Code:AAAAAAGibuCDc8Xk4VI=
    size_t start = 0;
    size_t pos;

    while ((pos = aLine.find_first_of(aDelimiter, start)) != std::string_view::npos) {
        std::string token(aLine.substr(start, pos - start));
        token = trim(token);
        if (!token.empty()) {
            result.push_back(std::move(token));
        }
        start = pos + 1;
    }
    if (start < aLine.size()) {
        std::string token(aLine.substr(start));
        token = trim(token);
        if (!token.empty()) {
            result.push_back(std::move(token));
        }
    }
// End-Of-UDC:AAAAAAGibuCDc8Xk4VI=
    return  (result);
}

//
// @brief Parse a type list from text.
//
// Expects entries in the format "namespace::type" or "type".
// Entries are separated by commas. Template parameters (<...>) are handled.
//
// @param[in]     aText  The input string containing type definitions.
//
// @return The vector of (namespace, type) pairs.
//
std::vector<std::pair<std::string, std::string>> typelist(std::string_view aText) {
    std::vector<std::pair<std::string, std::string>> result;
// User-Defined-Code:AAAAAAGibuCGgsXrZBY=
    int         state     = 0;
    int         paralevel = 0;
    std::string ident;
    std::string ns;
    std::string typ;

    auto emit = [&]() {
        if (!ns.empty() && !typ.empty()) {
            result.emplace_back(ns, typ);
        }
        ns.clear();
        typ.clear();
    };

    for (char c : aText) {
        switch (state) {
        case 0: // start of some item must start with a alpha
            if (std::isalpha(static_cast<unsigned char>(c))) {
                state = 1;
                ident += c;
            }
            break;
        case 1: // now wait until end. can be any alnum
            if (std::isalnum(static_cast<unsigned char>(c)) || c == '*' || c == '&' || c == '_') {
                ident += c;
            } else if (c == ':') {
                ns = ident;
                ident.clear();
                state = 2; // wait for other colon
            } else if (c == '<') {
                paralevel++;
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            } else if (c == ',') {
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            } else if (c == '>') {
                paralevel--;
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            }
            break;
        case 2: // wait for second colon
            if (c == ':') {
                state = 3; // typename follows
            } else {
                // abort because of syntax error
            }
            break;
        case 3:
            if (std::isalpha(static_cast<unsigned char>(c))) {
                ident += c;
                state = 4; // more typename
            }
            break;
        case 4: // more typename
            if (std::isalnum(static_cast<unsigned char>(c)) || c == '*' || c == '&' || c == '_') {
                ident += c;
            } else if (c == '<') {
                paralevel++;
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            } else if (c == ',') {
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            } else if (c == '>') {
                paralevel--;
                state = 0;
                typ = ident;
                ident.clear();
                emit();
            }
            break;
        default:
            break;
        }
    }
    if (state == 4 || state == 1) {
        result.emplace_back(ns, ident);
    }
// End-Of-UDC:AAAAAAGibuCGgsXrZBY=
    return  (result);
}

//
// @brief Get the current working directory.
//
// @return The current working directory path.
//
std::string getcwd() {
    std::string result;
// User-Defined-Code:AAAAAAGibuCJ8sXyoFg=
    char buf[4096];

#if defined(_WIN32) || defined(_WIN64)
    if (_getcwd(buf, sizeof(buf)) != nullptr) {
        result = buf;
    }
#else
    if (::getcwd(buf, sizeof(buf)) != nullptr) {
        result = buf;
    }
#endif
// End-Of-UDC:AAAAAAGibuCJ8sXyoFg=
    return  (result);
}

//
// @brief Create a directory.
//
// If aCreateParents is true, all parent directories are created as well.
//
// @param[in]     aPath          The directory path to create.
// @param[in]     aMode          The permission mode (default 0755).
// @param[in]     aCreateParents Whether to create parent directories (default true).
//
// @return 0 on success
//         -1 on error.
//
int mkdir(std::string_view aPath, int aMode, bool aCreateParents) {
    int result (-1);
// User-Defined-Code:AAAAAAGibuCNesX5r+4=
    int rc;
    size_t i;
    std::string path;

#if defined(_WIN32) || defined(_WIN64)
    (void)aMode;
    if (aCreateParents) {
        for (i = 0; i < aPath.size(); ++i) {
            path += aPath[i];
            if (aPath[i] == '/' || aPath[i] == '\\') {
                rc = _mkdir(path.c_str());
                if (rc != 0 && errno != EEXIST) {
                    return rc;
                }
            }
        }
        if (!path.empty() && path.back() != '/' && path.back() != '\\') {
            rc = _mkdir(path.c_str());
            if (rc != 0 && errno != EEXIST) {
                return rc;
            }
        }
        return 0;
    } else {
        return _mkdir(aPath.data());
    }
#else
    if (aCreateParents) {
        for (i = 0; i < aPath.size(); ++i) {
            path += aPath[i];
            if (aPath[i] == '/') {
                rc = ::mkdir(path.c_str(), aMode);
                if (rc != 0 && errno != EEXIST) {
                    return rc;
                }
            }
        }
        if (!path.empty() && path.back() != '/') {
            rc = ::mkdir(path.c_str(), aMode);
            if (rc != 0 && errno != EEXIST) {
                return rc;
            }
        }
        return 0;
    } else {
        return ::mkdir(aPath.data(), aMode);
    }
#endif
// End-Of-UDC:AAAAAAGibuCNesX5r+4=
    return  (result);
}

//
// @brief Change the current working directory.
//
// @param[in]     aPath  The target directory path.
//
// @return 0 on success
//         -1 on error.
//
int chdir(std::string_view aPath) {
    int result (-1);
// User-Defined-Code:AAAAAAGibuCQusYAH2c=
    result = -1;
#if defined(_WIN32) || defined(_WIN64)
    result = _chdir(aPath.data());
#else
    result = chdir(aPath.data());
#endif
// End-Of-UDC:AAAAAAGibuCQusYAH2c=
    return  (result);
}

//
// @brief Remove an empty directory.
//
// @param[in]     aPath  The directory path to remove.
//
// @return 0 on success
//         -1 on error.
//
int rmdir(std::string_view aPath) {
    int result (-1);
// User-Defined-Code:AAAAAAGibuCUGsYHp0k=
    result = -1;
#if defined(_WIN32) || defined(_WIN64)
    result = _rmdir(aPath.data());
#else
    result = rmdir(aPath.data());
#endif
// End-Of-UDC:AAAAAAGibuCUGsYHp0k=
    return  (result);
}

//
// @brief Get the user's home directory.
//
// On Linux, uses getpwuid_r(). On Windows, reads USERPROFILE environment variable.
// Falls back to "/tmp/" if the home directory cannot be determined.
//
// @return The home directory path.
//
std::string homedir() {
    std::string result;
// User-Defined-Code:AAAAAAGibuCXWsYOcn0=
    struct passwd pwentry;
    struct passwd *pwresult;
    char          buffer[4096];
    int           result_code;

#if defined(_WIN32) || defined(_WIN64)
    const char* home;
    home = std::getenv("USERPROFILE");
    if (home) result = home;
#else
    result_code = getpwuid_r(geteuid(), &pwentry, buffer, sizeof(buffer), &pwresult);
    if (result_code == 0 && pwresult != nullptr) {
        result = pwresult->pw_dir;
    } else {
        result = "/tmp/";
    }
#endif
// End-Of-UDC:AAAAAAGibuCXWsYOcn0=
    return  (result);
}


} // namespace - util
