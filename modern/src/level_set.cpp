#include "lsm/level_set.hpp"

#include <algorithm>
#include <cmath>
#include <cstddef>
#include <queue>
#include <utility>

namespace lsm {
namespace {

struct Pixel {
  int x = 0;
  int y = 0;
};

bool finite_point(const Point2& point) {
  return std::isfinite(point.x) && std::isfinite(point.y);
}

// 4-connected Bresenham. A diagonal step also plots the orthogonal corner
// so a later 4-connected flood cannot pass between pixels.
void plot_segment(int x0, int y0, int x1, int y1, std::vector<Pixel>& out) {
  const int dx = std::abs(x1 - x0);
  const int dy = std::abs(y1 - y0);
  const int step_x = x0 < x1 ? 1 : -1;
  const int step_y = y0 < y1 ? 1 : -1;
  int err = dx - dy;

  while (true) {
    out.push_back(Pixel{x0, y0});
    if (x0 == x1 && y0 == y1) {
      break;
    }
    const int doubled = 2 * err;
    const bool move_x = doubled > -dy;
    const bool move_y = doubled < dx;
    if (move_x) {
      err -= dy;
      x0 += step_x;
    }
    if (move_x && move_y) {
      out.push_back(Pixel{x0, y0});
    }
    if (move_y) {
      err += dx;
      y0 += step_y;
    }
  }
}

bool rasterize_closed(const std::vector<Point2>& seed, std::vector<Pixel>& pixels,
                      std::string& error) {
  pixels.clear();
  if (seed.size() < 3) {
    error = "seed needs at least 3 points";
    return false;
  }

  std::vector<Pixel> vertices;
  vertices.reserve(seed.size());
  for (const Point2& point : seed) {
    if (!finite_point(point)) {
      error = "seed contains a non-finite coordinate";
      return false;
    }
    const long rounded_x = std::lround(point.x);
    const long rounded_y = std::lround(point.y);
    if (rounded_x < -100000000L || rounded_x > 100000000L || rounded_y < -100000000L ||
        rounded_y > 100000000L) {
      error = "seed coordinate is out of range";
      return false;
    }
    vertices.push_back(Pixel{static_cast<int>(rounded_x), static_cast<int>(rounded_y)});
  }

  if (vertices.front().x == vertices.back().x && vertices.front().y == vertices.back().y) {
    vertices.pop_back();
  }
  if (vertices.size() < 3) {
    error = "seed needs at least 3 distinct points";
    return false;
  }

  const int count = static_cast<int>(vertices.size());
  for (int i = 0; i < count; ++i) {
    const Pixel& a = vertices[i];
    const Pixel& b = vertices[(i + 1) % count];
    plot_segment(a.x, a.y, b.x, b.y, pixels);
  }
  if (pixels.empty()) {
    error = "seed rasterization produced no pixels";
    return false;
  }
  return true;
}

bool initialize_phi_from_boundary(const std::vector<Pixel>& boundary, int width, int height,
                                  double rho, std::vector<double>& phi, std::string& error) {
  if (width <= 0 || height <= 0) {
    error = "grid size must be positive";
    return false;
  }
  if (!(rho > 0.0) || !std::isfinite(rho)) {
    error = "rho must be a finite number greater than 0";
    return false;
  }

  const int count = width * height;
  std::vector<char> on_boundary(static_cast<std::size_t>(count), 0);
  long long sum_x = 0;
  long long sum_y = 0;
  int boundary_count = 0;

  for (const Pixel& pixel : boundary) {
    if (pixel.x < 0 || pixel.y < 0 || pixel.x >= width || pixel.y >= height) {
      error = "seed leaves the image";
      return false;
    }
    const int index = pixel.x + pixel.y * width;
    if (on_boundary[static_cast<std::size_t>(index)]) {
      continue;
    }
    on_boundary[static_cast<std::size_t>(index)] = 1;
    sum_x += pixel.x;
    sum_y += pixel.y;
    ++boundary_count;
  }
  if (boundary_count == 0) {
    error = "seed rasterization produced no pixels";
    return false;
  }

  // Same rounding as OnSelectiontestSetlevelmap: (int)(mean + 0.5).
  const double mean_x = static_cast<double>(sum_x) / static_cast<double>(boundary_count);
  const double mean_y = static_cast<double>(sum_y) / static_cast<double>(boundary_count);
  const int seed_x = static_cast<int>(mean_x + 0.5);
  const int seed_y = static_cast<int>(mean_y + 0.5);
  if (seed_x < 0 || seed_y < 0 || seed_x >= width || seed_y >= height) {
    error = "seed centroid is outside the image";
    return false;
  }

  phi.assign(static_cast<std::size_t>(count), 1.0);
  for (int index = 0; index < count; ++index) {
    if (on_boundary[static_cast<std::size_t>(index)]) {
      phi[static_cast<std::size_t>(index)] = 0.0;
    }
  }

  const int seed_index = seed_x + seed_y * width;
  if (!(phi[static_cast<std::size_t>(seed_index)] > 0.0)) {
    error = "seed centroid lies on the contour; the interior flood has nowhere to start";
    return false;
  }

  // 4-connected flood of pixels with phi > 0, as in DefineInnerRegionofPhi.
  std::vector<char> interior(static_cast<std::size_t>(count), 0);
  std::queue<int> pending;
  interior[static_cast<std::size_t>(seed_index)] = 1;
  pending.push(seed_index);
  int interior_count = 0;
  bool reached_border = false;

  while (!pending.empty()) {
    const int index = pending.front();
    pending.pop();
    ++interior_count;
    const int x = index % width;
    const int y = index / width;
    if (x == 0 || y == 0 || x == width - 1 || y == height - 1) {
      reached_border = true;
    }

    const int neighbors[4][2] = {{0, 1}, {0, -1}, {-1, 0}, {1, 0}};
    for (const auto& offset : neighbors) {
      const int nx = x + offset[0];
      const int ny = y + offset[1];
      if (nx < 0 || ny < 0 || nx >= width || ny >= height) {
        continue;
      }
      const int neighbor = nx + ny * width;
      if (interior[static_cast<std::size_t>(neighbor)]) {
        continue;
      }
      if (!(phi[static_cast<std::size_t>(neighbor)] > 0.0)) {
        continue;
      }
      interior[static_cast<std::size_t>(neighbor)] = 1;
      pending.push(neighbor);
    }
  }

  if (reached_border) {
    error = "seed is not a closed contour; the interior flood reached the border";
    return false;
  }
  if (interior_count <= 0) {
    error = "seed enclosed no interior pixels";
    return false;
  }

  for (int index = 0; index < count; ++index) {
    if (on_boundary[static_cast<std::size_t>(index)]) {
      phi[static_cast<std::size_t>(index)] = 0.0;
    } else if (interior[static_cast<std::size_t>(index)]) {
      phi[static_cast<std::size_t>(index)] = -rho;
    } else {
      phi[static_cast<std::size_t>(index)] = rho;
    }
  }
  return true;
}

bool valid_parameters(const Parameters& params, std::string& error) {
  if (!std::isfinite(params.mu) || !std::isfinite(params.lambda) || !std::isfinite(params.tau) ||
      !std::isfinite(params.rho) || !std::isfinite(effective_nu(params))) {
    error = "mu, lambda, nu, tau, and rho must be finite";
    return false;
  }
  if (!(params.rho > 0.0)) {
    error = "rho must be greater than 0";
    return false;
  }
  if (params.iterations < 0) {
    error = "iterations must be >= 0";
    return false;
  }
  if (params.roi_margin < 0) {
    error = "margin must be >= 0";
    return false;
  }
  return true;
}

}  // namespace

double delta(double phi, double epsilon) {
  phi = std::fabs(phi);
  if (phi > epsilon) {
    return 0.0;
  }
  const double a = 1.0 + std::cos(k_legacy_pi * phi / epsilon);
  return a / (2.0 * epsilon);
}

double heaviside(double phi, double epsilon) {
  if (phi > epsilon) {
    return 1.0;
  }
  if (phi < -epsilon) {
    return 0.0;
  }
  const double x = k_legacy_pi * phi / epsilon;
  double result = 1.0 + phi / epsilon + (1.0 / k_legacy_pi) * std::sin(x);
  result *= 0.5;
  return result;
}

double g_function(double gradient_magnitude) {
  return 1.0 / (1.0 + gradient_magnitude * gradient_magnitude);
}

void image_gradient_magnitude(const std::uint16_t* image, double* gradient, int width,
                              int height) {
  if (width <= 0 || height <= 0) {
    return;
  }
  const int count = width * height;
  std::fill(gradient, gradient + count, 0.0);
  if (width < 3 || height < 3) {
    return;
  }

  // Central differences, matching the active ImageGradientMagnitude(unsigned short*).
  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      const double dx = static_cast<double>(static_cast<int>(image[index + 1]) -
                                            static_cast<int>(image[index - 1])) /
                        2.0;
      const double dy = static_cast<double>(static_cast<int>(image[index + width]) -
                                            static_cast<int>(image[index - width])) /
                        2.0;
      gradient[index] = std::sqrt(dx * dx + dy * dy);
    }
  }
}

