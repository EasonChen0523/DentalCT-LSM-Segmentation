#include "lsm/level_set.hpp"
#include "lsm/pgm.hpp"

#include <algorithm>
#include <chrono>
#include <cmath>
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <vector>

#if !defined(_WIN32)
#include <sys/wait.h>
#endif

namespace {

int g_failures = 0;

void fail(const char* file, int line, const std::string& message) {
  std::cerr << file << ':' << line << ' ' << message << '\n';
  ++g_failures;
}

void check(bool condition, const char* file, int line, const char* expression) {
  if (!condition) {
    fail(file, line, std::string("check failed: ") + expression);
  }
}

void check_near(double actual, double expected, double tolerance, const char* file, int line,
                const char* expression) {
  if (!(std::isfinite(actual) && std::fabs(actual - expected) <= tolerance)) {
    std::ostringstream message;
    message << expression << " = " << actual << " expected " << expected << " +/- " << tolerance;
    fail(file, line, message.str());
  }
}

#define CHECK(expression) check(static_cast<bool>(expression), __FILE__, __LINE__, #expression)
#define CHECK_NEAR(actual, expected, tolerance) \
  check_near((actual), (expected), (tolerance), __FILE__, __LINE__, #actual)

int count_negative(const std::vector<double>& phi) {
  int count = 0;
  for (double value : phi) {
    if (value < 0.0) {
      ++count;
    }
  }
  return count;
}

double mean_radius(const std::vector<lsm::Point2>& points, double cx, double cy) {
  double sum = 0.0;
  for (const lsm::Point2& point : points) {
    sum += std::hypot(point.x - cx, point.y - cy);
  }
  return sum / static_cast<double>(points.size());
}

lsm::Image make_disk(int width, int height, double cx, double cy, double radius, double ramp,
                     std::uint16_t inside, std::uint16_t outside) {
  lsm::Image image;
  image.width = width;
  image.height = height;
  image.pixels.resize(static_cast<std::size_t>(width * height));
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const double distance = std::hypot(static_cast<double>(x) - cx, static_cast<double>(y) - cy);
      double weight = (distance - (radius - ramp)) / (2.0 * ramp);
      weight = std::min(1.0, std::max(0.0, weight));
      const double value = static_cast<double>(inside) +
                           (static_cast<double>(outside) - static_cast<double>(inside)) * weight;
      image.pixels[static_cast<std::size_t>(x + y * width)] =
          static_cast<std::uint16_t>(std::lround(value));
    }
  }
  return image;
}

lsm::Image make_ellipse(int width, int height, double cx, double cy, double rx, double ry,
                        double ramp, std::uint16_t inside, std::uint16_t outside) {
  lsm::Image image;
  image.width = width;
  image.height = height;
  image.pixels.resize(static_cast<std::size_t>(width * height));
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const double nx = (static_cast<double>(x) - cx) / rx;
      const double ny = (static_cast<double>(y) - cy) / ry;
      const double normalized = std::hypot(nx, ny);
      double weight = (normalized - (1.0 - ramp)) / (2.0 * ramp);
      weight = std::min(1.0, std::max(0.0, weight));
      const double value = static_cast<double>(inside) +
                           (static_cast<double>(outside) - static_cast<double>(inside)) * weight;
      image.pixels[static_cast<std::size_t>(x + y * width)] =
          static_cast<std::uint16_t>(std::lround(value));
    }
  }
  return image;
}

std::vector<lsm::Point2> sample_ellipse(double cx, double cy, double rx, double ry, int samples) {
  std::vector<lsm::Point2> points;
  points.reserve(static_cast<std::size_t>(samples));
  const double turn = 2.0 * std::acos(-1.0) / static_cast<double>(samples);
  for (int i = 0; i < samples; ++i) {
    const double angle = turn * static_cast<double>(i);
    points.push_back(lsm::Point2{cx + rx * std::cos(angle), cy + ry * std::sin(angle)});
  }
  return points;
}

void test_delta_and_heaviside() {
  CHECK_NEAR(lsm::delta(0.0, 1.5), 2.0 / 3.0, 1e-12);
  CHECK_NEAR(lsm::delta(0.4, 1.5), lsm::delta(-0.4, 1.5), 1e-15);
  CHECK(lsm::delta(1.5000001, 1.5) == 0.0);
  CHECK(lsm::delta(-4.0, 1.5) == 0.0);
  const double at_epsilon = (1.0 + std::cos(lsm::k_legacy_pi)) / 3.0;
  CHECK_NEAR(lsm::delta(1.5, 1.5), at_epsilon, 1e-15);

  CHECK_NEAR(lsm::heaviside(0.0, 1.5), 0.5, 1e-15);
  CHECK(lsm::heaviside(10.0, 1.5) == 1.0);
  CHECK(lsm::heaviside(-10.0, 1.5) == 0.0);
  // The 2011 constant 3.1415926 is not pi, so the smooth piece is a few ulps off 0 and 1.
  CHECK_NEAR(lsm::heaviside(1.5, 1.5), 1.0, 1e-6);
  CHECK_NEAR(lsm::heaviside(-1.5, 1.5), 0.0, 1e-6);
  CHECK_NEAR(lsm::heaviside(0.75, 1.5), 0.909154945806786, 1e-12);

  CHECK_NEAR(lsm::g_function(0.0), 1.0, 1e-15);
  CHECK_NEAR(lsm::g_function(3.0), 1.0 / 10.0, 1e-15);
}

