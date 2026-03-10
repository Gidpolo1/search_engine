#include "SearchServer.h"
#include <algorithm>
#include <set>
#include <sstream>
#include <cctype>

std::vector<std::vector<RelativeIndex>> SearchServer::search(const std::vector<std::string>& queries_input, int max_responses) {
    std::vector<std::vector<RelativeIndex>> result;

    for (const auto& query : queries_input) {
        std::stringstream ss(query);
        std::string word;
        std::set<std::string> unique_words;

        while (ss >> word) {
            std::transform(word.begin(), word.end(), word.begin(), [](unsigned char c){ return std::tolower(c); });
            unique_words.insert(word);
        }

        std::map<size_t, size_t> abs_relevance;
        for (const auto& w : unique_words) {
            auto entries = _index.GetWordCount(w);
            for (auto& entry : entries) {
                abs_relevance[entry.doc_id] += entry.count;
            }
        }

        if (abs_relevance.empty()) {
            result.push_back({});
            continue;
        }

        auto max_it = std::max_element(abs_relevance.begin(), abs_relevance.end(),
            [](const auto& a, const auto& b) { return a.second < b.second; });
        float max_abs = static_cast<float>(max_it->second);

        std::vector<RelativeIndex> query_results;
        for (auto const& [doc_id, abs_score] : abs_relevance) {
            query_results.push_back({doc_id, abs_score / max_abs});
        }

        std::sort(query_results.begin(), query_results.end(), [](const RelativeIndex& a, const RelativeIndex& b) {
            if (a.rank != b.rank) {
                return a.rank > b.rank;
            }
            return a.doc_id < b.doc_id;
        });

        if (query_results.size() > static_cast<size_t>(max_responses)) {
            query_results.resize(max_responses);
        }

        result.push_back(query_results);
    }
    return result;
}