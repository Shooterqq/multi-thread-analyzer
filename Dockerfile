FROM gcc:14-bookworm

RUN apt-get update && apt-get install -y \
    cmake \
    pkg-config \
    libpcap-dev \
    libpqxx-dev \
    libgtest-dev \
    && rm -rf /var/lib/apt/lists/*

WORKDIR /app

COPY . .

# Debug
RUN cmake -S . -B build/debug -DCMAKE_BUILD_TYPE=Debug
RUN cmake --build build/debug -j$(nproc)

# Release
RUN cmake -S . -B build/release -DCMAKE_BUILD_TYPE=Release
RUN cmake --build build/release -j$(nproc)

CMD ["./build/debug/multi_thread_analyzer"]