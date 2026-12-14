//
//  Modul-Name     : MttXmlNode.cpp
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
 * Represents a single XML node in the document tree.
 * 
 * Wraps a libxml2 xmlNode pointer and provides convenient access to
 * child nodes, attributes, and element content. All string comparisons
 * are case-insensitive for element names.
 */
#include <libxml/tree.h>
#include <string>
#include <memory>
#include <cstring>
#include <cctype>
#include <string_view>
#include <vector>
#include <utility>
#include "MttXmlNode.h"
#include "../utils/util.h"
//
// @brief Construct a new MttXmlNode from a libxml2 node pointer.
//
// @param[in] aNode Pointer to the underlying xmlNode.
//
MttXmlNode::MttXmlNode(xmlNode* aNode)
: mNode(aNode)
 {
// User-Defined-Code:AAAAAAGiaoMMbXQDD9E=
// End-Of-UDC:AAAAAAGiaoMMbXQDD9E=
}

//
// @brief Find the first direct child element with the given name.
//
// Searches child nodes for an element whose name matches aName
// (case-insensitive). Returns nullptr if no match is found.
//
// @param[in]     aName    The element name to search for.
//
// @return Shared pointer to the matching child node, or nullptr.
//
std::shared_ptr<MttXmlNode> MttXmlNode::findChild(const std::string& aName) noexcept {
    std::shared_ptr<MttXmlNode> the_node;
// User-Defined-Code:AAAAAAGiaoXCbHQZ5KQ=
    std::string lowerName;
    xmlNode* children;

    if (mNode == nullptr) {
        return the_node;
    }
    lowerName = util::tolower(aName);
    children = mNode->children;
    while (children != nullptr) {
        if (children->type == XML_ELEMENT_NODE) {
            if (util::tolower(std::string((const char*)(children->name))) == lowerName) {
                the_node = std::make_shared<MttXmlNode>(children);
                break;
            }
        }
        children = children->next;
    }
// End-Of-UDC:AAAAAAGiaoXCbHQZ5KQ=
    return  (the_node);
}

//
// @brief Read a boolean attribute value.
//
// Returns true if the attribute value equals "true" (case-insensitive).
// Returns aDefaultValue if the attribute is not found.
//
// @param[in]     aName         The attribute name.
// @param[in]     aDefaultValue Value returned if attribute is missing.
//
// @return The attribute value.
//
bool MttXmlNode::boolProperty(const std::string& aName, const bool aDefaultValue) noexcept {
    bool result (aDefaultValue);
// User-Defined-Code:AAAAAAGiapTKOnRh0K8=
    std::string lowerValue;

    if (mNode != nullptr) {
        xmlChar* prop = xmlGetProp(mNode, (const xmlChar*)aName.c_str());
        if (prop != nullptr) {
            lowerValue = util::tolower(std::string((const char*)prop));
            xmlFree(prop);
            result = (lowerValue == "true");
        }
    }
// End-Of-UDC:AAAAAAGiapTKOnRh0K8=
    return  (result);
}

//
// @brief Read a long integer attribute value.
//
// Parses the attribute as a decimal, hexadecimal (0x prefix), or
// octal (leading 0) integer. Returns aDefaultValue if the attribute
// is not found.
//
// @param[in]     aName         The attribute name.
// @param[in]     aDefaultValue Value returned if attribute is missing.
//
// @return The attribute value.
//
long MttXmlNode::longProperty(const std::string& aName, const long aDefaultValue) noexcept {
    long result (aDefaultValue);
// User-Defined-Code:AAAAAAGiapUNSnRoDq0=
    if (mNode != nullptr) {
        xmlChar* prop = xmlGetProp(mNode, (const xmlChar*)aName.c_str());
        if (prop != nullptr) {
            result = strtol((const char*)prop, 0, 0);
            xmlFree(prop);
        }
    }
// End-Of-UDC:AAAAAAGiapUNSnRoDq0=
    return  (result);
}

//
// @brief Read a string attribute value.
//
// Returns the attribute value as-is. Returns aDefaultValue if the
// attribute is not found.
//
// @param[in]     aName         The attribute name.
// @param[in]     aDefaultValue Value returned if attribute is missing.
//
// @return The attribute value.
//
std::string MttXmlNode::stringProperty(const std::string& aName, const std::string& aDefaultValue) noexcept {
    std::string result (aDefaultValue);
// User-Defined-Code:AAAAAAGiapU+inRvpFE=
    if (mNode != nullptr) {
        xmlChar* prop = xmlGetProp(mNode, (const xmlChar*)aName.c_str());
        if (prop != nullptr) {
            result = std::string((const char*)prop);
            xmlFree(prop);
        }
    }
// End-Of-UDC:AAAAAAGiapU+inRvpFE=
    return  (result);
}

//
// @brief Get the text content of this node.
//
// Concatenates all XML_TEXT_NODE and XML_CDATA_SECTION_NODE child
// content. Returns an empty string if no text content exists.
//
// @return The concatenated text content.
//
std::string MttXmlNode::content() noexcept {
    std::string result;
// User-Defined-Code:AAAAAAGiapV1mnR2Bbo=
    size_t estimatedSize;
    xmlNode* children;

    if (mNode != nullptr) {
        estimatedSize = 0;
        children = mNode->children;
        while (children != nullptr) {
            if ((children->type == XML_TEXT_NODE) || (children->type == XML_CDATA_SECTION_NODE)) {
                estimatedSize += strlen((const char*)children->content);
            }
            children = children->next;
        }
        result.reserve(estimatedSize);
        children = mNode->children;
        while (children != nullptr) {
            if ((children->type == XML_TEXT_NODE) || (children->type == XML_CDATA_SECTION_NODE)) {
                result += std::string((const char*)(children->content));
            }
            children = children->next;
        }
    }
// End-Of-UDC:AAAAAAGiapV1mnR2Bbo=
    return  (result);
}

