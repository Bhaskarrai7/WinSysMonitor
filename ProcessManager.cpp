#include "ProcessManager.h"
#include <windows.h>
#include <tlhelp32.h>
#include <iostream>
#include <cstring>

using namespace std;

void ProcessManager::listProcesses() {
    PROCESSENTRY32 pe32 ;
    HANDLE snapshot = CreateToolhelp32Snapshot(TH32CS_SNAPPROCESS, 0);

    if(snapshot == INVALID_HANDLE_VALUE) {
        cout << "Failed to get snapshot\n";
        return;
    }

    pe32.dwSize = sizeof(PROCESSENTRY32);

    if(Process32First(snapshot, &pe32)) {
        do {
            wcout << pe32.szExeFile << " | PID: " << pe32.th32ProcessID << endl;
        } while(Process32Next(snapshot, &pe32));
    }

    CloseHandle(snapshot);
}

void ProcessManager::killProcess(DWORD pid) {
    HANDLE hProcess = OpenProcess(PROCESS_TERMINATE, FALSE, pid);

    if(hProcess) {
        TerminateProcess(hProcess, 0);
        cout << "Process killed successfully\n";
        CloseHandle(hProcess);
    } else {
        cout << "Failed to kill process\n";
    }
}

void ProcessManager::runProgram(const std::string& app) {
    STARTUPINFOA si = { sizeof(si) };
    PROCESS_INFORMATION pi;

    // Convert std::string → std::wstring
    std::wstring wapp(app.begin(), app.end());

    // Create mutable buffer
    char cmd[256];                 
    strcpy(cmd, app.c_str());  


    if(CreateProcessA(
        app.c_str(),
        NULL,  // command
        NULL,
        NULL,
        FALSE,
        0,
        NULL,
        NULL,
        &si,
        &pi)) 
    {
        cout << "Program started successfully\n";
        CloseHandle(pi.hProcess);
        CloseHandle(pi.hThread);
    } 
    else {
        cout << "Failed to start program\n";
    }
}