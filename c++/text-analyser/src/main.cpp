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
    std::cout << "Line count: " + std::to_string(textAnalyser.getLineCount()) + "\n";
    std::cout << "Word count: " + std::to_string(textAnalyser.getWordCount()) + "\n";
    std::cout << "Character count: " + std::to_string(textAnalyser.getCharCount()) + "\n";
    std::cout << "Longest word: " + textAnalyser.getLongestWord() + "\n";
    std::cout << "Average word length " + std::to_string(textAnalyser.getAverageWordLength()) + "\n";
    std::cout << "How often each word appears \n";

    for (auto const& i : textAnalyser.getWordFreq()) {
        std::cout << i.first << " : " << std::to_string(i.second) << std::endl;
    }


    return 0;
}