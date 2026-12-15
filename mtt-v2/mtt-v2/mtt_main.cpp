//
//  Modul-Name     : mtt_main.cpp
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
#include <iostream>
#include "mtt_main.h"
std::string gDirectory = "./";
//
// @brief TODO
//
// @param[in]     argc      Number of parameters in the argument vector. At least 1.
// @param[in]     argv      Array of parameters passed to the program.
//
// @return 0 - ok
//         -1 - error
//
int main(const int  argc, const char* argv[]) {
    int exit_code (-1);
// User-Defined-Code:AAAAAAGiai0ConNHx1E=

    //
    //  Command-line argument parsing.
    //  Original: -c config, -d directory, -v version, -h help
    //
    std::string configurationfile;
    std::string modelpath;

    for (int i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            const char* s = argv[i] + 1;
            switch (*s) {
            case 'c':       // XML configuration file
                s++;
                if (*s != 0) {
                    configurationfile = s;
                } else {
                    i++;
                    if (i < argc && argv[i] != nullptr) {
                        configurationfile = argv[i];
                    }
                }
                break;
            case 'd':       // Output directory
                s++;
                if (*s != 0) {
                    gDirectory = s;
                } else {
                    i++;
                    if (i < argc && argv[i] != nullptr) {
                        gDirectory = argv[i];
                    }
                }
                if (!gDirectory.empty() && gDirectory.back() != '/') {
                    gDirectory.push_back('/');
                }
                break;
            case 'v':       // Version
                std::cerr << "mtt-v2" << std::endl;
                break;
            case '?':
            case 'h':       // Help
                std::cerr << "usage:\n"
                             "\t-d : Set the directory where to start the output in.\n"
                             "\t-c : The name of a configuration file.\n"
                             "\t-v : Show the version information on startup.\n"
                             "\t-?\n"
                             "\t-h : Show this help\n";
                exit(0);
            default:
                break;
            }
        } else {
            modelpath = argv[i];
        }
    }

    //
    //  Load configuration file if specified.
    //
    if (!configurationfile.empty()) {
        Configuration config;
        MttXmlDoc xmlDoc;
        if (xmlDoc.readFile(configurationfile)) {
            auto root = xmlDoc.getRoot();
            if (root && config.load(root)) {
                std::cout << "Configuration loaded successfully from: " << configurationfile << std::endl;
            } else {
                std::cerr << "Failed to parse configuration from: " << configurationfile << std::endl;
            }
        } else {
            std::cerr << "Failed to read configuration file: " << configurationfile << std::endl;
        }
    }

    //
    //  Parse the model file.
    //  Original: staruml_modelparser() for .mdj files
    //  TODO: implement model parser for v2
    //
    if (!modelpath.empty()) {
        // TODO: parse model file
        // std::shared_ptr<CModel> loadedmodel = staruml_modelparser(modelpath.c_str(), gDirectory.c_str());
        // loadedmodel->Prepare();
        // loadedmodel->Dump();
        std::cerr << "Model parsing not yet implemented: " << modelpath << std::endl;
    } else {
        std::cerr << "No model file set" << std::endl;
    }

    exit_code = 0;

// End-Of-UDC:AAAAAAGiai0ConNHx1E=
    return  (exit_code);
}

