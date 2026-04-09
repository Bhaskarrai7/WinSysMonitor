#include <thread>
#include <windows.h>
#include "SystemMonitor.h"

void memoryThread() {
    SystemMonitor sm;
    while(true) {
        sm.printMemoryUsage();
        Sleep(1000) ;
    }
}