void test_gradient_and_edge() {
  constexpr int width = 8;
  constexpr int height = 6;
  std::vector<std::uint16_t> image(width * height, 0);
  for (int y = 0; y < height; ++y) {
    for (int x = 4; x < width; ++x) {
      image[static_cast<std::size_t>(x + y * width)] = 100;
    }
  }
  std::vector<double> gradient(image.size(), -1.0);
  lsm::image_gradient_magnitude(image.data(), gradient.data(), width, height);

  CHECK_NEAR(gradient[2 + 2 * width], 0.0, 1e-12);
  CHECK_NEAR(gradient[3 + 2 * width], 50.0, 1e-12);
  CHECK_NEAR(gradient[4 + 2 * width], 50.0, 1e-12);
  CHECK_NEAR(gradient[0], 0.0, 1e-12);

  std::vector<double> edge(image.size(), 0.0);
  lsm::edge_indicator(gradient.data(), edge.data(), width, height);
  CHECK_NEAR(edge[2 + 2 * width], 1.0, 1e-12);
  CHECK_NEAR(edge[3 + 2 * width], 1.0 / (1.0 + 50.0 * 50.0), 1e-12);
}

void test_initialize_closed_seed() {
  const auto circle = lsm::sample_circle(32.0, 32.0, 12.0);
  std::vector<double> phi;
  std::string error;
  CHECK(lsm::initialize_phi(circle, 64, 64, 6.0, phi, error));
  CHECK(error.empty());
  CHECK(phi[32 + 32 * 64] < 0.0);
  CHECK(phi[0] > 0.0);
  const int interior = count_negative(phi);
  CHECK(interior > 350);
  CHECK(interior < 560);
  int boundary = 0;
  int exterior = 0;
  for (double value : phi) {
    if (value == 0.0) {
      ++boundary;
    } else if (value > 0.0) {
      ++exterior;
      CHECK_NEAR(value, 6.0, 1e-12);
    } else {
      CHECK_NEAR(value, -6.0, 1e-12);
    }
  }
  CHECK(boundary > 40);
  CHECK(exterior > interior);

  const std::vector<lsm::Point2> diamond = {{32, 14}, {50, 32}, {32, 50}, {14, 32}};
  CHECK(lsm::initialize_phi(diamond, 64, 64, 6.0, phi, error));
  CHECK(phi[32 + 32 * 64] < 0.0);
  CHECK(phi[1] > 0.0);

  const std::vector<lsm::Point2> open_line = {{5, 5}, {20, 5}, {30, 6}};
  CHECK(!lsm::initialize_phi(open_line, 40, 40, 6.0, phi, error));
  CHECK(!error.empty());

  CHECK(!lsm::initialize_phi({{1, 1}, {2, 2}}, 20, 20, 6.0, phi, error));
  CHECK(!lsm::initialize_phi({{100, 100}, {120, 100}, {110, 120}}, 40, 40, 6.0, phi, error));
}

void test_zero_crossing_interpolation() {
  constexpr int width = 4;
  constexpr int height = 3;
  // Positive on the left of the vertical cut, negative on the right.
  // Between column 1 (phi = 2) and column 2 (phi = -2) the zero is at x = 1.5.
  const double phi[] = {
      2, 2, -2, -2, 2, 2, -2, -2, 2, 2, -2, -2,
  };
  const std::vector<lsm::Point2> crossings = lsm::zero_level_crossings(phi, width, height);
  CHECK(crossings.size() == 3);
  for (const lsm::Point2& point : crossings) {
    CHECK_NEAR(point.x, 1.5, 1e-12);
    CHECK(point.y == 0.0 || point.y == 1.0 || point.y == 2.0);
  }
}

void test_step_matches_reference() {
  constexpr int width = 7;
  constexpr int height = 7;
  std::vector<double> phi(width * height, 6.0);
  for (int y = 2; y <= 4; ++y) {
    for (int x = 2; x <= 4; ++x) {
      phi[static_cast<std::size_t>(x + y * width)] = -6.0;
    }
  }
  const std::vector<double> edge(width * height, 0.25);

  // Two iterations of the practical step, evaluated independently of this
  // translation. An edge weight other than 1 moves the pixels where |phi| has
  // fallen inside the delta support, so this locks the edge term as well as
  // the curvature terms.
  const double expected[49] = {
      6, 6, 6, 6, 6, 6, 6,
      6, 5.04, 3.56, 2.59171572875, 3.56, 5.04, 6,
      6, 3.56, -0.514402704919, -2.12970562748, -0.514402704919, 3.56, 6,
      6, 2.59171572875, -2.12970562748, -4.75313708499, -2.12970562748, 2.59171572875, 6,
      6, 3.56, -0.514402704919, -2.12970562748, -0.514402704919, 3.56, 6,
      6, 5.04, 3.56, 2.59171572875, 3.56, 5.04, 6,
      6, 6, 6, 6, 6, 6, 6,
  };

  lsm::level_set_step(0.04, 5.0, 1.0, 5.0, phi.data(), edge.data(), width, height);
  lsm::level_set_step(0.04, 5.0, 1.0, 5.0, phi.data(), edge.data(), width, height);
  for (int index = 0; index < 49; ++index) {
    CHECK_NEAR(phi[static_cast<std::size_t>(index)], expected[index], 1e-9);
  }
}

