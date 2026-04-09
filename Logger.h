#pragma once
#include <string>
#include <mutex>

class Logger {
private:
    static std::mutex mtx ;

public:
    static void log(const std::string& msg);
};