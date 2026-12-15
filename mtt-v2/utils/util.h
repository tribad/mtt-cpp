//
//  Modul-Name     : util.h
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
#pragma once
#ifndef UTIL_UTIL_INC
#define UTIL_UTIL_INC
namespace util
{
//
// @brief TODO: Add class description
//
class util {
};
//
// @brief Remove leading and trailing whitespace from a string.
//
// @param[in]     aText  The input string.
//
// @return The trimmed string.
//
//
std::string trim(std::string_view aText) ;
//
// @brief Convert all characters in a string to lowercase.
//
// @param[in]     aText  The input string.
//
// @return The lowercase string.
//
//
std::string tolower(std::string_view aText) ;
//
// @brief Convert all characters in a string to uppercase.
//
// @param[in]     aText  The input string.
//
// @return The uppercase string.
//
//
std::string toupper(std::string_view aText) ;
//
// @brief Replace special characters (.,;:/() -) with underscores.
//
// @param[in]     aText  The input string.
//
// @return The normalized string.
//
//
std::string normalize(std::string_view aText) ;
//
// @brief Escape special characters (
//
// , \t, \\, ", \r, \b).
//
// @param[in]     aText  The input string.
//
// @return The escaped string.
//
//
std::string escape(std::string_view aText) ;
//
// @brief Escape HTML special characters (&, <, >, ", ').
//
// @param[in]     aText  The input string.
//
// @return The HTML-escaped string.
//
//
std::string escapeHTML(std::string_view aText) ;
//
// @brief Convert HTML entities ('&gt;', '&lt;', '&quot;', '&apos;', '&amp;') back to their character
//
// equivalents.
//
// @param[in]     aText  The input string.
//
// @return The unescaped string.
//
//
std::string fromHTML(std::string_view aText) ;
//
// @brief Replace spaces and slashes with dashes.
//
// @param[in]     aText  The input string.
//
// @return The string with dashes.
//
//
std::string toDash(std::string_view aText) ;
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
//
std::vector<std::string> tokenize(std::string_view aLine, std::string_view aDelimiter = " \t") ;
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
//
std::vector<std::pair<std::string, std::string>> typelist(std::string_view aText) ;
//
// @brief Get the current working directory.
//
// @return The current working directory path.
//
//
std::string getcwd() ;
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
//
int mkdir(std::string_view aPath, int aMode = 0755, bool aCreateParents = true) ;
//
// @brief Change the current working directory.
//
// @param[in]     aPath  The target directory path.
//
// @return 0 on success
//         -1 on error.
//
//
int chdir(std::string_view aPath) ;
//
// @brief Remove an empty directory.
//
// @param[in]     aPath  The directory path to remove.
//
// @return 0 on success
//         -1 on error.
//
//
int rmdir(std::string_view aPath) ;
//
// @brief Get the user's home directory.
//
// On Linux, uses getpwuid_r(). On Windows, reads USERPROFILE environment variable.
// Falls back to "/tmp/" if the home directory cannot be determined.
//
// @return The home directory path.
//
//
std::string homedir() ;

} // namespace - util

#endif  // UTIL_UTIL_INC
