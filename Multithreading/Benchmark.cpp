#include "Benchmark.h"

std::unordered_map<std::thread::id, std::unordered_map<std::string, std::chrono::steady_clock::time_point>> Benchmark::startTimes;

void Benchmark::Start(const std::string& tag)
{
    startTimes[std::this_thread::get_id()][tag] = std::chrono::steady_clock::now();
}

void Benchmark::End(const std::string& tag)
{
    auto itThread = startTimes.find(std::this_thread::get_id());
    if (itThread == startTimes.end())
    {
        std::cerr << "[Benchmark] Nothing on this thread " << tag << std::endl;
        return;
    }

    auto it = itThread->second.find(tag);
    if (it == itThread->second.end())
    {
        std::cerr << "[Benchmark] Tag unknown: " << tag << std::endl;
        return;
    }

    auto elapsed = std::chrono::steady_clock::now() - it->second;
    auto us = std::chrono::duration_cast<std::chrono::microseconds>(elapsed).count();

    std::cout << "[Benchmark] " << tag << " : ";

    if (us < 1'000) {
        std::cout << us << " micros";
    }
    else if (us < 1'000'000) {
        std::cout << us / 1'000.0 << " ms";
    }
    else {
        std::cout << us / 1'000'000.0 << " s";
    }

    std::cout << std::endl;
    itThread->second.erase(it);
}