void edge_indicator(const double* gradient, double* edge, int width, int height) {
  const int count = width * height;
  for (int index = 0; index < count; ++index) {
    edge[index] = g_function(gradient[index]);
  }
}

namespace {

void central_partial_x(const double* field, double* dx, int width, int height) {
  if (width <= 0 || height <= 0) {
    return;
  }
  const int count = width * height;
  std::fill(dx, dx + count, 0.0);
  if (width < 3 || height < 3) {
    return;
  }
  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      dx[index] = (field[index + 1] - field[index - 1]) / 2.0;
    }
  }
}

void central_partial_y(const double* field, double* dy, int width, int height) {
  if (width <= 0 || height <= 0) {
    return;
  }
  const int count = width * height;
  std::fill(dy, dy + count, 0.0);
  if (width < 3 || height < 3) {
    return;
  }
  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      dy[index] = (field[index + width] - field[index - width]) / 2.0;
    }
  }
}

}  // namespace

void edge_indicator_dx(const double* edge, double* dx, int width, int height) {
  central_partial_x(edge, dx, width, height);
}

void edge_indicator_dy(const double* edge, double* dy, int width, int height) {
  central_partial_y(edge, dy, width, height);
}

void shape_prior_partial_x(const double* prior, double* dx, int width, int height) {
  central_partial_x(prior, dx, width, height);
}

