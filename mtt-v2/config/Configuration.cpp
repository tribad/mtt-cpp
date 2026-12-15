//
//  Modul-Name     : Configuration.cpp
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
#include <memory>
#include <libxml/tree.h>
#include <cstring>
#include <cctype>
#include "MttXmlNode.h"
#include "Configuration.h"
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
bool Configuration::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidCQT9A0WZe0=
    auto modelNode = aNode->findChild("model");
    if (modelNode) {
        mModel.load(modelNode);
    }

    auto outputNode = aNode->findChild("output");
    if (outputNode) {
        mOutput.load(outputNode);
    }

    auto cxxNode = aNode->findChild("cxx");
    if (cxxNode) {
        mCxx.load(cxxNode);
    }

    success = true;
// End-Of-UDC:AAAAAAGidCQT9A0WZe0=
    return  (success);
}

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
bool Configuration::CxxConfiguration::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidEmKlTGGBoQ=
    auto fileheaderNode = aNode->findChild("fileheader");
    if (fileheaderNode) {
        mHeaders.load(fileheaderNode);
    }

    auto codestyleNode = aNode->findChild("codestyle");
    if (codestyleNode) {
        mStyle.load(codestyleNode);
    }

    auto doxygenNode = aNode->findChild("doxygen");
    if (doxygenNode) {
        mDoxygenCommentStart = doxygenNode->stringProperty("commentstart", "//");
    }

    auto packageheaderNode = aNode->findChild("packageheader");
    if (packageheaderNode) {
        mPackageHeaderDir = packageheaderNode->stringProperty("directory", "./");
        if (!mPackageHeaderDir.empty() && mPackageHeaderDir.back() != '/') {
            mPackageHeaderDir.push_back('/');
        }
    }

    success = true;
// End-Of-UDC:AAAAAAGidEmKlTGGBoQ=
    return  (success);
}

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
bool Configuration::CxxConfiguration::CxxHeaders::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidEmS3DHe/cI=
    // Trim the file header content (remove leading whitespace from each line)
    std::string content = aNode->content();
    std::istringstream iss(content);
    std::ostringstream oss;
    std::string line;
    while (std::getline(iss, line)) {
        // Trim leading whitespace
        size_t start = line.find_first_not_of(" \t\r\n");
        if (start != std::string::npos) {
            line = line.substr(start);
        }
        // Trim trailing whitespace
        size_t end = line.find_last_not_of(" \t\r\n");
        if (end != std::string::npos) {
            line = line.substr(0, end + 1);
        }
        if (!line.empty()) {
            oss << line << "\n";
        }
    }
    mDefaultFileHeader = oss.str();
    success = true;
// End-Of-UDC:AAAAAAGidEmS3DHe/cI=
    return  (success);
}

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
bool Configuration::CxxConfiguration::CxxCodeStyle::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidEmY1DI2dM4=
    auto namespaceNode = aNode->findChild("namespace");
    if (namespaceNode) {
        mNamespaceInSource = namespaceNode->boolProperty("inSource", false);
    }

    auto argumentsNode = aNode->findChild("arguments");
    if (argumentsNode) {
        mConstInArgumentRight = argumentsNode->boolProperty("constright", false);
    }

    auto returntypeNode = aNode->findChild("returntype");
    if (returntypeNode) {
        mConstInReturnTypeRight = returntypeNode->boolProperty("constright", false);
    }

    auto headerfilesNode = aNode->findChild("headerfiles");
    if (headerfilesNode) {
        mGenerateSelfContainedHeader = headerfilesNode->boolProperty("selfcontained", false);
        if (mGenerateSelfContainedHeader) {
            mUseSelfContainedHeaderInCPP = headerfilesNode->boolProperty("useincpp", false);
        } else {
            mUseSelfContainedHeaderInCPP = false;
        }
    }

    auto headerguardsNode = aNode->findChild("headerguards");
    if (headerguardsNode) {
        mUsePragmaOnce = headerguardsNode->boolProperty("usepragma", true);
        mUseNamespaceInGuards = headerguardsNode->boolProperty("usenamespace", false);
        mHeaderGuardExtension = headerguardsNode->stringProperty("guardextension", "_INC");
    }

    auto memberNode = aNode->findChild("member");
    if (memberNode) {
        mInitMemberDefaultInInitializerList = memberNode->boolProperty("initlistdefault", false);
        mMemberPrefix = memberNode->stringProperty("memberprefix", "m");
        mArgumentPrefix = memberNode->stringProperty("argumentprefix", "a");
    }

    auto classNode = aNode->findChild("class");
    if (classNode) {
        mRuleOfFive = classNode->boolProperty("ruleoffive", false);
    }

    success = true;
// End-Of-UDC:AAAAAAGidEmY1DI2dM4=
    return  (success);
}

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
bool Configuration::OutputConfig::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidEmhxDKO4OE=
    mDirectory = aNode->stringProperty("directory", "./");
    if (!mDirectory.empty() && mDirectory.back() != '/') {
        mDirectory.push_back('/');
    }
    success = true;
// End-Of-UDC:AAAAAAGidEmhxDKO4OE=
    return  (success);
}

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
bool Configuration::ModelConfig::load(std::shared_ptr<MttXmlNode> aNode) noexcept {
    bool success (false);
// User-Defined-Code:AAAAAAGidEmrHDLm+lY=
    mPath = aNode->stringProperty("path", "");
    mId = aNode->stringProperty("id", "");
    mDumpStarted = !mId.empty();
    success = true;
// End-Of-UDC:AAAAAAGidEmrHDLm+lY=
    return  (success);
}

