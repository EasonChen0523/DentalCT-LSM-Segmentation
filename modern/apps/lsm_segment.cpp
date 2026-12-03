#include "lsm/level_set.hpp"
#include "lsm/pgm.hpp"

#include <cmath>
#include <cstdlib>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

namespace {

void print_usage(std::ostream& out) {
  out << "Usage:\n"
      << "  lsm-segment --image slice.pgm (--seed seed.txt | --seed-circle cx cy radius)\n"
      << "              --output contour.pts [options]\n"
      << "\n"
      << "Segment one grayscale slice and write unordered zero-level crossings as text\n"
      << "points. --method central (the default) is the 2011 practical step\n"
      << "LevelSetMethod_CenDiffer. --method improved is ImprovedLevelSetMethod_Singled,\n"
      << "the tooth-root routine, and it requires --shape-prior.\n"
      << "\n"
      << "  --image PATH          P2 or P5 PGM, 8-bit or 16-bit grayscale\n"
      << "  --seed PATH           closed polygon, one 'x y' pair per line (# comments allowed)\n"
      << "  --seed-circle CX CY R circle seed in pixel coordinates, instead of --seed\n"
      << "  --output PATH         contour file, one 'x y z' point per line\n"
      << "  --method NAME         central (default) or improved\n"
      << "  --shape-prior PATH    prior phi for --method improved (see below)\n"
      << "  --beta X              shape-prior weight (improved default 0.5)\n"
      << "  --iterations N        evolution steps (default 30)\n"
      << "  --mu X                distance-regularization weight (default 0.04)\n"
      << "  --lambda X            edge length weight (default 5)\n"
      << "  --nu X                balloon weight; positive shrinks the interior\n"
      << "                        (central default 1, improved default 0.5)\n"
      << "  --window LO:HI        map samples from LO..HI onto 0..255, then clamp\n"
      << "  --tau X               time step (default 5)\n"
      << "  --rho X               |phi| inside and outside the seed (default 6)\n"
      << "  --margin N            pixels of context around the seed (default 10)\n"
      << "  --z X                 third coordinate written for every point (default 0)\n"
      << "  --help                show this text\n"
      << "\n"
      << "x and y are pixel coordinates on the input (origin at the top-left, x to the\n"
      << "right, y downward). Points are not ordered into a polygon. The seed should\n"
      << "be a simple closed curve around the object. The centroid of its pixels is\n"
      << "the interior seed, matching the original menu handler.\n"
      << "\n"
      << "The shape-prior file is text. '#' starts a comment. The first two numbers are\n"
      << "width and height, which must match the image, then width*height values in\n"
      << "row-major order (x fastest, y downward). Values are the prior phi. The\n"
      << "SetShapePrior menu copied the previous slice's final phi; derivatives are\n"
      << "computed here. A field of zeros turns the prior term off.\n"
      << "\n"
      << "The 2011 program stored the CT volume as unsigned char and windowed it\n"
      << "to 0-255 (GetGrayValue) before the level-set step. PGM samples are used\n"
      << "as stored, so a 16-bit file is not that input. Pass --window lo:hi to\n"
      << "map that range onto 0-255 (values outside the range clamp) and match\n"
      << "the original 8-bit behaviour.\n";
}

bool parse_double(const char* text, double& value) {
  if (text == nullptr || text[0] == '\0') {
    return false;
  }
  char* end = nullptr;
  value = std::strtod(text, &end);
  return end != text && *end == '\0';
}

bool parse_int(const char* text, int& value) {
  if (text == nullptr || text[0] == '\0') {
    return false;
  }
  char* end = nullptr;
  const long parsed = std::strtol(text, &end, 10);
  if (end == text || *end != '\0' || parsed < -100000000L || parsed > 100000000L) {
    return false;
  }
  value = static_cast<int>(parsed);
  return true;
}

bool read_seed_file(const std::string& path, std::vector<lsm::Point2>& points, std::string& error) {
  std::ifstream in(path);
  if (!in) {
    error = "cannot read seed " + path;
    return false;
  }
  std::string line;
  int line_number = 0;
  while (std::getline(in, line)) {
    ++line_number;
    const std::string::size_type hash = line.find('#');
    if (hash != std::string::npos) {
      line.erase(hash);
    }
    std::istringstream row(line);
    double x = 0.0;
    double y = 0.0;
    if (!(row >> x)) {
      if (row.eof()) {
        continue;
      }
      error = "bad seed coordinate on line " + std::to_string(line_number);
      return false;
    }
    if (!(row >> y)) {
      error = "seed line " + std::to_string(line_number) + " needs both x and y";
      return false;
    }
    std::string extra;
    if (row >> extra) {
      error = "seed line " + std::to_string(line_number) + " has extra text";
      return false;
    }
    points.push_back(lsm::Point2{x, y});
  }
  if (points.size() < 3) {
    error = "seed needs at least 3 points";
    return false;
  }
  return true;
}

bool read_shape_prior(const std::string& path, int image_width, int image_height,
                      std::vector<double>& values, std::string& error) {
  std::ifstream in(path);
  if (!in) {
    error = "cannot read shape prior " + path;
    return false;
  }
  std::string cleaned;
  std::string line;
  while (std::getline(in, line)) {
    const std::string::size_type hash = line.find('#');
    if (hash != std::string::npos) {
      line.erase(hash);
    }
    cleaned.append(line);
    cleaned.push_back('\n');
  }
  if (!in.eof()) {
    error = "cannot read shape prior " + path;
    return false;
  }

  std::istringstream rows(cleaned);
  std::string width_token;
  std::string height_token;
  if (!(rows >> width_token >> height_token)) {
    error = "shape prior must start with width and height";
    return false;
  }
  int width = 0;
  int height = 0;
  if (!parse_int(width_token.c_str(), width) || !parse_int(height_token.c_str(), height)) {
    error = "shape prior width and height must be integers";
    return false;
  }
  if (width != image_width || height != image_height) {
    error = "shape prior dimensions do not match the image";
    return false;
  }

  const std::size_t count = static_cast<std::size_t>(width) * static_cast<std::size_t>(height);
  values.clear();
  values.reserve(count);
  double value = 0.0;
  while (rows >> value) {
    if (!std::isfinite(value)) {
      error = "shape prior contains a non-finite value";
      return false;
    }
    values.push_back(value);
    if (values.size() > count) {
      error = "shape prior has too many values";
      return false;
    }
  }
  if (rows.bad()) {
    error = "cannot read shape prior " + path;
    return false;
  }
  rows.clear();
  rows >> std::ws;
  if (!rows.eof()) {
    error = "shape prior has trailing text";
    return false;
  }
  if (values.size() != count) {
    error = "shape prior has too few values";
    return false;
  }
  return true;
}

bool write_pts(const std::string& path, const std::vector<lsm::Point2>& points, double z,
               std::string& error) {
  std::ofstream out(path);
  if (!out) {
    error = "cannot write " + path;
    return false;
  }
  out.setf(std::ios::fmtflags(0), std::ios::floatfield);
  // Significant digits, not digits after the decimal point. 6 digits drops
  // the fraction once a coordinate reaches 1000.
  out.precision(10);
  for (const lsm::Point2& point : points) {
    out << point.x << ' ' << point.y << ' ' << z << '\n';
  }
  if (!out) {
    error = "failed while writing " + path;
    return false;
  }
  return true;
}

struct Options {
  std::string image_path;
  std::string seed_path;
  std::string output_path;
  std::string shape_prior_path;
  bool use_circle = false;
  double circle_x = 0.0;
  double circle_y = 0.0;
  double circle_radius = 0.0;
  double z = 0.0;
  bool nu_given = false;
  bool beta_given = false;
  bool window_given = false;
  double window_lo = 0.0;
  double window_hi = 0.0;
  lsm::Parameters params;
  bool help = false;
};

bool parse_args(int argc, char** argv, Options& options, std::string& error) {
  for (int i = 1; i < argc; ++i) {
    const std::string arg = argv[i];
    auto require_value = [&](const char* name) -> const char* {
      if (i + 1 >= argc) {
        error = std::string(name) + " needs a value";
        return nullptr;
      }
      return argv[++i];
    };

    if (arg == "--help" || arg == "-h") {
      options.help = true;
      return true;
    }
    if (arg == "--image") {
      const char* value = require_value("--image");
      if (value == nullptr) {
        return false;
      }
      options.image_path = value;
    } else if (arg == "--seed") {
      const char* value = require_value("--seed");
      if (value == nullptr) {
        return false;
      }
      options.seed_path = value;
    } else if (arg == "--output") {
      const char* value = require_value("--output");
      if (value == nullptr) {
        return false;
      }
      options.output_path = value;
    } else if (arg == "--seed-circle") {
      if (i + 3 >= argc) {
        error = "--seed-circle needs cx cy radius";
        return false;
      }
      options.use_circle = true;
      if (!parse_double(argv[++i], options.circle_x) || !parse_double(argv[++i], options.circle_y) ||
          !parse_double(argv[++i], options.circle_radius)) {
        error = "--seed-circle needs three numbers";
        return false;
      }
    } else if (arg == "--method") {
      const char* value = require_value("--method");
      if (value == nullptr) {
        return false;
      }
      const std::string name = value;
      if (name == "central") {
        options.params.method = lsm::Method::central;
      } else if (name == "improved") {
        options.params.method = lsm::Method::improved;
      } else {
        error = "unknown method (use central or improved)";
        return false;
      }
    } else if (arg == "--shape-prior") {
      const char* value = require_value("--shape-prior");
      if (value == nullptr) {
        return false;
      }
      options.shape_prior_path = value;
    } else if (arg == "--beta") {
      const char* value = require_value("--beta");
      if (value == nullptr || !parse_double(value, options.params.beta)) {
        error = "--beta needs a number";
        return false;
      }
      options.beta_given = true;
    } else if (arg == "--iterations") {
      const char* value = require_value("--iterations");
      if (value == nullptr || !parse_int(value, options.params.iterations)) {
        error = "--iterations needs an integer";
        return false;
      }
    } else if (arg == "--mu") {
      const char* value = require_value("--mu");
      if (value == nullptr || !parse_double(value, options.params.mu)) {
        error = "--mu needs a number";
        return false;
      }
    } else if (arg == "--lambda") {
      const char* value = require_value("--lambda");
      if (value == nullptr || !parse_double(value, options.params.lambda)) {
        error = "--lambda needs a number";
        return false;
      }
    } else if (arg == "--nu") {
      const char* value = require_value("--nu");
      double nu = 0.0;
      if (value == nullptr || !parse_double(value, nu)) {
        error = "--nu needs a number";
        return false;
      }
      options.params.nu = nu;
      options.nu_given = true;
    } else if (arg == "--window") {
      const char* value = require_value("--window");
      if (value == nullptr) {
        return false;
      }
      const std::string text = value;
      const std::string::size_type colon = text.find(':');
      const std::string lo_text = colon == std::string::npos ? std::string() : text.substr(0, colon);
      const std::string hi_text =
          colon == std::string::npos ? std::string() : text.substr(colon + 1);
      if (colon == std::string::npos || hi_text.find(':') != std::string::npos ||
          !parse_double(lo_text.c_str(), options.window_lo) ||
          !parse_double(hi_text.c_str(), options.window_hi)) {
        error = "--window needs lo:hi";
        return false;
      }
      if (!(options.window_lo < options.window_hi) || !std::isfinite(options.window_lo) ||
          !std::isfinite(options.window_hi)) {
        error = "--window lo must be less than hi";
        return false;
      }
      options.window_given = true;
    } else if (arg == "--tau") {
      const char* value = require_value("--tau");
      if (value == nullptr || !parse_double(value, options.params.tau)) {
        error = "--tau needs a number";
        return false;
      }
    } else if (arg == "--rho") {
      const char* value = require_value("--rho");
      if (value == nullptr || !parse_double(value, options.params.rho)) {
        error = "--rho needs a number";
        return false;
      }
    } else if (arg == "--margin") {
      const char* value = require_value("--margin");
      if (value == nullptr || !parse_int(value, options.params.roi_margin)) {
        error = "--margin needs an integer";
        return false;
      }
    } else if (arg == "--z") {
      const char* value = require_value("--z");
      if (value == nullptr || !parse_double(value, options.z)) {
        error = "--z needs a number";
        return false;
      }
    } else {
      error = "unknown argument " + arg;
      return false;
    }
  }

  if (options.image_path.empty() || options.output_path.empty()) {
    error = "--image and --output are required";
    return false;
  }
  const bool have_file = !options.seed_path.empty();
  if (options.use_circle && have_file) {
    error = "pass either --seed or --seed-circle, not both";
    return false;
  }
  if (!options.use_circle && !have_file) {
    error = "pass --seed or --seed-circle";
    return false;
  }
  if (options.use_circle && !(options.circle_radius > 0.0)) {
    error = "circle radius must be greater than 0";
    return false;
  }
  if (options.params.method == lsm::Method::improved) {
    // OnSnakeImprovedlevelset used beta = 0.5 when the caller did not override it.
    if (!options.beta_given) {
      options.params.beta = lsm::k_improved_beta;
    }
    if (options.shape_prior_path.empty()) {
      error = "--shape-prior is required with --method improved";
      return false;
    }
  } else if (!options.shape_prior_path.empty()) {
    error = "--shape-prior is only used with --method improved";
    return false;
  } else if (options.beta_given) {
    error = "--beta is only used with --method improved";
    return false;
  }
  // segment() applies the same helper when nu is left unset. Setting it here
  // keeps the value the CLI prints and the value the library runs identical.
  if (!options.nu_given) {
    options.params.nu = lsm::default_nu(options.params.method);
  }
  return true;
}

}  // namespace

