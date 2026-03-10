#include <gtest/gtest.h>
#include "InvertedIndex.h"
#include "SearchServer.h"

TEST(TestCaseInvertedIndex, TestBasic) {
    const std::vector<std::string> docs = {
        "london is the capital of great britain",
        "big ben is the nickname for the Great Bell of the striking clock"
    };
    const std::vector<std::string> requests = {"london", "great"};
    const std::vector<std::vector<Entry>> expected = {
        {{0, 1}},
        {{0, 1}, {1, 1}}
    };

    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);

    for (size_t i = 0; i < requests.size(); ++i) {
        auto result = idx.GetWordCount(requests[i]);
        ASSERT_EQ(result, expected[i]);
    }
}

TEST(TestCaseInvertedIndex, TestInvertedIndexMissingWord) {
    const std::vector<std::string> docs = {
        "a b c d e f g h i j k l",
        "strawberry vanilla chocolate"
    };
    const std::vector<std::string> requests = {"m", "blueberry"};
    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);

    for (const auto& request : requests) {
        auto result = idx.GetWordCount(request);
        ASSERT_TRUE(result.empty());
    }
}

TEST(TestCaseSearchServer, TestTop5) {
    const std::vector<std::string> docs = {
        "london is the capital of great britain",
        "london is the capital of great britain",
        "london is the capital of great britain",
        "london is the capital of great britain",
        "london is the capital of great britain",
        "london is the capital of great britain"
    };
    const std::vector<std::string> requests = {"london"};

    InvertedIndex idx;
    idx.UpdateDocumentBase(docs);
    SearchServer engine(idx);

    auto result = engine.search(requests, 5);
    ASSERT_EQ(result[0].size(), 5);
}