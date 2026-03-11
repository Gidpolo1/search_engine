#include "ConverterJSON.h"
#include <fstream>
#include <sstream>
#include <iomanip>
#include "json.hpp"

std::vector<std::string> ConverterJSON::GetTextDocuments() {
    std::vector<std::string> contents;
    std::ifstream configFile("config.json");
    if (!configFile.is_open()) {
        std::cerr << "config file not found" << std::endl;
        return contents;
    }

    nlohmann::json dict;
    configFile >> dict;
    for (const auto& path : dict["files"]) {
        std::ifstream doc(path);
        if (doc.is_open()) {
            std::string text((std::istreambuf_iterator<char>(doc)), std::istreambuf_iterator<char>());
            contents.push_back(text);
        } else {
            std::cerr << "File not found: " << path << std::endl;
        }
    }
    return contents;
}

int ConverterJSON::GetResponsesLimit() {
    std::ifstream configFile("config.json");
    if (!configFile.is_open()) return 5;

    nlohmann::json dict;
    configFile >> dict;
    return dict["config"].value("max_responses", 5);
}

std::vector<std::string> ConverterJSON::GetRequests() {
    std::vector<std::string> requests;
    std::ifstream requestFile("requests.json");
    if (!requestFile.is_open()) return requests;

    nlohmann::json dict;
    requestFile >> dict;
    for (const auto& request : dict["requests"]) {
        requests.push_back(request);
    }
    return requests;
}

void ConverterJSON::putAnswers(const std::vector<std::vector<RelativeIndex>>& answers) {
    nlohmann::json result_json;
    nlohmann::json answers_node;

    for (size_t i = 0; i < answers.size(); ++i) {
        std::stringstream ss;
        ss << "request" << std::setw(3) << std::setfill('0') << (i + 1);
        std::string request_name = ss.str();

        nlohmann::json request_node;

        if (answers[i].empty()) {
            request_node["result"] = false;
        } else {
            request_node["result"] = true;
            if (answers[i].size() == 1) {
                request_node["doc_id"] = answers[i][0].doc_id;
                request_node["rank"] = answers[i][0].rank;
            } else {
                nlohmann::json relevance_array = nlohmann::json::array();
                for (const auto& rel_idx : answers[i]) {
                    relevance_array.push_back({{"doc_id", rel_idx.doc_id}, {"rank", rel_idx.rank}});
                }
                request_node["relevance"] = relevance_array;
            }
        }
        answers_node[request_name] = request_node;
    }

    result_json["answers"] = answers_node;

    std::ofstream file("answers.json");

    if (!file.is_open()) {
        std::cerr << "Error: Cannot open answers.json for writing. Check permissions or disk space." << std::endl;
        return;
    }

    file << result_json.dump(4);
    file.close();
}