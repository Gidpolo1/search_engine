#pragma once
#include <iostream>
#include <vector>
#include <string>
#include "SearchServer.h"

class ConverterJSON {
public:
    ConverterJSON() = default;
    std::vector<std::string> GetTextDocuments();
    int GetResponsesLimit();
    std::vector<std::string> GetRequests();
    void putAnswers(const std::vector<std::vector<RelativeIndex>>& answers);
};