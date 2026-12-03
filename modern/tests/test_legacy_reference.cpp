#include "legacy_level_set.hpp"
#include "lsm/level_set.hpp"

#include <cmath>
#include <cstdint>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

int g_failures = 0;

void fail(const char* file, int line, const std::string& message) {
  std::cerr << file << ':' << line << ' ' << message << '\n';
  ++g_failures;
}

// Portable generator. The two steps are compared in one process, so the
// sequence only has to be repeatable inside that process.
class Rng {
 public:
  explicit Rng(std::uint32_t seed) : state_(seed) {}

  double uniform(double lo, double hi) {
    state_ = state_ * 1664525u + 1013904223u;
    const double unit = static_cast<double>(state_) / 4294967296.0;
    return lo + (hi - lo) * unit;
  }

 private:
  std::uint32_t state_;
};

void fill_uniform(Rng& rng, std::vector<double>& values, double lo, double hi) {
  for (double& value : values) {
    value = rng.uniform(lo, hi);
  }
}

double max_abs_diff(const std::vector<double>& left, const std::vector<double>& right, int width,
                    int height, bool interior_only) {
  double worst = 0.0;
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      if (interior_only && (x == 0 || y == 0 || x == width - 1 || y == height - 1)) {
        continue;
      }
      const std::size_t index = static_cast<std::size_t>(x + y * width);
      const double delta = std::fabs(left[index] - right[index]);
      if (!(delta <= worst)) {
        worst = delta;
      }
    }
  }
  return worst;
}

void check_max_diff(const char* label, const std::vector<double>& modern,
                    const std::vector<double>& legacy, int width, int height, bool interior_only,
                    bool expect_equal) {
  const double worst = max_abs_diff(modern, legacy, width, height, interior_only);
  const bool ok = expect_equal ? worst == 0.0 : worst > 0.0;
  if (!ok) {
    std::ostringstream message;
    message << label << " max abs diff " << worst << " on " << width << "x" << height
            << (interior_only ? " interior" : " full grid");
    fail(__FILE__, __LINE__, message.str());
  }
}

void test_central_matches_bit_for_bit(Rng& rng) {
  const int widths[] = {5, 12};
  const int heights[] = {6, 9};
  for (int grid = 0; grid < 2; ++grid) {
    const int width = widths[grid];
    const int height = heights[grid];
    const int count = width * height;
    std::vector<double> phi(static_cast<std::size_t>(count));
    std::vector<double> edge(static_cast<std::size_t>(count));
    fill_uniform(rng, phi, -6.0, 6.0);
    fill_uniform(rng, edge, 0.0, 1.0);

    std::vector<double> modern = phi;
    std::vector<double> legacy = phi;
    constexpr double mu = 0.04;
    constexpr double lambda = 5.0;
    constexpr double nu = 1.0;
    constexpr double tau = 5.0;
    for (int step = 0; step < 3; ++step) {
      lsm::level_set_step(mu, lambda, nu, tau, modern.data(), edge.data(), width, height);
      LevelSetMethod_CenDiffer(mu, lambda, nu, tau, legacy.data(), edge.data(), width, height, 0);
    }
    check_max_diff("central", modern, legacy, width, height, false, true);
  }
}

void test_improved_matches_when_y_derivative_is_x(Rng& rng) {
  const int width = 11;
  const int height = 8;
  const int count = width * height;
  std::vector<double> phi(static_cast<std::size_t>(count));
  std::vector<double> edge(static_cast<std::size_t>(count));
  std::vector<double> edge_dx(static_cast<std::size_t>(count));
  std::vector<double> edge_dy(static_cast<std::size_t>(count));
  std::vector<double> prior(static_cast<std::size_t>(count));
  std::vector<double> prior_dx(static_cast<std::size_t>(count));
  std::vector<double> prior_dy(static_cast<std::size_t>(count));
  fill_uniform(rng, phi, -6.0, 6.0);
  fill_uniform(rng, edge, 0.05, 1.0);
  fill_uniform(rng, edge_dx, -0.4, 0.4);
  fill_uniform(rng, edge_dy, -0.4, 0.4);
  fill_uniform(rng, prior, -4.0, 4.0);
  fill_uniform(rng, prior_dx, -1.0, 1.0);
  fill_uniform(rng, prior_dy, -1.0, 1.0);

  std::vector<double> modern = phi;
  std::vector<double> legacy = phi;
  constexpr double mu = 0.04;
  constexpr double lambda = 5.0;
  constexpr double nu = 0.5;
  constexpr double tau = 5.0;
  constexpr double beta = 0.5;
  for (int step = 0; step < 3; ++step) {
    // The 2011 line is `spdy = SPdx[i]`. Passing the x derivative as the y
    // derivative makes the corrected step reproduce that bug.
    lsm::improved_level_set_step(mu, lambda, nu, tau, beta, modern.data(), edge.data(),
                                 edge_dx.data(), edge_dy.data(), prior.data(), prior_dx.data(),
                                 prior_dx.data(), width, height);
    ImprovedLevelSetMethod_Singled(mu, lambda, nu, tau, legacy.data(), edge.data(), edge_dx.data(),
                                   edge_dy.data(), beta, prior.data(), prior_dx.data(),
                                   prior_dx.data(), width, height);
  }
  // Interior only. The copy clears the divergence border the 2011 function
  // left uninitialized; that clear keeps this 3-step interior defined.
  check_max_diff("improved with SPdx as y derivative", modern, legacy, width, height, true, true);
}

void test_improved_corrected_y_derivative_differs() {
  constexpr int width = 9;
  constexpr int height = 9;
  constexpr int count = width * height;
  std::vector<double> phi(static_cast<std::size_t>(count), 1.0);
  std::vector<double> edge(static_cast<std::size_t>(count), 0.4);
  std::vector<double> edge_dx(static_cast<std::size_t>(count), 0.05);
  std::vector<double> edge_dy(static_cast<std::size_t>(count), -0.08);
  std::vector<double> prior(static_cast<std::size_t>(count), 2.0);
  std::vector<double> prior_dx(static_cast<std::size_t>(count), 0.25);
  std::vector<double> prior_dy(static_cast<std::size_t>(count), -0.75);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      phi[static_cast<std::size_t>(x + y * width)] = 0.3 * x + 1.7 * y - 4.0;
    }
  }

  std::vector<double> modern = phi;
  std::vector<double> legacy = phi;
  constexpr double mu = 0.04;
  constexpr double lambda = 5.0;
  constexpr double nu = 0.5;
  constexpr double tau = 5.0;
  constexpr double beta = 0.5;
  lsm::improved_level_set_step(mu, lambda, nu, tau, beta, modern.data(), edge.data(),
                               edge_dx.data(), edge_dy.data(), prior.data(), prior_dx.data(),
                               prior_dy.data(), width, height);
  // The reference ignores SPdy and reads SPdx, so this call still applies the bug.
  ImprovedLevelSetMethod_Singled(mu, lambda, nu, tau, legacy.data(), edge.data(), edge_dx.data(),
                                 edge_dy.data(), beta, prior.data(), prior_dx.data(),
                                 prior_dy.data(), width, height);
  check_max_diff("improved corrected y derivative", modern, legacy, width, height, true, false);
}

}  // namespace

int main() {
  Rng rng(2011);
  test_central_matches_bit_for_bit(rng);
  test_improved_matches_when_y_derivative_is_x(rng);
  test_improved_corrected_y_derivative_differs();
  if (g_failures != 0) {
    std::cerr << g_failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "ok\n";
  return 0;
}
