//
// Created by Ali Kooshesh on 9/27/25.
//

#include "Scanner.hpp"

#include <utility>
#include <iostream>
#include <fstream>
#include <istream>
#include <cctype>

#include "utils.hpp"

// the wrong file is being passed in main, I'm unsure if
// I'm allowed to touch it, but this corrects it without touching main
Scanner::Scanner(std::filesystem::path inputPath){
    if (inputPath.extension() == ".tokens") {
        inputPath.replace_extension(".txt");
    }
    inputPath_ = std::move(inputPath);
}


error_type Scanner::tokenize(std::vector<std::string>& words) {
    std::ifstream inputFile(inputPath_);
    if(!inputFile) {
        if (!std::filesystem::exists(inputPath_)) {
            return FILE_NOT_FOUND;
        }
        return UNABLE_TO_OPEN_FILE;
    }

    // builds the word;
    std::string word;
    while (!(word = readWord(inputFile)).empty()){
        words.push_back(word);
    }

    return NO_ERROR;
}

std::string Scanner::readWord(std::istream &in) {
    std::string token;
    char check;
    bool apostropheSeen = false;

    while (in.get(check)) {
        // had to look up how to skip non ascii characters
        if (static_cast<unsigned char>(check) > 127) {
            if (!token.empty()) {
                break;
            }
            continue;
        }
        // makes it lower case
        check = std::tolower(static_cast<unsigned char>(check));
        // final check
        if (std::isalpha(check)) {
            // you can add works to a pre existing string since they are functionally arrays
            token += check;
        } else if ((check == '\'' || check == '\x92') && !token.empty() && !apostropheSeen) {
            char after = in.peek();
            if (std::isalpha(static_cast<unsigned char>(after))) {
                token += '\'';
                apostropheSeen = true;
            } else {
                break;
            }
        } else {
            if (!token.empty()) {
                break;
            }
        }
    }

    return token;
}

error_type Scanner::tokenize(std::vector<std::string> &words, const std::filesystem::path &outputFile) {
    error_type result = tokenize(words);
    if(result != NO_ERROR){
        return result;
    }

    std::ofstream outFile(outputFile);
    if(!outFile){
        return UNABLE_TO_OPEN_FILE_FOR_WRITING;
    }

    for (const auto& word : words) {
        outFile << word << '\n';
        if (!outFile) {
            return  FAILED_TO_WRITE_FILE;
        }
    }
    return NO_ERROR;
}
