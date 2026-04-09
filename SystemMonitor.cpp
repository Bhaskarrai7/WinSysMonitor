// #include "SystemMonitor.h"
// #include <windows.h>
// #include <iostream>

// using namespace std;

// void SystemMonitor::printMemoryUsage() {
//     MEMORYSTATUSEX memInfo;
//     memInfo.dwLength = sizeof(memInfo);

//     GlobalMemoryStatusEx(&memInfo);

//     cout << "Memory Usage: "
//          << memInfo.dwMem oryLoad << "%\n";
// }
#include "SystemMonitor.h"
#include "Logger.h"
#include <windows.h>
#include <iostream>

using namespace std;

void SystemMonitor::printMemoryUsage() {
    MEMORYSTATUSEX memInfo;
    memInfo.dwLength = sizeof(memInfo);

    GlobalMemoryStatusEx(&memInfo);

    string msg = "Memory Usage: " + to_string(memInfo.dwMemoryLoad) + "%";

    cout << msg << endl;
    Logger::log(msg);
}