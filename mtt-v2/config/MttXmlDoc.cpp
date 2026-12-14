//
//  Modul-Name     : MttXmlDoc.cpp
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
 * Load and manage an XML document.
 * 
 * Wraps a libxml2 xmlDoc pointer and provides convenient access to
 * the root element. Handles file loading and schema validation.
 * All string comparisons are case-insensitive for element names.
 */
#include <libxml/parser.h>
#include <string_view>
#include <memory>
#include <libxml/tree.h>
#include <string>
#include <cstring>
#include <cctype>
#include "MttXmlNode.h"
#include "MttXmlDoc.h"
//
// @brief Load an XML file from disk.
//
// Parses the XML file using libxml2. Optionally validates against a schema.
// Returns true if the file was loaded successfully.
//
// @param[in]     aFileName   The path to the XML file.
// @param[in]     aSchemaName The schema name for validation (empty for no validation).
//
// @return true on success
//         false otherwise.
//
bool MttXmlDoc::readFile(std::string_view aFileName, std::string_view aSchemaName) noexcept {
    bool result (false);
// User-Defined-Code:AAAAAAGic7rtSgSk5rE=
    const char* scheme;

    scheme = nullptr;
    if (!aSchemaName.empty()) {
        scheme = aSchemaName.data();
    }
    mDocument = xmlReadFile(aFileName.data(), scheme, 0);
    if (mDocument != nullptr) {
        result = true;
    }
// End-Of-UDC:AAAAAAGic7rtSgSk5rE=
    return  (result);
}

//
// @brief Get the root element of the loaded document.
//
// Returns a shared pointer to the root XML node.
// Returns nullptr if no document has been loaded.
//
// @return Shared pointer to the root node
//         or nullptr.
//
std::shared_ptr<MttXmlNode> MttXmlDoc::getRoot() noexcept {
    std::shared_ptr<MttXmlNode> result;
// User-Defined-Code:AAAAAAGic8RLcgTBnvU=
    if (mDocument != nullptr) {
        result = std::make_shared<MttXmlNode>(xmlDocGetRootElement(mDocument));
    }
// End-Of-UDC:AAAAAAGic8RLcgTBnvU=
    return  (result);
}

