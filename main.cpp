// #include <iostream>
// #include "SystemMonitor.h"
// #include "ProcessManager.h"
// #include <thread>

// using namespace std;

// int main() {
//     SystemMonitor sm;
//     ProcessManager pm;

//     std::thread t1(memoryThread);

//     while(true) {
//         cout << "\n1. Show Processes\n2. Exit\nChoice: ";
//         int ch;
//         cin >> ch;

//         if(ch == 1) {
//             pm.listProcesses();
//         } else {
//             break;
//         }
//     }

//     t1.detach(); // background thread
//     return 0;
// }

//g++ main.cpp SystemMonitor.cpp ProcessManager.cpp ./Logger.cpp -o monitor

#include <iostream>
#include <thread>
#include <windows.h>
#include "SystemMonitor.h"
#include "ProcessManager.h"
#include "Logger.h"


using namespace std;

void memoryThread() {
    SystemMonitor sm;
    while(true) {
        sm.printMemoryUsage();
        Sleep(100000); // every 2 sec
    }
}

int main() {
    ProcessManager pm;

    // Start background thread
    thread t1(memoryThread);
    t1.detach();

    while(true) {
        system("color 0A") ;
        cout << "\n===== MENU =====\n";
        cout << "1. List Processes\n";
        cout << "2. Kill Process\n";
        cout << "3. Run Program\n";
        cout << "4. Exit\n";
        cout << "Enter choice: ";

        int ch;
        cin >> ch;

        if(ch == 1) {
            pm.listProcesses();
        }
        else if(ch == 2) {
            DWORD pid;
            cout << "Enter PID: ";
            cin >> pid;
            pm.killProcess(pid);
        }
        else if(ch == 3) {
            cin.ignore();
            string app;
            cout << "Enter program (e.g. notepad.exe): ";
            getline(cin, app);
            
            pm.runProgram(app);
        }
        else {
            break;
        }
    }

    return 0;
}