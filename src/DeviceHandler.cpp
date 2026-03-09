#include "DeviceHandler.hpp"

DeviceHandler::DeviceHandler()
{
}

DeviceHandler::~DeviceHandler()
{
}

std::vector<BalenaDevice> DeviceHandler::ParseDevicesFromText(std::string responseBuffer){
    std::vector<BalenaDevice> deviceVector;   
    nlohmann::json data = nlohmann::json::parse(responseBuffer);
    for (const auto& item : data["d"]) {
        BalenaDevice device;
        device.deviceName = item.value("device_name", "unknown");
        device.isOnline = item.value("is_online", false);  
        deviceVector.push_back(device);
    }
    return deviceVector;
}