void shape_prior_partial_y(const double* prior, double* dy, int width, int height) {
  central_partial_y(prior, dy, width, height);
}

void level_set_step(double mu, double lambda, double nu, double tau, double* phi,
                    const double* edge, int width, int height) {
  if (width <= 0 || height <= 0) {
    return;
  }
  const int count = width * height;
  std::vector<double> normal_x(static_cast<std::size_t>(count), 0.0);
  std::vector<double> normal_y(static_cast<std::size_t>(count), 0.0);
  std::vector<double> weighted_normal_x(static_cast<std::size_t>(count), 0.0);
  std::vector<double> weighted_normal_y(static_cast<std::size_t>(count), 0.0);
  std::vector<double> div_phi(static_cast<std::size_t>(count), 0.0);
  std::vector<double> div_normal(static_cast<std::size_t>(count), 0.0);
  std::vector<double> div_weighted(static_cast<std::size_t>(count), 0.0);

  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      const double dx = (phi[index + 1] - phi[index - 1]) / 2.0;
      const double dy = (phi[index + width] - phi[index - width]) / 2.0;
      const double magnitude = std::sqrt(dx * dx + dy * dy);
      if (magnitude > 0.0) {
        normal_x[static_cast<std::size_t>(index)] = dx / magnitude;
        normal_y[static_cast<std::size_t>(index)] = dy / magnitude;
      } else {
        normal_x[static_cast<std::size_t>(index)] = dx;
        normal_y[static_cast<std::size_t>(index)] = dy;
      }
      // The practical overload multiplies by the edge map before taking the divergence.
      // The expanded g*div + gx*nx + gy*ny form is the one the author set aside.
      weighted_normal_x[static_cast<std::size_t>(index)] =
          normal_x[static_cast<std::size_t>(index)] * edge[index];
      weighted_normal_y[static_cast<std::size_t>(index)] =
          normal_y[static_cast<std::size_t>(index)] * edge[index];

      const double ddx = phi[index + 1] - 2.0 * phi[index] + phi[index - 1];
      const double ddy = phi[index + width] - 2.0 * phi[index] + phi[index - width];
      div_phi[static_cast<std::size_t>(index)] = ddx + ddy;
    }
  }

  // Same interior band as the practical overload: two pixels in from the border.
  for (int i = 2; i < width - 2; ++i) {
    for (int j = 2; j < height - 2; ++j) {
      const int index = i + j * width;
      div_normal[static_cast<std::size_t>(index)] =
          (normal_x[static_cast<std::size_t>(index + 1)] -
           normal_x[static_cast<std::size_t>(index - 1)]) /
              2.0 +
          (normal_y[static_cast<std::size_t>(index + width)] -
           normal_y[static_cast<std::size_t>(index - width)]) /
              2.0;
      div_weighted[static_cast<std::size_t>(index)] =
          (weighted_normal_x[static_cast<std::size_t>(index + 1)] -
           weighted_normal_x[static_cast<std::size_t>(index - 1)]) /
              2.0 +
          (weighted_normal_y[static_cast<std::size_t>(index + width)] -
           weighted_normal_y[static_cast<std::size_t>(index - width)]) /
              2.0;
    }
  }

  std::vector<double> next(static_cast<std::size_t>(count), 0.0);
  for (int index = 0; index < count; ++index) {
    const double d = delta(phi[index], k_evolution_epsilon);
    const double g = edge[index];
    const double term_a = mu * (div_phi[static_cast<std::size_t>(index)] -
                                div_normal[static_cast<std::size_t>(index)]);
    const double term_b = lambda * d * div_weighted[static_cast<std::size_t>(index)];
    const double term_c = nu * g * d;
    next[static_cast<std::size_t>(index)] = phi[index] + (term_a + term_b + term_c) * tau;
  }
  std::copy(next.begin(), next.end(), phi);
}

