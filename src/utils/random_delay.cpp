#include "utils/random_delay.h"
#include <cmath>

namespace utils {

RandomDelay::RandomDelay() : generator_(device_()) {
}

void RandomDelay::delay(int min_ms, int max_ms) {
    if (min_ms >= max_ms) {
        std::this_thread::sleep_for(std::chrono::milliseconds(min_ms));
        return;
    }
    
    std::uniform_int_distribution<int> distribution(min_ms, max_ms);
    int delay_time = distribution(generator_);
    std::this_thread::sleep_for(std::chrono::milliseconds(delay_time));
}

void RandomDelay::normalDelay(int mean_ms, int std_dev_ms) {
    std::normal_distribution<float> distribution(mean_ms, std_dev_ms);
    int delay_time = static_cast<int>(distribution(generator_));
    
    // Asegurar que el delay no sea negativo
    if (delay_time < 0) {
        delay_time = 0;
    }
    
    std::this_thread::sleep_for(std::chrono::milliseconds(delay_time));
}

void RandomDelay::exponentialDelay(int lambda_ms) {
    std::exponential_distribution<float> distribution(1.0f / lambda_ms);
    int delay_time = static_cast<int>(distribution(generator_) * lambda_ms);
    std::this_thread::sleep_for(std::chrono::milliseconds(delay_time));
}

} // namespace utils

