#ifndef TEXT_ANALYSER_H
#define TEXT_ANALYSER_H

#include <string>
#include <unordered_map>

class TextAnalyser {

    public:
        // stuff that can be touched

        // status enum
        enum TextAnalyserStatus {
            OK,
            UNABLE_TO_OPEN_FILE
        };

        // function to read a files contents, analyses and returns the file stats
        TextAnalyserStatus readFileAndAnalyse(const std::string&);

        // returns the line count
        int getLineCount() const;

        // returns the word count
        int getWordCount() const;

        // returns the character count
        int getCharCount() const;

        // return the longest word
        std::string getLongestWord() const;

        // return the average word length
        double getAverageWordLength() const;

        // return how frequently each word occurs
        const std::unordered_map<std::string, int>& getWordFreq() const;

    private: 
        // internal state is hidden here can't be touched
        int lineCount = 0;
        int wordCount = 0;
        int charCount = 0;
        int wordLenTotal = 0;
        std::unordered_map<std::string, int> wordFreq = {};
        std::string longestWord = "";
        std::string currentWord = "";

        void processCharWord() {

            if (currentWord.size()) {
        
                //increase the word len total
                wordLenTotal += currentWord.size();
        
                //check current longest against word
                if (currentWord.size() > longestWord.size()) {
                    longestWord = currentWord;
                }
                // get the word in the map and increment the count
                wordFreq[currentWord]++;
        
                //reset word len and current word
                currentWord = "";
                wordCount++;
            }
        
        }

        void reset() {
            lineCount = 0;
            wordCount = 0;
            charCount = 0;
            wordLenTotal = 0;
            wordFreq = {};
            longestWord = "";
            currentWord = "";
        }
};

#endif