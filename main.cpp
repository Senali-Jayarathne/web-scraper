#include "scraper.h"
#include <iostream>
#include <thread>
#include <chrono>
#include <limits>

int main() {
    int choice;

    while (true) {
        std::cout << "\n=== Web Scraper ===\n";
        std::cout << "1. Scrape a URL\n";
        std::cout << "2. Scrape + count keyword\n";
        std::cout << "0. Exit\n";
        std::cout << "Choice: ";

        std::cin >> choice;

        if (std::cin.fail()) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid input.\n";
            continue;
        }

        if (choice == 1) {
            std::string url;
            std::cout << "Enter URL (include https://): ";
            std::cin.ignore();
            std::getline(std::cin, url);

            std::cout << "Fetching...\n";

            // Rate limit — wait 1 second before each request
            std::this_thread::sleep_for(std::chrono::seconds(1));

            std::string html = fetchPage(url);
            if (html.empty()) continue;

            ScrapeResult result;
            result.url     = url;
            result.title   = extractTitle(html);
            result.links   = extractLinks(html);
            result.rawHtml = html;

            displayResult(result);

            std::cout << "Save result to file? (y/n): ";
            char save;
            std::cin >> save;
            if (save == 'y' || save == 'Y') {
                saveResult(result);
            }

        } else if (choice == 2) {
            std::string url;
            std::cout << "Enter URL (include https://): ";
            std::cin.ignore();
            std::getline(std::cin, url);

            std::string keyword;
            std::cout << "Enter keyword to count: ";
            std::getline(std::cin, keyword);

            std::cout << "Fetching...\n";
            std::this_thread::sleep_for(std::chrono::seconds(1));

            std::string html = fetchPage(url);
            if (html.empty()) continue;

            ScrapeResult result;
            result.url     = url;
            result.title   = extractTitle(html);
            result.links   = extractLinks(html);
            result.rawHtml = html;

            displayResult(result);

            int count = countKeyword(html, keyword);
            std::cout << "Keyword \"" << keyword << "\" appears " << count << " times.\n\n";

        } else if (choice == 0) {
            std::cout << "Goodbye!\n";
            break;
        } else {
            std::cout << "Invalid option.\n";
        }
    }

    return 0;
}