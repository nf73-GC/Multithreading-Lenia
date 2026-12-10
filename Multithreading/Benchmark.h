#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H
#include <chrono>
#include <unordered_map>
#include <string>
#include <iostream>
#include <thread>
#include <format>

class Benchmark {
public:
    static void Start(const std::string& tag);
    static void End(const std::string& tag, const std::string& additionalMessage = "");

private:
    static std::unordered_map<std::thread::id,std::unordered_map<std::string, std::chrono::steady_clock::time_point>> startTimes;
};

#endif