int main(int argc, char** argv) {
  Options options;
  std::string error;
  if (!parse_args(argc, argv, options, error)) {
    std::cerr << error << "\n\n";
    print_usage(std::cerr);
    return 1;
  }
  if (options.help) {
    print_usage(std::cout);
    return 0;
  }

  lsm::Image image;
  if (!lsm::load_pgm(options.image_path, image, error)) {
    std::cerr << error << '\n';
    return 1;
  }
  if (options.window_given) {
    const double span = options.window_hi - options.window_lo;
    for (std::uint16_t& sample : image.pixels) {
      double scaled = 255.0 * (static_cast<double>(sample) - options.window_lo) / span;
      if (scaled < 0.0) {
        scaled = 0.0;
      } else if (scaled > 255.0) {
        scaled = 255.0;
      }
      sample = static_cast<std::uint16_t>(std::lround(scaled));
    }
  }

  std::vector<lsm::Point2> seed;
  if (options.use_circle) {
    seed = lsm::sample_circle(options.circle_x, options.circle_y, options.circle_radius);
    if (seed.size() < 3) {
      std::cerr << "could not build a circle seed\n";
      return 1;
    }
  } else if (!read_seed_file(options.seed_path, seed, error)) {
    std::cerr << error << '\n';
    return 1;
  }

  std::vector<double> shape_prior;
  const std::vector<double>* prior_ptr = nullptr;
  if (options.params.method == lsm::Method::improved) {
    if (!read_shape_prior(options.shape_prior_path, image.width, image.height, shape_prior,
                          error)) {
      std::cerr << error << '\n';
      return 1;
    }
    prior_ptr = &shape_prior;
  }

  lsm::SegmentOutput output;
  if (!lsm::segment(image, seed, options.params, output, error, prior_ptr)) {
    std::cerr << error << '\n';
    return 2;
  }
  if (!write_pts(options.output_path, output.crossings, options.z, error)) {
    std::cerr << error << '\n';
    return 1;
  }

  std::cout << "wrote " << output.crossings.size() << " points to " << options.output_path << '\n';
  return 0;
}
