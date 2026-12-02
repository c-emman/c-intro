#include <cstdio>
#include <iostream>
#include <stdio.h>
#include <string>
#include "TextAnalyser.h"

int main(void) {
    std::string filePath;

    std::string answer;
    std::cout << "Enter the filepath to analyse: ";

    std::cin >> filePath;

    std::cout << "You entered: " + filePath;

    TextAnalyser::TextAnalyserStatus result;

    TextAnalyser textAnalyser = TextAnalyser();

    result = textAnalyser.readFileAndAnalyse(filePath);

    if (result == TextAnalyser::UNABLE_TO_OPEN_FILE) {
        std::cout << "Unable to open the file";
        return 0;
    }

    std::cout << "File stats ::::: \n";
    std::cout << "Line count: " << textAnalyser.getLineCount() << "\n";
    std::cout << "Word count: " << textAnalyser.getWordCount() <<  "\n";
    std::cout << "Character count: " << textAnalyser.getCharCount() << "\n";
    std::cout << "Longest word: " + textAnalyser.getLongestWord() + "\n";
    std::cout << "Average word length " << textAnalyser.getAverageWordLength() << "\n";
    std::cout << "Top 5 occuring words \n";

    for (auto const& i : textAnalyser.getTop5Words()) {
        std::cout << i.word << " : " << i.count << std::endl;
    }

    std::cout << "How often each word appears \n";

    for (auto const& i : textAnalyser.getWordFreq()) {
        std::cout << i.first << " : " << i.second << std::endl;
    }

    return 0;
}