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
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string trim(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibsSDscWAeYc=
    result = aText;
    // Remove leading whitespace
    size_t start = result.find_first_not_of(" \t\n\r\f\v");
    if (start == std::string::npos) return {};
    // Remove trailing whitespace
    size_t end = result.find_last_not_of(" \t\n\r\f\v");
    return result.substr(start, end - start + 1);
// End-Of-UDC:AAAAAAGibsSDscWAeYc=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string tolower(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibt8lScWwevI=
    result = aText;
    std::transform(result.begin(), result.end(), result.begin(),
                   [](unsigned char c){ return std::tolower(c); });
    return result;
// End-Of-UDC:AAAAAAGibt8lScWwevI=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string toupper(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuBgbMW6DoU=
    result = aText;
    if (!result.empty()) {
        std::transform(result.begin(), result.end(), result.begin(),
                       [](unsigned char c){ return std::toupper(c); });
    }
    return result;
// End-Of-UDC:AAAAAAGibuBgbMW6DoU=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string normalize(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuBmMsXBx+w=
    result = aText;
    std::string to_replace("_.,;:/() -");
    for (auto& c : result) {
        if (to_replace.find(c) != std::string::npos) {
            c = '_';
        }
    }
    return result;
// End-Of-UDC:AAAAAAGibuBmMsXBx+w=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string escape(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuBqc8XI4hk=
    result = aText;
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
    return escaped;
// End-Of-UDC:AAAAAAGibuBqc8XI4hk=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string escapeHTML(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuB5+8XPG3I=
    result = aText;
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
    return escaped;
// End-Of-UDC:AAAAAAGibuB5+8XPG3I=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string fromHTML(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuB9U8XWjHk=
    result = aText;
    static const struct {
        std::string_view entity;
        char             replacement;
    } replacements[] = {
        {"&gt;",  '>'}, {"&lt;",  '<'}, {"&quot;", '"'},
        {"&apos;", '\''}, {"&amp;", '&'}
    };
    for (const auto& [entity, repl] : replacements) {
        size_t pos;
        while ((pos = result.find(entity)) != std::string::npos) {
            result.replace(pos, entity.size(), 1, repl);
        }
    }
    return result;
// End-Of-UDC:AAAAAAGibuB9U8XWjHk=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::string toDash(std::string_view aText) {
    std::string result;
// User-Defined-Code:AAAAAAGibuCAYcXdir4=
    result = aText;
    for (auto& c : result) {
        if (c == ' ' || c == '/') {
            c = '-';
        }
    }
    return result;
// End-Of-UDC:AAAAAAGibuCAYcXdir4=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aLine
// @param[in]     aDelimiter
//
// @return The attribute value.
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
    return result;
// End-Of-UDC:AAAAAAGibuCDc8Xk4VI=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
std::vector<std::pair<std::string, std::string>> typelist(std::string_view aText) {
    std::vector<std::pair<std::string, std::string>> result;
// User-Defined-Code:AAAAAAGibuCGgsXrZBY=
    int         state     = 0;
    int         paralevel = 0;
    std::string ident, ns, typ;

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
                return result; // abort because of syntax error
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
    return result;
// End-Of-UDC:AAAAAAGibuCGgsXrZBY=
    return  (result);
}

//
// @brief TODO
//
// @return The attribute value.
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
    return result;
// End-Of-UDC:AAAAAAGibuCJ8sXyoFg=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aPath
// @param[in]     aMode
// @param[in]     aCreateParents
//
// @return The attribute value.
//
int mkdir(std::string_view aPath, int aMode, bool aCreateParents) {
    int result;
// User-Defined-Code:AAAAAAGibuCNesX5r+4=
    result = -1;
#if defined(_WIN32) || defined(_WIN64)
    (void)aMode;
    if (aCreateParents) {
        std::string path;
        for (size_t i = 0; i < aPath.size(); ++i) {
            path += aPath[i];
            if (aPath[i] == '/' || aPath[i] == '\\') {
                int rc = _mkdir(path.c_str());
                if (rc != 0 && errno != EEXIST) {
                    return rc;
                }
            }
        }
        if (!path.empty() && path.back() != '/' && path.back() != '\\') {
            int rc = _mkdir(path.c_str());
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
        std::string path;
        for (size_t i = 0; i < aPath.size(); ++i) {
            path += aPath[i];
            if (aPath[i] == '/') {
                int rc = ::mkdir(path.c_str(), aMode);
                if (rc != 0 && errno != EEXIST) {
                    return rc;
                }
            }
        }
        if (!path.empty() && path.back() != '/') {
            int rc = ::mkdir(path.c_str(), aMode);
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
// @brief TODO
//
// @param[in]     aPath
//
// @return The attribute value.
//
int chdir(std::string_view aPath) {
    int result;
// User-Defined-Code:AAAAAAGibuCQusYAH2c=
    result = -1;
#if defined(_WIN32) || defined(_WIN64)
    result = _chdir(aPath.data());
#else
    result = chdir(aPath.data());
#endif
    return result;
// End-Of-UDC:AAAAAAGibuCQusYAH2c=
    return  (result);
}

//
// @brief TODO
//
// @param[in]     aPath
//
// @return The attribute value.
//
int rmdir(std::string_view aPath) {
    int result;
// User-Defined-Code:AAAAAAGibuCUGsYHp0k=
    result = -1;
#if defined(_WIN32) || defined(_WIN64)
    result = _rmdir(aPath.data());
#else
    result = rmdir(aPath.data());
#endif
    return result;
// End-Of-UDC:AAAAAAGibuCUGsYHp0k=
    return  (result);
}

//
// @brief TODO
//
// @return The attribute value.
//
std::string homedir() {
    std::string result;
// User-Defined-Code:AAAAAAGibuCXWsYOcn0=
#if defined(_WIN32) || defined(_WIN64)
    const char* home = std::getenv("USERPROFILE");
    if (home) result = home;
#else
    struct passwd pwentry, *pwresult;
    char          buffer[4096];
    int           result_code = getpwuid_r(geteuid(), &pwentry, buffer, sizeof(buffer), &pwresult);
    if (result_code == 0 && pwresult != nullptr) {
        result = pwresult->pw_dir;
    } else {
        result = "/tmp/";
    }
#endif
    return result;
// End-Of-UDC:AAAAAAGibuCXWsYOcn0=
    return  (result);
}


} // namespace - util
