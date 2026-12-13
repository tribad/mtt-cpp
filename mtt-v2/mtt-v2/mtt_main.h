//
//  Modul-Name     : mtt_main.h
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
/*
 * The application main class.
 */
#pragma once
#ifndef MTT_MAIN_INC
#define MTT_MAIN_INC
//
// The application main class.
//
class mtt_main {
};
extern std::string gDirectory; // The directory passed as parameter to the generator.
//
// @brief TODO
//
// @param[in]     argc      Number of parameters in the argument vector. At least 1.
// @param[in]     argv      Array of parameters passed to the program.
//
// @return 0 - ok
//         -1 - error
//
//
int main(const int  argc, const char* argv[]) ;

#endif  // MTT_MAIN_INC
