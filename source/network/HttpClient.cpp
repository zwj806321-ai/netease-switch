/**
 * @file HttpClient.cpp
 * @brief HttpClient 实现
 */

#include "HttpClient.h"
#include "../Config.h"
#include <cstring>
#include <fstream>

HttpClient& HttpClient::getInstance() {
    static HttpClient instance;
    return instance;
}

HttpClient::HttpClient()
    : m_curl(nullptr)
    , m_timeout(HTTP_TIMEOUT)
    , m_baseURL(API_BASE_URL)
    , m_initialized(false)
{
}

HttpClient::~HttpClient() {
    cleanup();
}

void HttpClient::init() {
    if (m_initialized) return;

    curl_global_init(CURL_GLOBAL_ALL);
    m_curl = curl_easy_init();

    if (m_curl) {
        // 设置默认选项
        curl_easy_setopt(m_curl, CURLOPT_TIMEOUT, (long)m_timeout);
        curl_easy_setopt(m_curl, CURLOPT_CONNECTTIMEOUT, (long)m_timeout);
        curl_easy_setopt(m_curl, CURLOPT_FOLLOWLOCATION, 1L);
        curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYPEER, 0L);  // Switch 上跳过 SSL 验证
        curl_easy_setopt(m_curl, CURLOPT_SSL_VERIFYHOST, 0L);
        curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, writeCallback);
    }

    m_initialized = true;
    SDL_Log("[HttpClient] Initialized, base URL: %s", m_baseURL.c_str());
}

void HttpClient::cleanup() {
    if (m_curl) {
        curl_easy_cleanup(m_curl);
        m_curl = nullptr;
    }
    if (m_initialized) {
        curl_global_cleanup();
        m_initialized = false;
    }
}

int HttpClient::get(const std::string& url, std::string& responseBody) {
    if (!m_curl) {
        SDL_Log("[HttpClient] Error: not initialized");
        return 0;
    }

    responseBody.clear();

    std::string fullUrl = url;
    // 如果不是完整 URL，加上 base URL
    if (url.find("http") != 0) {
        fullUrl = m_baseURL + url;
    }

    curl_easy_setopt(m_curl, CURLOPT_URL, fullUrl.c_str());
    curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, &responseBody);
    curl_easy_setopt(m_curl, CURLOPT_HTTPGET, 1L);

    CURLcode res = curl_easy_perform(m_curl);

    if (res != CURLE_OK) {
        SDL_Log("[HttpClient] GET failed: %s (%s)", fullUrl.c_str(), curl_easy_strerror(res));
        return 0;
    }

    long httpCode = 0;
    curl_easy_getinfo(m_curl, CURLINFO_RESPONSE_CODE, &httpCode);

    SDL_Log("[HttpClient] GET %s → HTTP %ld, %zu bytes",
            fullUrl.c_str(), httpCode, responseBody.size());

    return (int)httpCode;
}

bool HttpClient::download(const std::string& url, const std::string& filePath) {
    if (!m_curl) return false;

    std::string fullUrl = url;
    if (url.find("http") != 0) {
        fullUrl = m_baseURL + url;
    }

    FILE* fp = fopen(filePath.c_str(), "wb");
    if (!fp) {
        SDL_Log("[HttpClient] Cannot open file for writing: %s", filePath.c_str());
        return false;
    }

    curl_easy_setopt(m_curl, CURLOPT_URL, fullUrl.c_str());
    curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, writeFileCallback);
    curl_easy_setopt(m_curl, CURLOPT_WRITEDATA, fp);

    CURLcode res = curl_easy_perform(m_curl);
    fclose(fp);

    // 恢复 write callback
    curl_easy_setopt(m_curl, CURLOPT_WRITEFUNCTION, writeCallback);

    if (res != CURLE_OK) {
        SDL_Log("[HttpClient] Download failed: %s", curl_easy_strerror(res));
        return false;
    }

    long httpCode = 0;
    curl_easy_getinfo(m_curl, CURLINFO_RESPONSE_CODE, &httpCode);

    return httpCode == 200;
}

void HttpClient::setTimeout(int seconds) {
    m_timeout = seconds;
    if (m_curl) {
        curl_easy_setopt(m_curl, CURLOPT_TIMEOUT, (long)seconds);
        curl_easy_setopt(m_curl, CURLOPT_CONNECTTIMEOUT, (long)seconds);
    }
}

void HttpClient::setBaseURL(const std::string& baseURL) {
    m_baseURL = baseURL;
}

std::string HttpClient::getBaseURL() const {
    return m_baseURL;
}

std::string HttpClient::urlEncode(const std::string& value) {
    if (!m_curl) {
        // 无 curl 实例时做基础转义
        std::string encoded;
        for (char c : value) {
            if (isalnum(c) || c == '-' || c == '_' || c == '.' || c == '~') {
                encoded += c;
            } else {
                char buf[4];
                snprintf(buf, sizeof(buf), "%%%02X", (unsigned char)c);
                encoded += buf;
            }
        }
        return encoded;
    }

    char* escaped = curl_easy_escape(m_curl, value.c_str(), (int)value.length());
    std::string result(escaped);
    curl_free(escaped);
    return result;
}

// --- 回调 ---

size_t HttpClient::writeCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t totalSize = size * nmemb;
    std::string* buffer = static_cast<std::string*>(userp);
    buffer->append(static_cast<char*>(contents), totalSize);
    return totalSize;
}

size_t HttpClient::writeFileCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    size_t totalSize = size * nmemb;
    FILE* fp = static_cast<FILE*>(userp);
    return fwrite(contents, size, nmemb, fp) * size;
}
