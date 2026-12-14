//
//  Modul-Name     : MttXmlNode.h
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
#pragma once
#ifndef MTTXMLNODE_INC
#define MTTXMLNODE_INC
//
// Represents a single XML node in the document tree.
// 
// Wraps a libxml2 xmlNode pointer and provides convenient access to
// child nodes, attributes, and element content. All string comparisons
// are case-insensitive for element names.
//
class MttXmlNode {
public:
    //
    // @brief Construct a new MttXmlNode from a libxml2 node pointer.
    //
    // @param[in] aNode Pointer to the underlying xmlNode.
    //
    //
    MttXmlNode(xmlNode* aNode);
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
    //
    std::shared_ptr<MttXmlNode> findChild(const std::string& aName) noexcept;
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
    //
    bool boolProperty(const std::string& aName, const bool aDefaultValue = false) noexcept;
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
    //
    long longProperty(const std::string& aName, const long aDefaultValue = 0L) noexcept;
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
    //
    std::string stringProperty(const std::string& aName, const std::string& aDefaultValue = "") noexcept;
    //
    // @brief Get the text content of this node.
    //
    // Concatenates all XML_TEXT_NODE and XML_CDATA_SECTION_NODE child
    // content. Returns an empty string if no text content exists.
    //
    // @return The concatenated text content.
    //
    //
    std::string content() noexcept;
private:
    xmlNode* mNode;
};

#endif  // MTTXMLNODE_INC