void test_segment_disk_and_ellipse() {
  constexpr int width = 128;
  constexpr int height = 128;
  constexpr double cx = 64.0;
  constexpr double cy = 66.0;
  // The menu handler runs 30 steps. A seed about four pixels outside this disk
  // reaches the edge band in that budget; a much larger seed does not.
  constexpr double object_radius = 18.0;
  constexpr double seed_radius = 22.0;

  const lsm::Image disk =
      make_disk(width, height, cx, cy, object_radius, 2.0, 5000, 200);
  const lsm::Image flat = [&] {
    lsm::Image image;
    image.width = width;
    image.height = height;
    image.pixels.assign(static_cast<std::size_t>(width * height), 400);
    return image;
  }();
  const std::vector<lsm::Point2> seed = lsm::sample_circle(cx, cy, seed_radius);

  lsm::Parameters params;
  params.iterations = 30;
  params.roi_margin = 10;

  std::vector<double> initial;
  std::string error;
  CHECK(lsm::initialize_phi(seed, width, height, params.rho, initial, error));
  const int initial_interior = count_negative(initial);

  lsm::SegmentOutput disk_out;
  CHECK(lsm::segment(disk, seed, params, disk_out, error));
  CHECK(disk_out.crossings.size() > 40);
  for (const lsm::Point2& point : disk_out.crossings) {
    CHECK(std::isfinite(point.x));
    CHECK(std::isfinite(point.y));
  }
  if (disk_out.crossings.empty()) {
    return;
  }
  const double disk_radius = mean_radius(disk_out.crossings, cx, cy);
  if (!(disk_radius > 16.0 && disk_radius < 21.0)) {
    std::ostringstream message;
    message << "disk mean radius " << disk_radius << " interior " << disk_out.interior_count
            << " points " << disk_out.crossings.size() << " initial interior " << initial_interior;
    fail(__FILE__, __LINE__, message.str());
  }
  CHECK(std::fabs(disk_radius - object_radius) + 1.0 < std::fabs(seed_radius - object_radius));
  const double object_area = std::acos(-1.0) * object_radius * object_radius;
  CHECK(disk_out.interior_count > static_cast<int>(object_area * 0.7));
  CHECK(disk_out.interior_count < static_cast<int>(object_area * 1.35));
  CHECK(disk_out.interior_count < initial_interior);

  lsm::SegmentOutput flat_out;
  CHECK(lsm::segment(flat, seed, params, flat_out, error));
  CHECK(flat_out.crossings.size() > 20);
  if (!flat_out.crossings.empty()) {
    const double flat_radius = mean_radius(flat_out.crossings, cx, cy);
    // Same seed and the same 30 steps, with no edge to stop the balloon.
    CHECK(flat_radius + 1.5 < disk_radius);
  }
  CHECK(flat_out.interior_count < disk_out.interior_count);

  constexpr double rx = 22.0;
  constexpr double ry = 13.0;
  const lsm::Image ellipse = make_ellipse(width, height, cx, cy, rx, ry, 0.12, 4500, 150);
  const std::vector<lsm::Point2> ellipse_seed = sample_ellipse(cx, cy, rx * 1.45, ry * 1.45, 96);
  lsm::SegmentOutput ellipse_out;
  CHECK(lsm::segment(ellipse, ellipse_seed, params, ellipse_out, error));
  CHECK(ellipse_out.crossings.size() > 40);
  if (ellipse_out.crossings.empty()) {
    return;
  }
  double shape = 0.0;
  for (const lsm::Point2& point : ellipse_out.crossings) {
    const double nx = (point.x - cx) / rx;
    const double ny = (point.y - cy) / ry;
    shape += std::hypot(nx, ny);
  }
  shape /= static_cast<double>(ellipse_out.crossings.size());
  if (!(shape > 0.75 && shape < 1.25)) {
    std::ostringstream message;
    message << "ellipse normalized radius " << shape << " points " << ellipse_out.crossings.size();
    fail(__FILE__, __LINE__, message.str());
  }
}

void test_default_nu_follows_method() {
  lsm::Parameters central;
  CHECK(lsm::default_nu(lsm::Method::central) == lsm::k_practical_nu);
  CHECK(lsm::effective_nu(central) == lsm::k_practical_nu);
  lsm::Parameters improved;
  improved.method = lsm::Method::improved;
  CHECK(lsm::default_nu(lsm::Method::improved) == lsm::k_improved_nu);
  CHECK(lsm::effective_nu(improved) == lsm::k_improved_nu);
  improved.nu = 1.0;
  CHECK(lsm::effective_nu(improved) == 1.0);

  // Flat image: a larger balloon weight shrinks the interior further.
  // Leaving nu unset must follow the method, and an explicit nu = 1 on the
  // improved method must still be honored.
  constexpr int width = 64;
  constexpr int height = 64;
  const lsm::Image flat = make_disk(width, height, 32.0, 32.0, 12.0, 1.0, 40, 40);
  const std::vector<lsm::Point2> seed = lsm::sample_circle(32.0, 32.0, 18.0, 48);
  const std::vector<double> prior(static_cast<std::size_t>(width * height), 0.0);
  std::string error;

  lsm::Parameters unset;
  unset.method = lsm::Method::improved;
  unset.iterations = 12;
  lsm::Parameters half = unset;
  half.nu = lsm::k_improved_nu;
  lsm::Parameters one = unset;
  one.nu = lsm::k_practical_nu;

  lsm::SegmentOutput unset_out;
  lsm::SegmentOutput half_out;
  lsm::SegmentOutput one_out;
  CHECK(lsm::segment(flat, seed, unset, unset_out, error, &prior));
  CHECK(lsm::segment(flat, seed, half, half_out, error, &prior));
  CHECK(lsm::segment(flat, seed, one, one_out, error, &prior));
  CHECK(unset_out.interior_count == half_out.interior_count);
  CHECK(unset_out.crossings.size() == half_out.crossings.size());
  CHECK(one_out.interior_count < half_out.interior_count);

  lsm::Parameters central_run;
  central_run.iterations = 12;
  lsm::SegmentOutput central_out;
  lsm::SegmentOutput central_explicit;
  lsm::Parameters central_nu = central_run;
  central_nu.nu = lsm::k_practical_nu;
  CHECK(lsm::segment(flat, seed, central_run, central_out, error));
  CHECK(lsm::segment(flat, seed, central_nu, central_explicit, error));
  CHECK(central_out.crossings.size() > 0);
  CHECK(central_out.interior_count == central_explicit.interior_count);
  CHECK(central_out.crossings.size() == central_explicit.crossings.size());
}

