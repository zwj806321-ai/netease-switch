/**
 * @file HttpClient.h
 * @brief HTTP 客户端 — 基于 libcurl 的异步 HTTP 请求封装
 */

#pragma once

#include <string>
#include <functional>
#include <curl/curl.h>

class HttpClient {
public:
    /**
     * @brief 获取单例
     */
    static HttpClient& getInstance();

    /**
     * @brief 初始化（应在 SDL 初始化后调用一次）
     */
    void init();

    /**
     * @brief 清理（应用退出前调用）
     */
    void cleanup();

    /**
     * @brief 同步 GET 请求
     * @param url 请求地址
     * @param responseBody 输出：响应内容
     * @return HTTP 状态码（200 成功，0 连接失败）
     */
    int get(const std::string& url, std::string& responseBody);

    /**
     * @brief 下载文件到本地
     * @param url 文件地址
     * @param filePath 保存路径
     * @return 成功返回 true
     */
    bool download(const std::string& url, const std::string& filePath);

    /**
     * @brief 设置请求超时（秒）
     */
    void setTimeout(int seconds);

    /**
     * @brief 设置 API 基础 URL
     */
    void setBaseURL(const std::string& baseURL);

    /**
     * @brief 获取 API 基础 URL
     */
    std::string getBaseURL() const;

    /**
     * @brief URL 编码
     */
    static std::string urlEncode(const std::string& value);

private:
    HttpClient();
    ~HttpClient();

    HttpClient(const HttpClient&) = delete;
    HttpClient& operator=(const HttpClient&) = delete;

    CURL* m_curl;
    int m_timeout;
    std::string m_baseURL;
    bool m_initialized;

    static size_t writeCallback(void* contents, size_t size, size_t nmemb, void* userp);
    static size_t writeFileCallback(void* contents, size_t size, size_t nmemb, void* userp);
};
