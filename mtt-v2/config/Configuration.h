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
// @brief TODO: Add class description
//
struct Configuration {
public: // For enclosed class.
    //
    // @brief TODO: Add class description
    //
    struct CxxConfiguration {
    public: // For enclosed class.
        //
        // @brief TODO: Add class description
        //
        struct CxxHeaders {
        public:
            //
            // @brief Load configuration from an XML node.
            //
            // Reads attributes and content from the given XML node and populates
            // the member variables with the parsed values. Missing attributes
            // fall back to the default values defined in the struct.
            //
            // @param[in]     aNode   The XML node to read configuration from.
            //
            // @return true if the node was processed successfully
            //         false otherwise.
            //
            //
            bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
        public:
            std::string mDefaultFileHeader;
            std::string mHppFileHeader;
            std::string mHFileHeader;
            std::string mCppFileHeader;
        };
        //
        // @brief TODO: Add class description
        //
        struct CxxCodeStyle {
        public:
            //
            // @brief Load configuration from an XML node.
            //
            // Reads attributes and content from the given XML node and populates
            // the member variables with the parsed values. Missing attributes
            // fall back to the default values defined in the struct.
            //
            // @param[in]     aNode   The XML node to read configuration from.
            //
            // @return true if the node was processed successfully
            //         false otherwise.
            //
            //
            bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
        public:
            bool        mNamespaceInSource = false;
            bool        mConstInArgumentRight = false;
            bool        mConstInReturnTypeRight = false;
            bool        mGenerateSelfContainedHeader = false;
            bool        mUseSelfContainedHeaderInCPP = false;
            bool        mUsePragmaOnce = true;
            bool        mUseNamespaceInGuards = false;
            bool        mRuleOfFive = false;
            bool        mInitMemberDefaultInInitializerList = false;
            std::string mHeaderGuardExtension = "_INC";
            std::string mMemberPrefix = "m";
            std::string mArgumentPrefix = "a";
        };
    public:
        //
        // @brief Load configuration from an XML node.
        //
        // Reads attributes and content from the given XML node and populates
        // the member variables with the parsed values. Missing attributes
        // fall back to the default values defined in the struct.
        //
        // @param[in]     aNode   The XML node to read configuration from.
        //
        // @return true if the node was processed successfully
        //         false otherwise.
        //
        //
        bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
    public:
        std::string                                   mDoxygenCommentStart = "// ";
        std::string                                   mPackageHeaderDir = "./";
        Configuration::CxxConfiguration::CxxHeaders   mHeaders;
        Configuration::CxxConfiguration::CxxCodeStyle mStyle;
    };
    //
    // @brief TODO: Add class description
    //
    struct OutputConfig {
    public:
        //
        // @brief Load configuration from an XML node.
        //
        // Reads attributes and content from the given XML node and populates
        // the member variables with the parsed values. Missing attributes
        // fall back to the default values defined in the struct.
        //
        // @param[in]     aNode   The XML node to read configuration from.
        //
        // @return true if the node was processed successfully
        //         false otherwise.
        //
        //
        bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
    public:
        std::string mDirectory = "./";
    };
    //
    // @brief TODO: Add class description
    //
    struct ModelConfig {
    public:
        //
        // @brief Load configuration from an XML node.
        //
        // Reads attributes and content from the given XML node and populates
        // the member variables with the parsed values. Missing attributes
        // fall back to the default values defined in the struct.
        //
        // @param[in]     aNode   The XML node to read configuration from.
        //
        // @return true if the node was processed successfully
        //         false otherwise.
        //
        //
        bool load(std::shared_ptr<MttXmlNode> aNode) noexcept;
    public:
        std::string mPath;
        std::string mId;
        bool        mDumpStarted = true;
    };
public:
    //
    // @brief Load configuration from an XML node.
    //
    // Reads attributes and content from the given XML node and populates
    // the member variables with the parsed values. Missing attributes
    // fall back to the default values defined in the struct.
    //
    // @param[in]     aNode   The XML node to read configuration from.
    //
    // @return true if the node was processed successfully
    //         false otherwise.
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
