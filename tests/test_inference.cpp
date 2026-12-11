#include "dreamco/inference.hpp"
#include <cassert>
#include <cmath>
#include <limits>
#include <stdexcept>
#include <vector>

int main() {
    const auto activated = dreamco::relu({-2.0F, 0.0F, 3.5F});
    assert(activated.size() == 3 && activated[0] == 0.0F && activated[2] == 3.5F);

    const auto probabilities = dreamco::softmax({1000.0F, 1001.0F, 999.0F});
    const float total = probabilities[0] + probabilities[1] + probabilities[2];
    assert(std::abs(total - 1.0F) < 1e-5F && probabilities[1] > probabilities[0]);

    const auto product = dreamco::matmul({1, 2, 3, 4}, 2, 2, {5, 6, 7, 8}, 2);
    assert((product == std::vector<float>{19, 22, 43, 50}));

    bool rejected = false;
    try { (void)dreamco::relu({std::numeric_limits<float>::infinity()}); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);

    rejected = false;
    try { (void)dreamco::matmul({1, 2}, 2, 2, {1, 2, 3, 4}, 2); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);

    rejected = false;
    try { (void)dreamco::matmul({1e38F}, 1, 1, {1e38F}, 1); }
    catch (const std::overflow_error&) { rejected = true; }
    assert(rejected);

    rejected = false;
    try { (void)dreamco::softmax({}); }
    catch (const std::invalid_argument&) { rejected = true; }
    assert(rejected);
}
