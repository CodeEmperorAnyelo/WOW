#pragma once

#include <random>
#include <chrono>
#include <thread>

namespace utils {

class RandomDelay {
public:
    RandomDelay();
    
    // Genera un delay aleatorio entre min_ms y max_ms
    void delay(int min_ms, int max_ms);
    
    // Delay con distribución normal (más natural)
    void normalDelay(int mean_ms, int std_dev_ms);
    
    // Delay exponencial (para simular comportamiento humano)
    void exponentialDelay(int lambda_ms);
    
private:
    std::mt19937 generator_;
    std::random_device device_;
};

} // namespace utils

