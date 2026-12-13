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
//  TODO: Add class description
class util {
};
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string trim(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string tolower(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string toupper(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string normalize(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string escape(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string escapeHTML(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string fromHTML(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::string toDash(std::string_view aText) ;
//
// @brief TODO
//
// @param[in]     aLine
// @param[in]     aDelimiter
//
// @return The attribute value.
//
//
std::vector<std::string> tokenize(std::string_view aLine, std::string_view aDelimiter = " \t") ;
//
// @brief TODO
//
// @param[in]     aText
//
// @return The attribute value.
//
//
std::vector<std::pair<std::string, std::string>> typelist(std::string_view aText) ;
//
// @brief TODO
//
// @return The attribute value.
//
//
std::string getcwd() ;
//
// @brief TODO
//
// @param[in]     aPath
// @param[in]     aMode
// @param[in]     aCreateParents
//
// @return The attribute value.
//
//
int mkdir(std::string_view aPath, int aMode = 0755, bool aCreateParents = true) ;
//
// @brief TODO
//
// @param[in]     aPath
//
// @return The attribute value.
//
//
int chdir(std::string_view aPath) ;
//
// @brief TODO
//
// @param[in]     aPath
//
// @return The attribute value.
//
//
int rmdir(std::string_view aPath) ;
//
// @brief TODO
//
// @return The attribute value.
//
//
std::string homedir() ;

} // namespace - util

#endif  // UTIL_UTIL_INC
