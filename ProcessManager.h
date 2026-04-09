// #pragma once
// class ProcessManager {
// public:
//     void listProcesses();
// };

#pragma once
#include <windows.h>
#include <string>

class ProcessManager {
public:
    void listProcesses() ;
    void killProcess(DWORD pid);
    void runProgram(const std::string& app);
};