#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H
#include <chrono>
#include <unordered_map>
#include <string>
#include <iostream>

class Benchmark {
public:
    static void Start(const std::string& tag);
    static void End(const std::string& tag);

private:
    static std::unordered_map<std::string, std::chrono::steady_clock::time_point> startTimes;
};

#endif