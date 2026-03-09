#include <iostream>
#include "BalenaInterface.hpp"
#include "DeviceHandler.hpp"

int main(){
    std::string responseBuffer;
    BalenaInterface balenaInterface(std::getenv("BALENA_API_KEY"));
    DeviceHandler deviceHandler;
    balenaInterface.RequestListFleetDevices(&responseBuffer);
    std::vector<BalenaDevice> devices = deviceHandler.ParseDevicesFromText(responseBuffer);
    for (BalenaDevice device:devices){
        std::cout<<"Device name: " << device.deviceName << " | Online: " << device.isOnline <<std::endl;
    }
    return 1;
}