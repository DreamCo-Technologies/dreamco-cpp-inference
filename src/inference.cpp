#include "dreamco/inference.hpp"
#include <cmath>
#include <stdexcept>
namespace dreamco {
std::vector<float> relu(const std::vector<float>& input) {
  if (!all_finite(input)) throw std::invalid_argument("inference input must be finite");
  std::vector<float> output; output.reserve(input.size());
  for (float value : input) output.push_back(value > 0.0F ? value : 0.0F);
  return output;
}
bool all_finite(const std::vector<float>& input) noexcept {
  for (float value : input) if (!std::isfinite(value)) return false;
  return true;
}
}
