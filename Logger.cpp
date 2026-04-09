#include "Logger.h"
#include <fstream>

std::mutex Logger::mtx;

void Logger::log(const std::string& msg) {
    std::lock_guard<std::mutex> lock(mtx) ;
    
    std::ofstream file("log.txt", std::ios::app);
    file << msg << std::endl;
}