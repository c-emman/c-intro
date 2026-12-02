#include <cctype>
#include <fstream>
#include <string>
#include "TextAnalyser.h"

TextAnalyser::TextAnalyserStatus TextAnalyser::readFileAndAnalyse(const std::string& fileLocation) {
    // file string contents
    std::string fileText = "";
    
    reset();
    // get the file contents
    std::ifstream ReadFileContents(fileLocation);

    if (!ReadFileContents.is_open()) {
        return TextAnalyser::UNABLE_TO_OPEN_FILE;
    }
    
    // read it now 
    while (getline(ReadFileContents , fileText)) {
        // every line increment by 1 for the line count
        lineCount++;

        // now i need to read the string line to get the word count
        // the char count etc
        for (char c : fileText) {
            // first determine is it a character or space
            if (isspace(c)) {
                // check if there is a current word
                processCharWord();

            } else {
                // increase char count by 1
                charCount++;

                // now check is it alphabetical character or not and if the current word is active of not

                if (std::isalpha(c)) {
                    c = char(std::tolower(c));
                    //add to current word
                    currentWord.push_back(c);
                } else {
                    // if word is active current word is over
                    processCharWord();
                }
            }
        }
        processCharWord();
    }

    computeTop5Words();

    return TextAnalyser::OK;
};

std::size_t TextAnalyser::getLineCount() const {
    return lineCount;
}

std::size_t TextAnalyser::getCharCount() const {
    return charCount;
}

std::size_t TextAnalyser::getWordCount() const {
    return wordCount;
}

std::string TextAnalyser::getLongestWord() const {
    return longestWord;
}

double TextAnalyser::getAverageWordLength() const {
    if (!wordCount) return 0;
    return double(wordLenTotal) / double(wordCount); 
}

const std::unordered_map<std::string, std::size_t>& TextAnalyser::getWordFreq() const {
    return wordFreq;
}

const std::vector<TextAnalyser::WordStats>& TextAnalyser::getTop5Words() const {
    return top5Words;
}