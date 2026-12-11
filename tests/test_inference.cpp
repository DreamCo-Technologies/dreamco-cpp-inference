#include "dreamco/inference.hpp"
#include <cassert>
#include <limits>
#include <stdexcept>
int main() {
  const auto output = dreamco::relu({-2.0F, 0.0F, 3.5F});
  assert(output.size() == 3 && output[0] == 0.0F && output[2] == 3.5F);
  assert(dreamco::all_finite(output));
  bool rejected = false;
  try { (void)dreamco::relu({std::numeric_limits<float>::infinity()}); }
  catch (const std::invalid_argument&) { rejected = true; }
  assert(rejected);
}
