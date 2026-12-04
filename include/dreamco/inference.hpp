#pragma once
#include <vector>
namespace dreamco {
std::vector<float> relu(const std::vector<float>& input);
bool all_finite(const std::vector<float>& input) noexcept;
}
