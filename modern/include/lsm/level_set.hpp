#pragma once

// Level-set step used by the 2011 menu handler OnSnakeLevelset.
//
// The evolution is LevelSetMethod_CenDiffer with the trailing int argument,
// the overload marked 實用版本 in src/OpenGL/LevelSetSegmentation.h.
// That parameter only selected the overload. It is not part of this API.
//
// phi is negative inside the contour and positive outside. A closed seed
// polygon is rasterized to phi = 0, the interior is flood-filled to -rho,
// and the exterior is +rho. That is the initializer in
// COpenGLView::OnSelectiontestSetlevelmap plus DefineInnerRegionofPhi.
//
// Crossings are the unordered zero-level samples from InterpolateFloatingContour.
// The same points were written to the .pts file. They are not an ordered polygon.
// Each adjacent sign change is recorded once.

#include <cstdint>
#include <string>
#include <vector>

namespace lsm {

// pi constant used by Delta and Heaviside in the 2011 sources.
inline constexpr double k_legacy_pi = 3.1415926;

// Epsilon passed to Delta inside the practical evolution step.
inline constexpr double k_evolution_epsilon = 1.5;

struct Point2 {
  double x = 0;
  double y = 0;
};

// Row-major grayscale slice. Pixel (x, y) is pixels[x + y * width].
struct Image {
  int width = 0;
  int height = 0;
  std::vector<std::uint16_t> pixels;
};

// Defaults are the values OnSnakeLevelset and OnSelectiontestSetlevelmap used.
// The original source spells the length weight "lamda"; this API uses lambda.
struct Parameters {
  double mu = 0.04;
  double lambda = 5.0;
  double nu = 1.0;
  double tau = 5.0;
  double rho = 6.0;
  int iterations = 30;
  int roi_margin = 10;
};

struct SegmentOutput {
  // Zero-level crossings in full-image pixel coordinates.
  // Origin is the top-left of the input. x increases to the right, y downward.
  // The four-pass scan records each adjacent sign change once. Points are not
  // ordered into a polygon.
  std::vector<Point2> crossings;
  int roi_x = 0;
  int roi_y = 0;
  int roi_width = 0;
  int roi_height = 0;
  int interior_count = 0;
};

double delta(double phi, double epsilon);
double heaviside(double phi, double epsilon);
double g_function(double gradient_magnitude);

void image_gradient_magnitude(const std::uint16_t* image, double* gradient,
                              int width, int height);
void edge_indicator(const double* gradient, double* edge, int width, int height);

// One iteration. phi is updated in place and must hold width * height values,
// as must edge. Width and height below 5 leave the outer band unchanged,
// matching the original loops.
void level_set_step(double mu, double lambda, double nu, double tau, double* phi,
                    const double* edge, int width, int height);

// Build phi on a grid of width by height from a closed polygon.
// Vertices are rounded to the nearest pixel and joined by a 4-connected line
// so the 4-connected interior flood cannot leak through a diagonal gap.
// The original CalContinuousPts2D could leave those gaps.
// Returns false and sets error when the seed does not enclose an interior.
bool initialize_phi(const std::vector<Point2>& seed, int width, int height, double rho,
                    std::vector<double>& phi, std::string& error);

std::vector<Point2> zero_level_crossings(const double* phi, int width, int height);

// Crop a margin around the seed, build the edge map, run the practical step
// for params.iterations, and return crossings in full-image coordinates.
bool segment(const Image& image, const std::vector<Point2>& seed, const Parameters& params,
             SegmentOutput& output, std::string& error);

// Closed circle as a seed polygon. The repeated closing vertex is not stored.
// samples <= 0 chooses a spacing of about one pixel on the circumference.
std::vector<Point2> sample_circle(double cx, double cy, double radius, int samples = 0);

}  // namespace lsm
