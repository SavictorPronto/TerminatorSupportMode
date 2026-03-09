#include "BalenaInterface.hpp"
#include <iostream>

static std::string s_baseBalenaUrl = "https://api.balena-cloud.com";

static size_t WriteCallback(void* contents, size_t size, size_t nmemb, void* userp) {
    ((std::string*)userp)->append((char*)contents, size * nmemb);
    return size * nmemb;
}

BalenaInterface::BalenaInterface(char* apiKey):
m_balenaApiKey(apiKey)
{
    curl_global_init(CURL_GLOBAL_ALL);
}

BalenaInterface::~BalenaInterface(void)
{
    curl_global_cleanup();
}

void BalenaInterface::FillDefaultHeader(struct curl_slist*& headers){
    std::string authHeader = "Authorization: Bearer " + m_balenaApiKey;
    headers = curl_slist_append(headers, authHeader.c_str( ));
    headers = curl_slist_append(headers, "Content-Type: application/json");
}

int BalenaInterface::RequestBalena(std::string endpoint,std::string* responsBuffer){
    m_curlHandler = curl_easy_init( );
    int res = -1;
    if (m_curlHandler){
        curl_slist *headers = NULL;
        FillDefaultHeader(headers);

        std::string completeUrl = s_baseBalenaUrl + endpoint;
        curl_easy_setopt(m_curlHandler,CURLOPT_URL,completeUrl.c_str());
        curl_easy_setopt(m_curlHandler, CURLOPT_HTTPHEADER, headers);

        curl_easy_setopt(m_curlHandler, CURLOPT_WRITEFUNCTION, WriteCallback);
        curl_easy_setopt(m_curlHandler, CURLOPT_WRITEDATA, responsBuffer);

        res = curl_easy_perform(m_curlHandler);
        curl_slist_free_all(headers);
    }
    curl_easy_cleanup(m_curlHandler);
    m_curlHandler = nullptr;
    return res;
}

int BalenaInterface::RequestListFleetDevices(std::string* responseBuffer){
    int res = RequestBalena("/v7/device?$filter=belongs_to__application%20eq%202103252&$select=device_name,is_online",responseBuffer);
    return res;
}