void test_pgm_io() {
  std::string error;
  {
    std::istringstream in("P2\n# comment\n3 2\n15\n1 2 3\n0 10 4\n");
    lsm::Image image;
    CHECK(lsm::read_pgm(in, image, error));
    CHECK(image.width == 3);
    CHECK(image.height == 2);
    CHECK(image.pixels.size() == 6);
    CHECK(image.pixels[0] == 1);
    CHECK(image.pixels[3] == 0);
    CHECK(image.pixels[4] == 10);
  }
  {
    std::istringstream in("P3\n1 1\n1\n1\n");
    lsm::Image image;
    CHECK(!lsm::read_pgm(in, image, error));
  }
  {
    lsm::Image image;
    image.width = 2;
    image.height = 2;
    // Value 10 is a newline byte. The reader must not treat it as header whitespace.
    image.pixels = {0, 10, 4000, 65535};
    std::stringstream buffer;
    CHECK(lsm::write_pgm(buffer, image, error));
    lsm::Image loaded;
    CHECK(lsm::read_pgm(buffer, loaded, error));
    CHECK(loaded.width == 2);
    CHECK(loaded.height == 2);
    CHECK(loaded.pixels == image.pixels);
  }
  {
    // Header fields may be separated by CRLF. The single whitespace after
    // maxval is LF, and the next two bytes are the 16-bit sample.
    const std::string bytes = std::string("P5\r\n1 1\r\n1000\n") + std::string("\x03\xe8", 2);
    std::istringstream in(bytes);
    lsm::Image image;
    CHECK(lsm::read_pgm(in, image, error));
    CHECK(image.pixels.size() == 1);
    CHECK(image.pixels[0] == 1000);
  }
  {
    // Exactly one whitespace byte follows maxval. Here it is CR, and the
    // first pixel is LF (0x0A). Consuming CR LF as one separator drops that
    // pixel and reports that the raster ended early.
    const std::string bytes = std::string("P5\r\n2 1\r\n255\r") + std::string("\n\x2a", 2);
    std::istringstream in(bytes);
    lsm::Image image;
    if (!lsm::read_pgm(in, image, error)) {
      fail(__FILE__, __LINE__, error.empty() ? "P5 CR separator was rejected" : error);
    } else {
      CHECK(image.width == 2);
      CHECK(image.height == 1);
      CHECK(image.pixels.size() == 2);
      if (image.pixels.size() == 2) {
        CHECK(image.pixels[0] == 0x0a);
        CHECK(image.pixels[1] == 0x2a);
      }
    }
  }
  {
    // Same rule for a 16-bit sample: the byte after the one separator is data.
    // maxval must cover 0x0A10, or the leading 0x0A is rejected as too large.
    const std::string bytes = std::string("P5\n1 1\n65535\r") + std::string("\n\x10", 2);
    std::istringstream in(bytes);
    lsm::Image image;
    if (!lsm::read_pgm(in, image, error)) {
      fail(__FILE__, __LINE__, error.empty() ? "P5 16-bit CR separator was rejected" : error);
    } else {
      CHECK(image.pixels.size() == 1);
      if (!image.pixels.empty()) {
        CHECK(image.pixels[0] == 0x0a10);
      }
    }
  }
}

std::string quote_arg(const std::string& text) {
  std::string quoted = "\"";
  for (char character : text) {
    if (character == '"') {
      quoted += "\\\"";
    } else {
      quoted += character;
    }
  }
  quoted.push_back('"');
  return quoted;
}

int exit_code_of(int status) {
#if defined(_WIN32)
  return status;
#else
  if (status == -1 || !WIFEXITED(status)) {
    return status == 0 ? 0 : -1;
  }
  return WEXITSTATUS(status);
#endif
}

int run_command(const std::vector<std::string>& args) {
  std::string command;
  for (std::size_t i = 0; i < args.size(); ++i) {
    if (i != 0) {
      command.push_back(' ');
    }
    command += quote_arg(args[i]);
  }
#if defined(_WIN32)
  // system() uses cmd.exe. With /S, cmd strips only the quotes wrapped around
  // the whole line, and leaves quotes around individual arguments.
  command = "cmd /s /c \"" + command + "\"";
#endif
  return exit_code_of(std::system(command.c_str()));
}

void test_central_differences() {
  constexpr int width = 6;
  constexpr int height = 5;
  std::vector<double> field(static_cast<std::size_t>(width * height), 0.0);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      field[static_cast<std::size_t>(x + y * width)] = 3.0 * x + 4.0 * y;
    }
  }
  std::vector<double> dx(field.size(), -1.0);
  std::vector<double> dy(field.size(), -1.0);
  lsm::shape_prior_partial_x(field.data(), dx.data(), width, height);
  lsm::edge_indicator_dy(field.data(), dy.data(), width, height);
  CHECK_NEAR(dx[0], 0.0, 1e-15);
  CHECK_NEAR(dy[width - 1], 0.0, 1e-15);
  CHECK_NEAR(dx[2 + 2 * width], 3.0, 1e-15);
  CHECK_NEAR(dy[2 + 2 * width], 4.0, 1e-15);
  // A field with no y slope has a zero y derivative. This is the partial the
  // original improved step failed to read.
  std::vector<double> ramp(field.size(), 0.0);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      ramp[static_cast<std::size_t>(x + y * width)] = 0.5 * x;
    }
  }
  lsm::shape_prior_partial_y(ramp.data(), dy.data(), width, height);
  lsm::shape_prior_partial_x(ramp.data(), dx.data(), width, height);
  CHECK_NEAR(dy[2 + 2 * width], 0.0, 1e-15);
  CHECK_NEAR(dx[2 + 2 * width], 0.5, 1e-15);
}

