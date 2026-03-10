#include <iostream>
#include "ConverterJSON.h"
#include "InvertedIndex.h"
#include "SearchServer.h"

int main() {
    ConverterJSON converter;

    std::cout << "Starting Search Engine..." << std::endl;
    std::vector<std::string> texts = converter.GetTextDocuments();

    if (texts.empty()) {
        std::cerr << "No documents to index. Check config.json" << std::endl;
        return 1;
    }

    InvertedIndex idx;
    idx.UpdateDocumentBase(texts);

    SearchServer engine(idx);
    std::vector<std::string> requests = converter.GetRequests();
    int limit = converter.GetResponsesLimit();

    auto search_results = engine.search(requests, limit);

    converter.putAnswers(search_results);
    
    std::cout << "Search completed. Results saved to answers.json" << std::endl;

    return 0;
}