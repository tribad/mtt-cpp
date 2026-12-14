//
//  Modul-Name     : Configuration.h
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
#ifndef CONFIGURATION_INC
#define CONFIGURATION_INC
//
//  TODO: Add class description
struct Configuration {
public: // For enclosed class.
    //
    //  TODO: Add class description
    struct CxxConfiguration {
    public: // For enclosed class.
        //
        //  TODO: Add class description
        struct CxxHeaders {
        public:
            std::string mDefaultFileHeader;
            std::string mHppFileHeader;
            std::string mHFileHeader;
            std::string mCxxFileHeader;
        };
        //
        //  TODO: Add class description
        struct CxxCodeStyle {
        };
    public:
        std::string                                   mDoxygenCommentStart = "// ";
        std::string                                   mPackageHeaderDir = "./";
        Configuration::CxxConfiguration::CxxHeaders   mHeaders;
        Configuration::CxxConfiguration::CxxCodeStyle mStyle;
    };
    //
    //  TODO: Add class description
    struct OutputConfig {
    public:
        std::string mDirectory = "./";
    };
    //
    //  TODO: Add class description
    struct ModelConfig {
    public:
        std::string mPath;
        std::string mId;
        bool        mDumpStarted = false;
    };
public:
    //
    // @brief TODO
    //
    // @param[in]     aNode
    //
    // @return
    //
    //
    bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
public:
    int                             mIndentSize = 4;
    int                             mVerbose = 0;
    Configuration::CxxConfiguration mCxx;
    Configuration::OutputConfig     mOutput;
    Configuration::ModelConfig      mModel;
};

#endif  // CONFIGURATION_INC