void improved_level_set_step(double mu, double lambda, double nu, double tau, double beta,
                             double* phi, const double* edge, const double* edge_dx,
                             const double* edge_dy, const double* prior, const double* prior_dx,
                             const double* prior_dy, int width, int height) {
  if (width <= 0 || height <= 0) {
    return;
  }
  const int count = width * height;
  std::vector<double> normal_x(static_cast<std::size_t>(count), 0.0);
  std::vector<double> normal_y(static_cast<std::size_t>(count), 0.0);
  std::vector<double> div_phi(static_cast<std::size_t>(count), 0.0);
  // Cleared, unlike the original buffer. The border stays 0 because the loop
  // below never writes it. The practical step clears the same way.
  std::vector<double> div_normal(static_cast<std::size_t>(count), 0.0);

  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      const double dx = (phi[index + 1] - phi[index - 1]) / 2.0;
      const double dy = (phi[index + width] - phi[index - width]) / 2.0;
      const double magnitude = std::sqrt(dx * dx + dy * dy);
      if (magnitude > 0.0) {
        normal_x[static_cast<std::size_t>(index)] = dx / magnitude;
        normal_y[static_cast<std::size_t>(index)] = dy / magnitude;
      }

      const double ddx = phi[index + 1] - 2.0 * phi[index] + phi[index - 1];
      const double ddy = phi[index + width] - 2.0 * phi[index] + phi[index - width];
      div_phi[static_cast<std::size_t>(index)] = ddx + ddy;
    }
  }

  // ImprovedLevelSetMethod_Singled starts this loop one pixel in. The practical
  // overload starts two pixels in. The author's comment on the loop says the
  // stencil may be wrong; this keeps the loop that function actually runs.
  for (int i = 1; i < width - 1; ++i) {
    for (int j = 1; j < height - 1; ++j) {
      const int index = i + j * width;
      div_normal[static_cast<std::size_t>(index)] =
          (normal_x[static_cast<std::size_t>(index + 1)] -
           normal_x[static_cast<std::size_t>(index - 1)]) /
              2.0 +
          (normal_y[static_cast<std::size_t>(index + width)] -
           normal_y[static_cast<std::size_t>(index - width)]) /
              2.0;
    }
  }

  std::vector<double> next(static_cast<std::size_t>(count), 0.0);
  for (int index = 0; index < count; ++index) {
    const double d = delta(phi[index], k_evolution_epsilon);
    const double g = edge[index];
    const double nx = normal_x[static_cast<std::size_t>(index)];
    const double ny = normal_y[static_cast<std::size_t>(index)];
    const double sp = prior[index];
    const double sp2 = sp * sp;
    const double sp_dx = prior_dx[index];
    const double sp_dy = prior_dy[index];
    const double div_n = div_normal[static_cast<std::size_t>(index)];
    const double term_a = mu * (div_phi[static_cast<std::size_t>(index)] - div_n);
    // Expanded div((g + beta * prior^2) * N). The practical step uses div(g * N)
    // instead, and a comment there says the expanded form behaved worse.
    const double term_b =
        lambda * d *
        ((g + beta * sp2) * div_n + (edge_dx[index] + 2.0 * beta * sp * sp_dx) * nx +
         (edge_dy[index] + 2.0 * beta * sp * sp_dy) * ny);
    const double term_c = nu * g * d;
    next[static_cast<std::size_t>(index)] = phi[index] + (term_a + term_b + term_c) * tau;
  }
  std::copy(next.begin(), next.end(), phi);
}

