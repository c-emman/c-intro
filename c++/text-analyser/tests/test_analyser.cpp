#include <cassert>
#include <iostream>
#include <stdio.h>
#include <string>
#include "../src/TextAnalyser.h"


int main(void) {

    // create the text analyser object to test
    TextAnalyser::TextAnalyserStatus resultFake;

    TextAnalyser textAnalyserFake = TextAnalyser();

    resultFake = textAnalyserFake.readFileAndAnalyse("samples/fake_file.txt");

    assert(resultFake == TextAnalyser::UNABLE_TO_OPEN_FILE && "Fake file path should have failed");

    TextAnalyser::TextAnalyserStatus result;

    TextAnalyser textAnalyser = TextAnalyser();

    result = textAnalyser.readFileAndAnalyse("samples/example.txt");

    assert(result == TextAnalyser::OK && "File path failed to open");

    assert(textAnalyser.getLineCount() == 3);
    assert(textAnalyser.getWordCount() == 15);
    assert(textAnalyser.getCharCount() == 43);
    assert(textAnalyser.getLongestWord() =="bird");
    assert(textAnalyser.getAverageWordLength() == 2.6);
    std::vector<TextAnalyser::WordStats> testTop5Words =  { {"a", 3}, {"the", 3}, {"cat", 2}, {"and", 1}, {"bird", 1} };
    assert(textAnalyser.getTop5Words() == testTop5Words);

    std::cout << "All test Pass. \n";
}