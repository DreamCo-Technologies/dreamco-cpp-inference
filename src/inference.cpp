#include "dreamco/inference.hpp"
#include <algorithm>
#include <cmath>
#include <limits>
#include <stdexcept>

namespace dreamco {
namespace {
void validate_vector(const std::vector<float>& values, const char* label) {
    if (values.size() > kMaxTensorElements) throw std::length_error(label);
    if (!all_finite(values)) throw std::invalid_argument(label);
}
std::size_t checked_product(std::size_t a, std::size_t b) {
    if (a == 0 || b == 0 || a > kMaxTensorElements / b) {
        throw std::length_error("tensor dimensions exceed limit");
    }
    return a * b;
}
}

bool all_finite(const std::vector<float>& input) noexcept {
    for (float value : input) if (!std::isfinite(value)) return false;
    return true;
}

std::vector<float> relu(const std::vector<float>& input) {
    validate_vector(input, "ReLU input must be finite and within the element limit");
    std::vector<float> output;
    output.reserve(input.size());
    for (float value : input) output.push_back(value > 0.0F ? value : 0.0F);
    return output;
}

std::vector<float> softmax(const std::vector<float>& logits) {
    validate_vector(logits, "softmax input must be finite and within the element limit");
    if (logits.empty()) throw std::invalid_argument("softmax input must not be empty");
    const float maximum = *std::max_element(logits.begin(), logits.end());
    std::vector<double> exponentials;
    exponentials.reserve(logits.size());
    double total = 0.0;
    for (float value : logits) {
        const double exponent = std::exp(static_cast<double>(value - maximum));
        exponentials.push_back(exponent);
        total += exponent;
    }
    if (!std::isfinite(total) || total <= 0.0) {
        throw std::overflow_error("softmax normalization failed");
    }
    std::vector<float> output;
    output.reserve(logits.size());
    for (double value : exponentials) output.push_back(static_cast<float>(value / total));
    return output;
}

std::vector<float> matmul(const std::vector<float>& lhs, std::size_t rows,
                          std::size_t inner, const std::vector<float>& rhs,
                          std::size_t columns) {
    const auto lhs_size = checked_product(rows, inner);
    const auto rhs_size = checked_product(inner, columns);
    const auto output_size = checked_product(rows, columns);
    if (lhs.size() != lhs_size || rhs.size() != rhs_size) {
        throw std::invalid_argument("matrix storage does not match declared dimensions");
    }
    validate_vector(lhs, "left matrix must contain finite values");
    validate_vector(rhs, "right matrix must contain finite values");
    std::vector<float> output(output_size, 0.0F);
    for (std::size_t row = 0; row < rows; ++row) {
        for (std::size_t column = 0; column < columns; ++column) {
            double sum = 0.0;
            for (std::size_t k = 0; k < inner; ++k) {
                sum += static_cast<double>(lhs[row * inner + k]) *
                       static_cast<double>(rhs[k * columns + column]);
            }
            if (!std::isfinite(sum) || std::abs(sum) > std::numeric_limits<float>::max()) {
                throw std::overflow_error("matrix product exceeds float range");
            }
            output[row * columns + column] = static_cast<float>(sum);
        }
    }
    return output;
}
}
