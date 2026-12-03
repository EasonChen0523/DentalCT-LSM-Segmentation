#pragma once

// Level-set steps used by the 2011 menu handlers.
//
// Method::central is LevelSetMethod_CenDiffer with the trailing int argument,
// the overload marked 實用版本 in src/OpenGL/LevelSetSegmentation.h. The extra
// parameter only selected the overload. It is not part of this API.
// COpenGLView::OnSnakeLevelset calls it with mu = 0.04, lambda = 5, nu = 1,
// tau = 5. The original source spells the length weight "lamda".
//
// Method::improved is ImprovedLevelSetMethod_Singled, whose header comment
// names CT tooth-root contours. COpenGLView::OnSnakeImprovedlevelset calls it
// 30 times with mu = 0.04, lambda = 5, nu = 0.5, tau = 5, and beta = 0.5.
// The length term is the expanded divergence of (g + beta * prior^2) * N.
// The shape prior is the phi field SetShapePrior (OnMenu32886) copied from the
// previous slice. This API takes that field and computes its central differences.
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
#include <optional>
#include <string>
#include <vector>

namespace lsm {

// pi constant used by Delta and Heaviside in the 2011 sources.
inline constexpr double k_legacy_pi = 3.1415926;

// Epsilon passed to Delta inside both evolution steps.
inline constexpr double k_evolution_epsilon = 1.5;

// Balloon weight OnSnakeLevelset passed to the practical step.
inline constexpr double k_practical_nu = 1.0;

// Balloon weight and shape-prior weight OnSnakeImprovedlevelset passed.
inline constexpr double k_improved_nu = 0.5;
inline constexpr double k_improved_beta = 0.5;

enum class Method {
  central,
  improved,
};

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

// Balloon weight the 2011 menu used for this method. OnSnakeLevelset passed
// k_practical_nu. OnSnakeImprovedlevelset passed k_improved_nu.
inline double default_nu(Method method) {
  return method == Method::improved ? k_improved_nu : k_practical_nu;
}

// Defaults are the values OnSnakeLevelset and OnSelectiontestSetlevelmap used.
// nu is unset until the caller or segment() fills it. effective_nu() uses
// default_nu(method), so Method::improved does not keep the central weight.
// beta already matches the improved menu. The original source spells the
// length weight "lamda"; this API uses lambda.
struct Parameters {
  double mu = 0.04;
  double lambda = 5.0;
  std::optional<double> nu;
  double tau = 5.0;
  double rho = 6.0;
  int iterations = 30;
  int roi_margin = 10;
  Method method = Method::central;
  double beta = k_improved_beta;
};

// nu when the caller set it, otherwise default_nu(method).
inline double effective_nu(const Parameters& params) {
  return params.nu.value_or(default_nu(params.method));
}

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

void image_gradient_magnitude(const std::uint16_t* image, double* gradient, int width,
                              int height);
void edge_indicator(const double* gradient, double* edge, int width, int height);

// Unit-spacing central differences, matching EdgeIndicator_dx/dy and
// ShapePrior_PartialX/Y without a DeltaX argument. The border is 0.
// OnFileOpen called EdgeIndicator_dx for both edge maps; edge_indicator_dy is
// the y derivative EdgeIndicator_dy actually computes.
void edge_indicator_dx(const double* edge, double* dx, int width, int height);
void edge_indicator_dy(const double* edge, double* dy, int width, int height);
void shape_prior_partial_x(const double* prior, double* dx, int width, int height);
void shape_prior_partial_y(const double* prior, double* dy, int width, int height);

// One iteration of the practical step. phi is updated in place and must hold
// width * height values, as must edge. Width and height below 5 leave the outer
// band unchanged, matching the original loops.
void level_set_step(double mu, double lambda, double nu, double tau, double* phi,
                    const double* edge, int width, int height);

// One iteration of ImprovedLevelSetMethod_Singled. Every buffer holds
// width * height values. Derivatives are inputs, as they were in the original
// (the menu computed them once, before the 30-step loop).
//
// The divergence of the unit normal is cleared to 0 and then filled from one
// pixel inside the border, which is this function's loop. The practical step
// starts two pixels in. The original improved function did not clear that
// buffer, so its border was uninitialized.
//
// The y component of the prior gradient uses prior_dy. The original line
// assigned prior_dx to that component, which drops ShapePrior_PartialY.
void improved_level_set_step(double mu, double lambda, double nu, double tau, double beta,
                             double* phi, const double* edge, const double* edge_dx,
                             const double* edge_dy, const double* prior, const double* prior_dx,
                             const double* prior_dy, int width, int height);

// Build phi on a grid of width by height from a closed polygon.
// Vertices are rounded to the nearest pixel and joined by a 4-connected line
// so the 4-connected interior flood cannot leak through a diagonal gap.
// The original CalContinuousPts2D could leave those gaps.
// Returns false and sets error when the seed does not enclose an interior.
bool initialize_phi(const std::vector<Point2>& seed, int width, int height, double rho,
                    std::vector<double>& phi, std::string& error);

std::vector<Point2> zero_level_crossings(const double* phi, int width, int height);

// Crop a margin around the seed, build the edge map, run params.method for
// params.iterations, and return crossings in full-image coordinates.
//
// shape_prior is required for Method::improved and rejected for Method::central.
// It is a phi field in full-image row-major order, the same layout as
// Image::pixels. SetShapePrior copied the previous slice's final phi into this
// role. The field is cropped with the image, and its central differences are
// taken on that crop.
bool segment(const Image& image, const std::vector<Point2>& seed, const Parameters& params,
             SegmentOutput& output, std::string& error,
             const std::vector<double>* shape_prior = nullptr);

// Closed circle as a seed polygon. The repeated closing vertex is not stored.
// samples <= 0 chooses a spacing of about one pixel on the circumference.
std::vector<Point2> sample_circle(double cx, double cy, double radius, int samples = 0);

}  // namespace lsm