void test_improved_step_matches_reference() {
  constexpr int width = 7;
  constexpr int height = 7;
  std::vector<double> phi(static_cast<std::size_t>(width * height), 6.0);
  std::vector<double> edge(phi.size(), 0.0);
  std::vector<double> prior(phi.size(), 0.0);
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const int index = x + y * width;
      if (x >= 2 && x <= 4 && y >= 2 && y <= 4) {
        phi[static_cast<std::size_t>(index)] = -6.0;
      }
      edge[static_cast<std::size_t>(index)] = 0.2 + 0.05 * x + 0.03 * y;
      prior[static_cast<std::size_t>(index)] = 0.5 * (x - 3) - 0.25 * (y - 3);
    }
  }
  std::vector<double> edge_dx(phi.size(), 0.0);
  std::vector<double> edge_dy(phi.size(), 0.0);
  std::vector<double> prior_dx(phi.size(), 0.0);
  std::vector<double> prior_dy(phi.size(), 0.0);
  lsm::edge_indicator_dx(edge.data(), edge_dx.data(), width, height);
  lsm::edge_indicator_dy(edge.data(), edge_dy.data(), width, height);
  lsm::shape_prior_partial_x(prior.data(), prior_dx.data(), width, height);
  lsm::shape_prior_partial_y(prior.data(), prior_dy.data(), width, height);
  CHECK_NEAR(edge_dx[3 + 3 * width], 0.05, 1e-12);
  CHECK_NEAR(edge_dy[3 + 3 * width], 0.03, 1e-12);
  CHECK_NEAR(prior_dx[3 + 3 * width], 0.5, 1e-12);
  CHECK_NEAR(prior_dy[3 + 3 * width], -0.25, 1e-12);

  // Two iterations of ImprovedLevelSetMethod_Singled, evaluated independently
  // of this translation. The scheme uses the y partials (the original source
  // copied the x partial into the y term, and the bitmap loader filled both
  // edge derivatives with the x difference) and a cleared divergence border.
  // The divergence loop starts one pixel in, as that function is written.
  // Weights are the OnSnakeImprovedlevelset values, including beta = 0.5.
  const double expected[49] = {
      6, 6, 6, 6, 6, 6, 6,
      6, 5.1276452872833467, 3.5941421356237311, 2.6806389839641147, 3.5941421356237311,
      5.1276452872833467, 6,
      6, 3.5941421356237311, -0.46693218887414512, -2.1097056274847712, -0.32698709963523354,
      3.5941421356237311, 6,
      6, 2.6806389839641147, -2.1097056274847712, -4.7531370849898469, -2.1097056274847712,
      2.6806389839641147, 6,
      6, 3.5941421356237311, -0.3398220750498957, -2.1097056274847712, -0.41559228721549701,
      3.5941421356237311, 6,
      6, 5.1276452872833467, 3.5941421356237311, 2.6806389839641147, 3.5941421356237311,
      5.1276452872833476, 6,
      6, 6, 6, 6, 6, 6, 6,
  };

  lsm::improved_level_set_step(0.04, 5.0, lsm::k_improved_nu, 5.0, lsm::k_improved_beta, phi.data(),
                               edge.data(), edge_dx.data(), edge_dy.data(), prior.data(),
                               prior_dx.data(), prior_dy.data(), width, height);
  lsm::improved_level_set_step(0.04, 5.0, lsm::k_improved_nu, 5.0, lsm::k_improved_beta, phi.data(),
                               edge.data(), edge_dx.data(), edge_dy.data(), prior.data(),
                               prior_dx.data(), prior_dy.data(), width, height);
  for (int index = 0; index < 49; ++index) {
    CHECK_NEAR(phi[static_cast<std::size_t>(index)], expected[index], 1e-9);
  }
}

lsm::Parameters improved_parameters() {
  lsm::Parameters params;
  params.method = lsm::Method::improved;
  params.nu = lsm::k_improved_nu;
  params.beta = lsm::k_improved_beta;
  params.iterations = 30;
  params.roi_margin = 10;
  return params;
}

struct Taper {
  double cx = 0;
  double y_apex = 0;
  double y_crown = 0;
  double r_apex = 0;
  double r_crown = 0;
};

double taper_half_width(const Taper& taper, double y) {
  const double span = taper.y_crown - taper.y_apex;
  const double t = (y - taper.y_apex) / span;
  return taper.r_apex + t * (taper.r_crown - taper.r_apex);
}

// Horizontal gap to the shaft. On the middle of the shaft the boundary is
// vertical, so this is the distance to the silhouette.
bool mean_shaft_gap(const std::vector<lsm::Point2>& points, const Taper& taper, double& gap,
                    int& count) {
  const double y0 = taper.y_apex + 0.25 * (taper.y_crown - taper.y_apex);
  const double y1 = taper.y_crown - 0.25 * (taper.y_crown - taper.y_apex);
  double sum = 0.0;
  count = 0;
  for (const lsm::Point2& point : points) {
    if (point.y < y0 || point.y > y1) {
      continue;
    }
    sum += std::fabs(std::fabs(point.x - taper.cx) - taper_half_width(taper, point.y));
    ++count;
  }
  if (count == 0) {
    return false;
  }
  gap = sum / static_cast<double>(count);
  return true;
}

lsm::Image make_root(int width, int height, const Taper& taper, double ramp, std::uint16_t inside,
                     std::uint16_t outside) {
  lsm::Image image;
  image.width = width;
  image.height = height;
  image.pixels.resize(static_cast<std::size_t>(width * height));
  for (int y = 0; y < height; ++y) {
    for (int x = 0; x < width; ++x) {
      const double py = static_cast<double>(y);
      const double dx = std::fabs(static_cast<double>(x) - taper.cx);
      double signed_gap = 0.0;
      if (py < taper.y_apex - taper.r_apex || py > taper.y_crown + taper.r_crown) {
        signed_gap = ramp * 4.0;
      } else if (py < taper.y_apex) {
        const double dy = taper.y_apex - py;
        const double half = std::sqrt(std::max(0.0, taper.r_apex * taper.r_apex - dy * dy));
        signed_gap = dx - half;
      } else if (py > taper.y_crown) {
        const double dy = py - taper.y_crown;
        const double half = std::sqrt(std::max(0.0, taper.r_crown * taper.r_crown - dy * dy));
        signed_gap = dx - half;
      } else {
        signed_gap = dx - taper_half_width(taper, py);
      }
      double weight = (signed_gap + ramp) / (2.0 * ramp);
      weight = std::min(1.0, std::max(0.0, weight));
      const double value = static_cast<double>(inside) +
                           (static_cast<double>(outside) - static_cast<double>(inside)) * weight;
      image.pixels[static_cast<std::size_t>(x + y * width)] =
          static_cast<std::uint16_t>(std::lround(value));
    }
  }
  return image;
}

