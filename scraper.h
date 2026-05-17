#ifndef SCRAPER_H
#define SCRAPER_H

#include <string>
#include <vector>

struct ScrapeResult {
    std::string url;
    std::string title;
    std::vector<std::string> links;
    std::string rawHtml;
};

std::string fetchPage(const std::string& url);
std::string extractTitle(const std::string& html);
std::vector<std::string> extractLinks(const std::string& html);
int countKeyword(const std::string& html, const std::string& keyword);
void saveResult(const ScrapeResult& result);
void displayResult(const ScrapeResult& result);

#endif