bool initialize_phi(const std::vector<Point2>& seed, int width, int height, double rho,
                    std::vector<double>& phi, std::string& error) {
  std::vector<Pixel> boundary;
  if (!rasterize_closed(seed, boundary, error)) {
    return false;
  }
  return initialize_phi_from_boundary(boundary, width, height, rho, phi, error);
}

std::vector<Point2> zero_level_crossings(const double* phi, int width, int height) {
  std::vector<Point2> contour;
  if (width < 2 || height < 2) {
    return contour;
  }

  // Four passes from InterpolateFloatingContour. Each pass records one
  // orientation of an adjacent sign change, so each edge is stored once.
  for (int i = 0; i < width - 1; ++i) {
    for (int j = 0; j < height; ++j) {
      const double g1 = phi[i + j * width];
      const double g2 = phi[(i + 1) + j * width];
      if (g1 > 0.0 && g2 < 0.0) {
        const double x1 = static_cast<double>(i);
        const double x2 = static_cast<double>(i + 1);
        contour.push_back(Point2{x1 - g1 * (x2 - x1) / (g2 - g1), static_cast<double>(j)});
      }
    }
  }

  for (int i = 0; i < width; ++i) {
    for (int j = 0; j < height - 1; ++j) {
      const double g1 = phi[i + j * width];
      const double g2 = phi[i + (j + 1) * width];
      if (g1 > 0.0 && g2 < 0.0) {
        const double y1 = static_cast<double>(j);
        const double y2 = static_cast<double>(j + 1);
        contour.push_back(Point2{static_cast<double>(i), y1 - g1 * (y2 - y1) / (g2 - g1)});
      }
    }
  }

  for (int i = 1; i < width; ++i) {
    for (int j = 0; j < height; ++j) {
      const double g1 = phi[i + j * width];
      const double g2 = phi[(i - 1) + j * width];
      if (g1 > 0.0 && g2 < 0.0) {
        const double x1 = static_cast<double>(i);
        const double x2 = static_cast<double>(i - 1);
        contour.push_back(Point2{x1 - g1 * (x2 - x1) / (g2 - g1), static_cast<double>(j)});
      }
    }
  }

  for (int i = 0; i < width; ++i) {
    for (int j = 1; j < height; ++j) {
      const double g1 = phi[i + j * width];
      const double g2 = phi[i + (j - 1) * width];
      if (g1 > 0.0 && g2 < 0.0) {
        const double y1 = static_cast<double>(j);
        const double y2 = static_cast<double>(j - 1);
        contour.push_back(Point2{static_cast<double>(i), y1 - g1 * (y2 - y1) / (g2 - g1)});
      }
    }
  }

  return contour;
}