std::vector<lsm::Point2> sample_root(const Taper& taper) {
  std::vector<lsm::Point2> points;
  const double pi = std::acos(-1.0);
  auto add = [&](double x, double y) {
    if (!points.empty() && std::hypot(points.back().x - x, points.back().y - y) < 0.2) {
      return;
    }
    points.push_back(lsm::Point2{x, y});
  };
  const int side = std::max(8, static_cast<int>(std::ceil(taper.y_crown - taper.y_apex)));
  for (int i = 0; i <= side; ++i) {
    const double y =
        taper.y_apex + (taper.y_crown - taper.y_apex) * (static_cast<double>(i) / side);
    add(taper.cx + taper_half_width(taper, y), y);
  }
  const int crown_steps = std::max(8, static_cast<int>(std::ceil(pi * taper.r_crown)));
  for (int i = 1; i <= crown_steps; ++i) {
    const double angle = pi * (static_cast<double>(i) / crown_steps);
    add(taper.cx + taper.r_crown * std::cos(angle), taper.y_crown + taper.r_crown * std::sin(angle));
  }
  for (int i = side - 1; i >= 0; --i) {
    const double y =
        taper.y_apex + (taper.y_crown - taper.y_apex) * (static_cast<double>(i) / side);
    add(taper.cx - taper_half_width(taper, y), y);
  }
  const int apex_steps = std::max(8, static_cast<int>(std::ceil(pi * taper.r_apex)));
  for (int i = 1; i < apex_steps; ++i) {
    const double angle = pi + pi * (static_cast<double>(i) / apex_steps);
    add(taper.cx + taper.r_apex * std::cos(angle), taper.y_apex + taper.r_apex * std::sin(angle));
  }
  return points;
}

void test_improved_on_synthetic_shapes() {
  const lsm::Parameters params = improved_parameters();
  std::string error;

  constexpr int width = 128;
  constexpr int height = 128;
  constexpr double cx = 64.0;
  constexpr double cy = 66.0;
  constexpr double object_radius = 18.0;
  constexpr double seed_radius = 22.0;
  const lsm::Image disk = make_disk(width, height, cx, cy, object_radius, 2.0, 5000, 200);
  const std::vector<lsm::Point2> seed = lsm::sample_circle(cx, cy, seed_radius);
  const std::vector<double> zero_prior(static_cast<std::size_t>(width * height), 0.0);

  lsm::SegmentOutput rejected;
  lsm::Parameters central;
  CHECK(!lsm::segment(disk, seed, central, rejected, error, &zero_prior));
  CHECK(!error.empty());
  lsm::Parameters improved = params;
  CHECK(!lsm::segment(disk, seed, improved, rejected, error, nullptr));
  std::vector<double> short_prior(4, 0.0);
  CHECK(!lsm::segment(disk, seed, improved, rejected, error, &short_prior));
  std::vector<double> non_finite = zero_prior;
  non_finite[10] = std::numeric_limits<double>::quiet_NaN();
  CHECK(!lsm::segment(disk, seed, improved, rejected, error, &non_finite));
  improved.beta = std::numeric_limits<double>::quiet_NaN();
  CHECK(!lsm::segment(disk, seed, improved, rejected, error, &zero_prior));

  lsm::SegmentOutput disk_out;
  if (!lsm::segment(disk, seed, params, disk_out, error, &zero_prior)) {
    fail(__FILE__, __LINE__, error);
    return;
  }
  if (disk_out.crossings.size() <= 40) {
    fail(__FILE__, __LINE__, "improved disk produced too few crossings");
    return;
  }
  const double disk_radius = mean_radius(disk_out.crossings, cx, cy);
  if (!(disk_radius > 16.0 && disk_radius < 21.0)) {
    std::ostringstream message;
    message << "improved disk radius " << disk_radius << " points " << disk_out.crossings.size();
    fail(__FILE__, __LINE__, message.str());
  }
  CHECK(std::fabs(disk_radius - object_radius) + 1.0 < std::fabs(seed_radius - object_radius));

  std::vector<double> held_prior;
  CHECK(lsm::initialize_phi(seed, width, height, params.rho, held_prior, error));
  lsm::SegmentOutput held_out;
  if (!lsm::segment(disk, seed, params, held_out, error, &held_prior)) {
    fail(__FILE__, __LINE__, error);
    return;
  }
  if (held_out.crossings.size() <= 40) {
    fail(__FILE__, __LINE__, "held disk produced too few crossings");
    return;
  }
  const double held_radius = mean_radius(held_out.crossings, cx, cy);
  // The prior's zero level is the seed, so the front stays outside the contour
  // that the same step reaches with a zero prior.
  if (!(held_radius > disk_radius + 2.0 && held_radius < seed_radius + 1.5)) {
    std::ostringstream message;
    message << "held radius " << held_radius << " zero-prior radius " << disk_radius;
    fail(__FILE__, __LINE__, message.str());
  }

  constexpr double rx = 22.0;
  constexpr double ry = 13.0;
  const lsm::Image ellipse = make_ellipse(width, height, cx, cy, rx, ry, 0.12, 4500, 150);
  const std::vector<lsm::Point2> ellipse_seed = sample_ellipse(cx, cy, rx * 1.45, ry * 1.45, 96);
  lsm::SegmentOutput ellipse_out;
  if (!lsm::segment(ellipse, ellipse_seed, params, ellipse_out, error, &zero_prior)) {
    fail(__FILE__, __LINE__, error);
    return;
  }
  if (ellipse_out.crossings.size() <= 40) {
    fail(__FILE__, __LINE__, "improved ellipse produced too few crossings");
    return;
  }
  double shape = 0.0;
  for (const lsm::Point2& point : ellipse_out.crossings) {
    shape += std::hypot((point.x - cx) / rx, (point.y - cy) / ry);
  }
  shape /= static_cast<double>(ellipse_out.crossings.size());
  if (!(shape > 0.8 && shape < 1.3)) {
    std::ostringstream message;
    message << "improved ellipse normalized radius " << shape;
    fail(__FILE__, __LINE__, message.str());
  }

  // Longitudinal root silhouette: narrow apex, wider crown, round caps.
  // The seed is a larger copy of the same taper. A zero prior lets the edge
  // draw the contour in; a prior copied from the seed holds it out.
  const Taper root{64.0, 44.0, 84.0, 8.0, 16.0};
  const Taper outer{root.cx, root.y_apex - 2.0, root.y_crown + 2.0, root.r_apex + 5.0,
                    root.r_crown + 5.0};
  const lsm::Image root_image = make_root(width, height, root, 2.0, 5000, 200);
  const std::vector<lsm::Point2> root_seed = sample_root(outer);
  CHECK(root_seed.size() > 40);
  lsm::SegmentOutput root_out;
  if (!lsm::segment(root_image, root_seed, params, root_out, error, &zero_prior)) {
    fail(__FILE__, __LINE__, error);
    return;
  }
  double root_gap = 0.0;
  int root_count = 0;
  if (!mean_shaft_gap(root_out.crossings, root, root_gap, root_count) || root_count < 12 ||
      !(root_gap < 3.5)) {
    std::ostringstream message;
    message << "root shaft gap " << root_gap << " samples " << root_count << " points "
            << root_out.crossings.size() << " (" << error << ")";
    fail(__FILE__, __LINE__, message.str());
  }

  std::vector<double> root_prior;
  CHECK(lsm::initialize_phi(root_seed, width, height, params.rho, root_prior, error));
  lsm::SegmentOutput root_held;
  if (!lsm::segment(root_image, root_seed, params, root_held, error, &root_prior)) {
    fail(__FILE__, __LINE__, error);
    return;
  }
  double held_gap = 0.0;
  int held_count = 0;
  if (!mean_shaft_gap(root_held.crossings, root, held_gap, held_count) ||
      !(held_gap > root_gap + 2.0)) {
    std::ostringstream message;
    message << "held root gap " << held_gap << " samples " << held_count << " zero-prior gap "
            << root_gap;
    fail(__FILE__, __LINE__, message.str());
  }
}

