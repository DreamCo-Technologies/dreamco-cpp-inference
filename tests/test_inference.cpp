#include "dreamco/inference.hpp"
#include <cmath>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

namespace {
void require(bool condition, const char* message) {
    if (!condition) throw std::runtime_error(message);
}
template <typename Exception, typename Callable>
void require_throws(Callable&& callable, const char* message) {
    bool rejected = false;
    try { callable(); }
    catch (const Exception&) { rejected = true; }
    require(rejected, message);
}
}

int main() {
    const auto activated = dreamco::relu({-2.0F, 0.0F, 3.5F});
    require(activated.size() == 3 && activated[0] == 0.0F && activated[2] == 3.5F,
            "ReLU must clamp negative values and preserve positive values");

    const auto probabilities = dreamco::softmax({1000.0F, 1001.0F, 999.0F});
    const float total = probabilities[0] + probabilities[1] + probabilities[2];
    require(std::abs(total - 1.0F) < 1e-5F && probabilities[1] > probabilities[0],
            "softmax must be normalized and numerically stable");

    const auto product = dreamco::matmul({1, 2, 3, 4}, 2, 2, {5, 6, 7, 8}, 2);
    require(product == std::vector<float>{19, 22, 43, 50},
            "matrix multiplication result must match expected output");

    require_throws<std::invalid_argument>(
        [] { (void)dreamco::relu({std::numeric_limits<float>::infinity()}); },
        "ReLU must reject non-finite values");
    require_throws<std::invalid_argument>(
        [] { (void)dreamco::matmul({1, 2}, 2, 2, {1, 2, 3, 4}, 2); },
        "matrix multiplication must reject mismatched storage dimensions");
    require_throws<std::overflow_error>(
        [] { (void)dreamco::matmul({1e38F}, 1, 1, {1e38F}, 1); },
        "matrix multiplication must reject float overflow");
    require_throws<std::invalid_argument>(
        [] { (void)dreamco::softmax({}); },
        "softmax must reject empty input");
    return 0;
}
