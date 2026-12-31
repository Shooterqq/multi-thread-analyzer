// std
#include <iostream>
#include <vector>
#include <chrono>
#include <syncstream>
#include <cstdint>

// owned
#include "ThreadPool.h"

int main() {
    mta::ThreadPool pool;
    const std::vector<std::uint64_t> numbers = {2, 3, 4, 5, 7, 11, 13, 17, 19, 20, 97, 100};
    for (const auto number : numbers) {
        pool.submit(number);
    }

    std::uint64_t num;
    while (true) {
        std::cout << "Enter number (0 to exit): " << std::endl;
        if (!(std::cin >> num) || num == 0) {
            break;
        }
        pool.submit(num);
    }

    std::cout << "Shutting down" << std::endl;
    return 0;
}