void test_cli(const char* executable) {
  CHECK(executable != nullptr);
  if (executable == nullptr) {
    return;
  }
  CHECK(run_command({executable, "--help"}) == 0);
  CHECK(run_command({executable, "--image", "missing.pgm", "--seed-circle", "1", "1", "1",
                     "--output", "out.pts"}) != 0);

  const auto directory = std::filesystem::temp_directory_path() /
                         ("lsm-modern-" + std::to_string(static_cast<unsigned long long>(
                                              std::chrono::steady_clock::now().time_since_epoch().count())));
  std::filesystem::create_directories(directory);
  const auto image_path = directory / "disk.pgm";
  const auto points_path = directory / "contour.pts";

  constexpr double cx = 48.0;
  constexpr double cy = 48.0;
  constexpr double object_radius = 14.0;
  const lsm::Image disk = make_disk(96, 96, cx, cy, object_radius, 1.5, 240, 20);
  std::string error;
  CHECK(lsm::save_pgm(image_path.string(), disk, error));

  const auto seed_path = directory / "seed.txt";
  {
    std::ofstream seed(seed_path);
    seed << "# closed seed, blank lines ignored\n\n";
    for (const lsm::Point2& point : lsm::sample_circle(cx, cy, 20.0, 48)) {
      seed << point.x << ' ' << point.y << '\n';
    }
  }

  const int status = run_command({executable, "--image", image_path.string(), "--seed",
                                  seed_path.string(), "--output", points_path.string(), "--z", "1.5",
                                  "--iterations", "30"});
  CHECK(status == 0);

  std::ifstream in(points_path);
  std::vector<lsm::Point2> points;
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  while (in >> x >> y >> z) {
    points.push_back(lsm::Point2{x, y});
    CHECK_NEAR(z, 1.5, 1e-5);
  }
  CHECK(in.eof());
  CHECK(points.size() > 20);
  if (points.size() > 20) {
    const double radius = mean_radius(points, cx, cy);
    if (!(radius > 12.0 && radius < 17.5)) {
      std::ostringstream message;
      message << "cli mean radius " << radius << " points " << points.size();
      fail(__FILE__, __LINE__, message.str());
    }
  }

  const auto circle_path = directory / "circle.pts";
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", circle_path.string()}) == 0);
  CHECK(std::filesystem::is_regular_file(circle_path));
  if (std::filesystem::is_regular_file(circle_path)) {
    CHECK(std::filesystem::file_size(circle_path) > 0);
  }

  const auto wide_path = directory / "wide.pgm";
  const auto raw_points = directory / "raw.pts";
  const auto window_points = directory / "window.pts";
  // Narrow 16-bit contrast. Raw gradients make g nearly 0 on the ramp, so
  // the front stops. --window 0:4095 puts that ramp on a few gray levels,
  // g stays away from 0, and the same steps shrink further.
  const lsm::Image wide = make_disk(96, 96, cx, cy, object_radius, 2.0, 1200, 1000);
  CHECK(lsm::save_pgm(wide_path.string(), wide, error));
  CHECK(run_command({executable, "--image", wide_path.string(), "--seed-circle", "48", "48", "17",
                     "--output", raw_points.string(), "--iterations", "40"}) == 0);
  CHECK(run_command({executable, "--image", wide_path.string(), "--seed-circle", "48", "48", "17",
                     "--output", window_points.string(), "--iterations", "40", "--window",
                     "0:4095"}) == 0);
  CHECK(run_command({executable, "--image", wide_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", window_points.string(), "--window", "4000:0"}) != 0);
  CHECK(run_command({executable, "--image", wide_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", window_points.string(), "--window", "100"}) != 0);
  {
    auto load_radius = [&](const std::filesystem::path& path, double& radius, int& count) {
      std::ifstream file(path);
      double px = 0.0;
      double py = 0.0;
      double pz = 0.0;
      std::vector<lsm::Point2> loaded;
      while (file >> px >> py >> pz) {
        loaded.push_back(lsm::Point2{px, py});
      }
      count = static_cast<int>(loaded.size());
      radius = count > 0 ? mean_radius(loaded, cx, cy) : 0.0;
    };
    double raw_radius = 0.0;
    double window_radius = 0.0;
    int raw_count = 0;
    int window_count = 0;
    load_radius(raw_points, raw_radius, raw_count);
    load_radius(window_points, window_radius, window_count);
    if (!(raw_count > 20 && window_count > 20 && window_radius + 1.0 < raw_radius)) {
      std::ostringstream message;
      message << "window radius " << window_radius << " (" << window_count << ") raw " << raw_radius
              << " (" << raw_count << ")";
      fail(__FILE__, __LINE__, message.str());
    }
  }

  const auto bad_seed = directory / "bad.txt";
  {
    std::ofstream bad(bad_seed);
    bad << "1 2 3\n";
  }
  CHECK(run_command({executable, "--image", image_path.string(), "--seed", bad_seed.string(),
                     "--output", circle_path.string()}) != 0);

  std::error_code remove_error;
  std::filesystem::remove_all(directory, remove_error);
}

void test_cli_improved(const char* executable) {
  CHECK(executable != nullptr);
  if (executable == nullptr) {
    return;
  }
  const auto directory = std::filesystem::temp_directory_path() /
                         ("lsm-improved-" + std::to_string(static_cast<unsigned long long>(
                                                std::chrono::steady_clock::now().time_since_epoch().count())));
  std::filesystem::create_directories(directory);
  const auto image_path = directory / "disk.pgm";
  const auto prior_path = directory / "prior.txt";
  const auto points_path = directory / "contour.pts";
  const auto bad_prior = directory / "bad-prior.txt";

  constexpr int width = 96;
  constexpr int height = 96;
  constexpr double cx = 48.0;
  constexpr double cy = 48.0;
  constexpr double object_radius = 14.0;
  const lsm::Image disk = make_disk(width, height, cx, cy, object_radius, 1.5, 240, 20);
  std::string error;
  CHECK(lsm::save_pgm(image_path.string(), disk, error));
  {
    std::ofstream prior(prior_path);
    prior << "# zero shape prior, one value per pixel\n\n";
    prior << width << ' ' << height << '\n';
    for (int i = 0; i < width * height; ++i) {
      prior << "0 ";
    }
    prior << '\n';
  }
  {
    std::ofstream bad(bad_prior);
    bad << "4 4\n";
    for (int i = 0; i < 16; ++i) {
      bad << "0 ";
    }
    bad << "\ntrailing\n";
  }

  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", points_path.string(), "--method", "improved"}) != 0);
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", points_path.string(), "--method", "no-such"}) != 0);
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", points_path.string(), "--shape-prior", prior_path.string()}) != 0);
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", points_path.string(), "--beta", "0.5"}) != 0);
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", points_path.string(), "--method", "improved", "--shape-prior",
                     bad_prior.string()}) != 0);

  const int status =
      run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                   "--output", points_path.string(), "--method", "improved", "--shape-prior",
                   prior_path.string(), "--z", "2"});
  CHECK(status == 0);
  std::ifstream in(points_path);
  std::vector<lsm::Point2> points;
  double x = 0.0;
  double y = 0.0;
  double z = 0.0;
  while (in >> x >> y >> z) {
    points.push_back(lsm::Point2{x, y});
    CHECK_NEAR(z, 2.0, 1e-5);
  }
  CHECK(points.size() > 20);
  if (points.size() > 20) {
    const double radius = mean_radius(points, cx, cy);
    if (!(radius > 12.0 && radius < 18.5)) {
      std::ostringstream message;
      message << "cli improved radius " << radius << " points " << points.size();
      fail(__FILE__, __LINE__, message.str());
    }
  }

  const auto central_path = directory / "central.pts";
  CHECK(run_command({executable, "--image", image_path.string(), "--seed-circle", "48", "48", "20",
                     "--output", central_path.string(), "--method", "central"}) == 0);

  std::error_code remove_error;
  std::filesystem::remove_all(directory, remove_error);
}

}  // namespace

int main(int argc, char** argv) {
  test_delta_and_heaviside();
  test_gradient_and_edge();
  test_initialize_closed_seed();
  test_zero_crossing_interpolation();
  test_step_matches_reference();
  test_central_differences();
  test_improved_step_matches_reference();
  test_segment_disk_and_ellipse();
  test_improved_on_synthetic_shapes();
  test_default_nu_follows_method();
  test_pgm_io();
  test_cli(argc >= 2 ? argv[1] : nullptr);
  test_cli_improved(argc >= 2 ? argv[1] : nullptr);

  if (g_failures != 0) {
    std::cerr << g_failures << " check(s) failed\n";
    return 1;
  }
  std::cout << "ok\n";
  return 0;
}
