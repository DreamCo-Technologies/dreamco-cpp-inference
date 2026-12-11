#pragma once
#include <cstddef>
#include <vector>

namespace dreamco {
constexpr std::size_t kMaxTensorElements = 1'000'000;

bool all_finite(const std::vector<float>& input) noexcept;
std::vector<float> relu(const std::vector<float>& input);
std::vector<float> softmax(const std::vector<float>& logits);
std::vector<float> matmul(const std::vector<float>& lhs, std::size_t rows,
                          std::size_t inner, const std::vector<float>& rhs,
                          std::size_t columns);
}
