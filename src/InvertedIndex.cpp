#include "InvertedIndex.h"
#include <sstream>
#include <thread>
#include <algorithm>
#include <cctype>

void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& input_docs) {
    docs = input_docs;
    freq_dictionary.clear();
    std::vector<std::thread> threads;

    for (size_t i = 0; i < docs.size(); ++i) {
        threads.emplace_back([this, i]() {
            std::stringstream ss(docs[i]);
            std::string word;
            std::map<std::string, size_t> local_counts;

            while (ss >> word) {
                std::transform(word.begin(), word.end(), word.begin(), [](unsigned char c){ return std::tolower(c); });
                local_counts[word]++;
            }

            std::lock_guard<std::mutex> lock(index_mutex);
            for (auto const& [w, count] : local_counts) {
                freq_dictionary[w].push_back({i, count});
            }
        });
    }

    for (auto& th : threads) th.join();
}

std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) const {
    std::lock_guard<std::mutex> lock(index_mutex);
    if (freq_dictionary.count(word)) {
        return freq_dictionary.at(word);
    }
    return {};
}