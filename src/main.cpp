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

namespace mta {

    class ThreadPool {
    public:
        ThreadPool() {
            const unsigned int threadCount = std::max(1U, std::thread::hardware_concurrency());

            std::cout << "Creating " << threadCount << " workers\n";

            for (unsigned int i = 0; i < threadCount; ++i) {
                workers.emplace_back([this, i](const std::stop_token &token) {

                    while (true) {
                        std::uint64_t number;

                        {
                            std::unique_lock lock(queueMutex);

                            condition.wait(lock, token, [this] {
                                return !tasks.empty();
                            });

                            if (tasks.empty()) {
                                return;
                            }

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

        void submit(std::uint64_t number) {
            {
                std::lock_guard lock(queueMutex);
                tasks.push(number);
            }

            condition.notify_one();
        }

        ~ThreadPool() {
            for (auto& worker : workers) {
                worker.request_stop();
            }

            condition.notify_all();
        }

    private:
        std::vector<std::jthread> workers;
        std::queue<std::uint64_t> tasks;

        std::mutex queueMutex;
        std::condition_variable_any condition;

        static bool isPrime(std::uint64_t number) {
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
    };

}

int main() {
    mta::ThreadPool pool;

    // Początkowe dane
    const std::vector<std::uint64_t> numbers = {
        2, 3, 4, 5, 7, 11, 13, 17, 19, 20, 97, 100
    };

    for (const auto number : numbers) {
        pool.submit(number);
    }

    // Oczekiwanie na kolejne dane
    std::uint64_t number;

    while (true) {
        std::cout << "\nEnter number (0 to exit): ";

        if (!(std::cin >> number) || number == 0) {
            break;
        }

        pool.submit(number);
    }

    std::cout << "Shutting down...\n";

    return 0;
}