bool segment(const Image& image, const std::vector<Point2>& seed, const Parameters& params,
             SegmentOutput& output, std::string& error, const std::vector<double>* shape_prior) {
  output = SegmentOutput{};
  if (!valid_parameters(params, error)) {
    return false;
  }
  if (image.width <= 0 || image.height <= 0 ||
      static_cast<long long>(image.width) * image.height !=
          static_cast<long long>(image.pixels.size())) {
    error = "image dimensions do not match its pixels";
    return false;
  }
  if (params.method == Method::improved) {
    if (!std::isfinite(params.beta)) {
      error = "beta must be finite";
      return false;
    }
    if (shape_prior == nullptr) {
      error = "the improved method needs a shape prior";
      return false;
    }
    if (shape_prior->size() != image.pixels.size()) {
      error = "shape prior size does not match the image";
      return false;
    }
    for (double value : *shape_prior) {
      if (!std::isfinite(value)) {
        error = "shape prior contains a non-finite value";
        return false;
      }
    }
  } else if (params.method == Method::central) {
    if (shape_prior != nullptr) {
      error = "a shape prior is only used with the improved method";
      return false;
    }
  } else {
    error = "unknown level-set method";
    return false;
  }

  std::vector<Pixel> boundary;
  if (!rasterize_closed(seed, boundary, error)) {
    return false;
  }
  for (const Pixel& pixel : boundary) {
    if (pixel.x < 0 || pixel.y < 0 || pixel.x >= image.width || pixel.y >= image.height) {
      error = "seed leaves the image";
      return false;
    }
  }

  int min_x = boundary.front().x;
  int max_x = boundary.front().x;
  int min_y = boundary.front().y;
  int max_y = boundary.front().y;
  for (const Pixel& pixel : boundary) {
    min_x = std::min(min_x, pixel.x);
    max_x = std::max(max_x, pixel.x);
    min_y = std::min(min_y, pixel.y);
    max_y = std::max(max_y, pixel.y);
  }

  int roi_x = min_x - params.roi_margin;
  int roi_y = min_y - params.roi_margin;
  int roi_x1 = max_x + params.roi_margin;
  int roi_y1 = max_y + params.roi_margin;
  roi_x = std::max(roi_x, 0);
  roi_y = std::max(roi_y, 0);
  roi_x1 = std::min(roi_x1, image.width - 1);
  roi_y1 = std::min(roi_y1, image.height - 1);
  const int roi_width = roi_x1 - roi_x + 1;
  const int roi_height = roi_y1 - roi_y + 1;
  if (roi_width < 5 || roi_height < 5) {
    error = "ROI is smaller than the 5 by 5 finite-difference stencil";
    return false;
  }

  std::vector<std::uint16_t> roi_pixels(static_cast<std::size_t>(roi_width * roi_height));
  for (int y = 0; y < roi_height; ++y) {
    for (int x = 0; x < roi_width; ++x) {
      roi_pixels[static_cast<std::size_t>(x + y * roi_width)] =
          image.pixels[static_cast<std::size_t>((x + roi_x) + (y + roi_y) * image.width)];
    }
  }

  std::vector<Pixel> local_boundary;
  local_boundary.reserve(boundary.size());
  for (const Pixel& pixel : boundary) {
    local_boundary.push_back(Pixel{pixel.x - roi_x, pixel.y - roi_y});
  }

  std::vector<double> phi;
  if (!initialize_phi_from_boundary(local_boundary, roi_width, roi_height, params.rho, phi,
                                   error)) {
    return false;
  }

  std::vector<double> gradient(phi.size(), 0.0);
  std::vector<double> edge(phi.size(), 0.0);
  image_gradient_magnitude(roi_pixels.data(), gradient.data(), roi_width, roi_height);
  edge_indicator(gradient.data(), edge.data(), roi_width, roi_height);

  // Same helper the CLI uses when --nu is omitted. Central stays at 1.
  // Improved uses the 0.5 from OnSnakeImprovedlevelset.
  const double nu = effective_nu(params);

  if (params.method == Method::improved) {
    std::vector<double> roi_prior(phi.size(), 0.0);
    for (int y = 0; y < roi_height; ++y) {
      for (int x = 0; x < roi_width; ++x) {
        roi_prior[static_cast<std::size_t>(x + y * roi_width)] =
            (*shape_prior)[static_cast<std::size_t>((x + roi_x) + (y + roi_y) * image.width)];
      }
    }
    std::vector<double> edge_dx(phi.size(), 0.0);
    std::vector<double> edge_dy(phi.size(), 0.0);
    std::vector<double> prior_dx(phi.size(), 0.0);
    std::vector<double> prior_dy(phi.size(), 0.0);
    edge_indicator_dx(edge.data(), edge_dx.data(), roi_width, roi_height);
    edge_indicator_dy(edge.data(), edge_dy.data(), roi_width, roi_height);
    shape_prior_partial_x(roi_prior.data(), prior_dx.data(), roi_width, roi_height);
    shape_prior_partial_y(roi_prior.data(), prior_dy.data(), roi_width, roi_height);
    for (int iteration = 0; iteration < params.iterations; ++iteration) {
      improved_level_set_step(params.mu, params.lambda, nu, params.tau, params.beta,
                              phi.data(), edge.data(), edge_dx.data(), edge_dy.data(),
                              roi_prior.data(), prior_dx.data(), prior_dy.data(), roi_width,
                              roi_height);
    }
  } else {
    for (int iteration = 0; iteration < params.iterations; ++iteration) {
      level_set_step(params.mu, params.lambda, nu, params.tau, phi.data(), edge.data(),
                     roi_width, roi_height);
    }
  }

  output.crossings = zero_level_crossings(phi.data(), roi_width, roi_height);
  for (Point2& point : output.crossings) {
    point.x += static_cast<double>(roi_x);
    point.y += static_cast<double>(roi_y);
  }

  output.roi_x = roi_x;
  output.roi_y = roi_y;
  output.roi_width = roi_width;
  output.roi_height = roi_height;
  output.interior_count = 0;
  for (double value : phi) {
    if (value < 0.0) {
      ++output.interior_count;
    }
  }
  return true;
}

std::vector<Point2> sample_circle(double cx, double cy, double radius, int samples) {
  std::vector<Point2> points;
  if (!(radius > 0.0) || !std::isfinite(cx) || !std::isfinite(cy) || !std::isfinite(radius)) {
    return points;
  }
  if (samples <= 0) {
    const double circumference = 2.0 * std::acos(-1.0) * radius;
    samples = std::max(24, static_cast<int>(std::ceil(circumference)));
  }
  points.reserve(static_cast<std::size_t>(samples));
  const double turn = 2.0 * std::acos(-1.0) / static_cast<double>(samples);
  for (int i = 0; i < samples; ++i) {
    const double angle = turn * static_cast<double>(i);
    points.push_back(Point2{cx + radius * std::cos(angle), cy + radius * std::sin(angle)});
  }
  return points;
}

}  // namespace lsm
