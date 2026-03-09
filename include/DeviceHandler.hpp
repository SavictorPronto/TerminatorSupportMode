#pragma once

#include <string>
#include <vector>
#include <nlohmann/json.hpp>


struct BalenaDevice
{
    std::string deviceName;
    bool isOnline;
};



class DeviceHandler
{
private:
    /* data */
public:
    DeviceHandler(/* args */);
    ~DeviceHandler();


    std::vector<BalenaDevice> ParseDevicesFromText(std::string responseBuffer);
};

