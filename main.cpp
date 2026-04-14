#include <curl/curl.h>
#include <iostream>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

std::mutex cout_mutex;

size_t WriteCallback(void *contents, size_t size, size_t nmemb,
                     std::string *output) {
  size_t totalSize = size * nmemb;
  output->append((char *)contents, totalSize);
  return totalSize;
}

void process_response(std::string response) {
  // Placeholder for processing logic
  // For example, parsing HTML, extracting links, etc.
  // I'll finish this later
  //
  printf(response.c_str());
  printf("\n\n");
  printf("Response processed.\n");
}

bool is_allowed_by_robots(const std::string &url) {
  // Basic implementation: In a real scenario, you should fetch and parse
  // robots.txt. For Wikipedia, check https://en.wikipedia.org/robots.txt This
  // is a placeholder for the logic.
  if (url.find("/api/rest_v1/") != std::string::npos) {
    return true; // REST API is generally allowed for bots with User-Agent
  }
  return false;
}

// Fetch a single URL
void fetch_url(const std::string &url) {
  // if (!is_allowed_by_robots(url)) {
  //   std::lock_guard<std::mutex> lock(cout_mutex);
  //   std::cerr << "URL disallowed by robots.txt: " << url << "\n";
  //   return;
  // }

  // Crawl delay to prevent rate limiting
  // std::this_thread::sleep_for(std::chrono::milliseconds(1000));

  CURL *curl = curl_easy_init();
  struct curl_slist *headers = NULL;

  if (!curl)
    return;

  std::string response;

  headers = curl_slist_append(headers, "Content-Type: application/json");
  headers = curl_slist_append(headers, "Accept: */*");
  headers = curl_slist_append(
      headers, "User-Agent: MyResearchBot/1.0 (contact@example.com)");

  curl_easy_setopt(curl, CURLOPT_URL, url.c_str());
  curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, WriteCallback);
  curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
  curl_easy_setopt(curl, CURLOPT_HTTPHEADER, headers);

  // Performance tweaks
  curl_easy_setopt(curl, CURLOPT_FOLLOWLOCATION, 1L);
  curl_easy_setopt(curl, CURLOPT_ACCEPT_ENCODING, "");
  curl_easy_setopt(curl, CURLOPT_TIMEOUT, 0L);

  CURLcode res = curl_easy_perform(curl);

  process_response(response);
  if (res == CURLE_OK) {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cout << "Fetched: " << url << "\n";
    std::cout << "Size: " << response.size() << " bytes\n\n";
  } else {
    std::lock_guard<std::mutex> lock(cout_mutex);
    std::cerr << "Error fetching " << url << ": " << curl_easy_strerror(res)
              << "\n";
  }

  curl_easy_cleanup(curl);
}

// void visit_url(const std::string& url, std::vector<std::thread> threads) {
//     threads.emplace_back(fetch_url, url);
// }

int main() {
  curl_global_init(CURL_GLOBAL_ALL);

  std::string url = "https://en.wikipedia.org/w/"
                    "api.php?action=parse&page=Earth&prop=text&format=json";
  // std::vector<std::string> urls = {
  //     "https://example.com",
  //     "https://httpbin.org/get",
  //     "https://www.wikipedia.org"
  // };

  std::vector<std::thread> threads;

  // Visit a single URL
  // for (const auto& url : urls) {
  // threads.emplace_back(fetch_url, url);
  // }
  //
  //

  threads.emplace_back(fetch_url, url);
  // visit_url(url, threads);

  for (auto &t : threads) {
    t.join();
  }

  curl_global_cleanup();
  return 0;
}
