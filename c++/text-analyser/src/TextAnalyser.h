#ifndef TEXT_ANALYSER_H
#define TEXT_ANALYSER_H

#include <algorithm>
#include <cstddef>
#include <string>
#include <unordered_map>
#include <vector>

class TextAnalyser {

    public:
        // stuff that can be touched

        // status enum
        enum TextAnalyserStatus {
            OK,
            UNABLE_TO_OPEN_FILE
        };
        
        struct WordStats {
            std::string word;
            std::size_t count;

            bool operator==(const WordStats& other) const {
                return word == other.word && count == other.count;
            }
        };

        // function to read a files contents, analyses and returns the file stats
        TextAnalyserStatus readFileAndAnalyse(const std::string&);

        // returns the line count
        std::size_t getLineCount() const;

        // returns the word count
        std::size_t getWordCount() const;

        // returns the character count
        std::size_t getCharCount() const;

        // return the longest word
        std::string getLongestWord() const;

        // return the average word length
        double getAverageWordLength() const;

        // return the top 5 most occuring words
        const std::vector<WordStats> & getTop5Words() const;

        // return how frequently each word occurs
        const std::unordered_map<std::string, std::size_t>& getWordFreq() const;

    private: 
        // internal state is hidden here can't be touched
        std::size_t lineCount = 0;
        std::size_t wordCount = 0;
        std::size_t charCount = 0;
        std::size_t wordLenTotal = 0;
        std::unordered_map<std::string, std::size_t> wordFreq = {};
        std::vector<WordStats> top5Words = {};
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
            top5Words = {};
        }

        void computeTop5Words() {

            for (auto i : wordFreq) {
                top5Words.push_back(WordStats {i.first, i.second});
            }

            std::size_t mid = std::min(std::size_t(5), top5Words.size());

            // partially sort the list so the first 5 terms are largest to smallest
            std::partial_sort(
                top5Words.begin(), top5Words.begin() + mid, top5Words.end(), 
                [](const WordStats& a, const WordStats& b) { if (a.count == b.count){return a.word < b.word;} else return a.count > b.count; }
            );

            if (top5Words.size() > 5) {
                top5Words.resize(5);
            }
        }
};

#endif