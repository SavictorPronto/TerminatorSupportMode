#pragma once


#include <cstdlib>
#include <string>
#include <curl/curl.h>






class BalenaInterface
{
private:
    std::string m_balenaApiKey;    
    CURL* m_curlHandler;




public:
    BalenaInterface(char* apiKey);
    ~BalenaInterface(void);

    int RequestBalena(std::string endpoint,std::string* responsBuffer);
    void FillDefaultHeader(struct curl_slist*& headers);
    int RequestListFleetDevices(std::string* responseBuffer);

};



