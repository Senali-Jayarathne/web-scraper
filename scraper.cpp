#include "scraper.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <thread>
#include <chrono>
#include <curl/curl.h>

// libcurl requires a callback function to collect response data
static size_t writeCallback(void* contents, size_t size, size_t nmemb, std::string* output) {
    size_t totalSize = size * nmemb;
    output->append((char*)contents, totalSize);
    return totalSize;
}

std::string fetchPage(const std::string& url) {
    CURL* curl = curl_easy_init();
    std::string response;

    if (!curl) {
        std::cout << "Error: could not initialize curl.\n";
        return "";
    }

    curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
    curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, writeCallback);
    curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
    curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);  // follow redirects
    curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);         // 10 second timeout
    curl_easy_setopt(curl, CURLOPT_USERAGENT, "Mozilla/5.0"); // identify as browser

    CURLcode res = curl_easy_perform(curl);

    if (res != CURLE_OK) {
        std::cout << "Fetch error: " << curl_easy_strerror(res) << "\n";
        response = "";
    }

    curl_easy_cleanup(curl);
    return response;
}

std::string extractTitle(const std::string& html) {
    std::string lower = html;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    size_t start = lower.find("<title>");
    size_t end   = lower.find("</title>");

    if (start == std::string::npos || end == std::string::npos) {
        return "No title found";
    }

    start += 7; // move past "<title>"
    return html.substr(start, end - start);
}

std::vector<std::string> extractLinks(const std::string& html) {
    std::vector<std::string> links;
    std::string lower = html;
    std::transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    size_t pos = 0;
    while (true) {
        // Find next href=
        size_t hrefPos = lower.find("href=\"", pos);
        if (hrefPos == std::string::npos) break;

        hrefPos += 6; // move past href="

        size_t endPos = lower.find("\"", hrefPos);
        if (endPos == std::string::npos) break;

        std::string link = html.substr(hrefPos, endPos - hrefPos);

        // Only keep http/https links
        if (link.substr(0, 4) == "http") {
            links.push_back(link);
        }

        pos = endPos + 1;
    }

    return links;
}

int countKeyword(const std::string& html, const std::string& keyword) {
    std::string lowerHtml = html;
    std::string lowerKey  = keyword;

    std::transform(lowerHtml.begin(), lowerHtml.end(), lowerHtml.begin(), ::tolower);
    std::transform(lowerKey.begin(),  lowerKey.end(),  lowerKey.begin(),  ::tolower);

    int count = 0;
    size_t pos = 0;

    while ((pos = lowerHtml.find(lowerKey, pos)) != std::string::npos) {
        count++;
        pos += lowerKey.length();
    }

    return count;
}

void displayResult(const ScrapeResult& result) {
    std::cout << "\n--- Scrape Result ---\n";
    std::cout << "URL   : " << result.url   << "\n";
    std::cout << "Title : " << result.title << "\n";
    std::cout << "Links : " << result.links.size() << " found\n";

    if (!result.links.empty()) {
        std::cout << "\nFirst 5 links:\n";
        int limit = std::min((int)result.links.size(), 5);
        for (int i = 0; i < limit; i++) {
            std::cout << "  " << result.links[i] << "\n";
        }
    }
    std::cout << "---------------------\n\n";
}

void saveResult(const ScrapeResult& result) {
    std::ofstream file("scrape_result.txt");

    if (!file.is_open()) {
        std::cout << "Error: could not save result.\n";
        return;
    }

    file << "URL: "   << result.url   << "\n";
    file << "Title: " << result.title << "\n";
    file << "Links found: " << result.links.size() << "\n\n";

    for (const std::string& link : result.links) {
        file << link << "\n";
    }

    file.close();
    std::cout << "Result saved to scrape_result.txt\n";
}