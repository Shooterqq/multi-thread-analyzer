//
// Created by p on 12/31/26.
//

// std
#include <iostream>
#include <thread>
#include <vector>
#include <queue>
#include <mutex>
#include <condition_variable>
#include <chrono>
#include <syncstream>
#include <cstdint>
#include <algorithm>

// owned
#include "ThreadPool.h"

mta::ThreadPool::ThreadPool(const unsigned int threadCount) {
    // walidacja count
    std::cout << "Creating " << threadCount << " workers\n";

    for (unsigned int i = 0; i < threadCount; ++i) {
        workers.emplace_back([this, i](const std::stop_token &token) {

            while (true) {
                std::uint64_t number;

                    if constexpr (std::unique_lock lock(queueMutex); true) {
                    condition.wait(lock, token, [this] {
                        return !tasks.empty();
                    });

                    if (tasks.empty())
                        return;

                    number = tasks.front();
                    tasks.pop();
                }

                const bool result = isPrime(number);

                std::osyncstream(std::cout)
                    << "Worker " << i
                    << " | Number: " << number
                    << " | Prime: " << std::boolalpha << result
                    << '\n';
            }
        });
    }
}

mta::ThreadPool::~ThreadPool() {
    for (auto& worker : workers) {
        worker.request_stop();
    }

    condition.notify_all();
}

void mta::ThreadPool::submit(const std::uint64_t number) {
    {
        std::lock_guard lock(queueMutex);
        tasks.push(number);
    }

    condition.notify_one();
}

bool mta::ThreadPool::isPrime(const std::uint64_t number) {
    if (number < 2) {
        return false;
    }

    for (std::uint64_t i = 2; i <= number / i; ++i) {
        if (number % i == 0) {
            return false;
        }
    }

    return true;
}
