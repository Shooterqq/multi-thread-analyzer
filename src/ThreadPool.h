//
// Created by p on 12/31/26.
//

#pragma once

namespace mta {
    class ThreadPool {
    public:
        explicit ThreadPool(unsigned int threadCount = std::max(1U, std::thread::hardware_concurrency()));
        ~ThreadPool();

        void submit(std::uint64_t number);

    private:
        std::vector<std::jthread> workers;
        std::queue<std::uint64_t> tasks;

        std::mutex queueMutex;
        std::condition_variable_any condition;

        static bool isPrime(std::uint64_t number);
    };
}
