#include "lsm/level_set.hpp"
#include "lsm/pgm.hpp"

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
      << "Segment one grayscale slice with the 2011 central-difference level-set step\n"
      << "and write unordered zero-level crossings as text points.\n"
      << "\n"
      << "  --image PATH          P2 or P5 PGM, 8-bit or 16-bit grayscale\n"
      << "  --seed PATH           closed polygon, one 'x y' pair per line (# comments allowed)\n"
      << "  --seed-circle CX CY R circle seed in pixel coordinates, instead of --seed\n"
      << "  --output PATH         contour file, one 'x y z' point per line\n"
      << "  --iterations N        evolution steps (default 30)\n"
      << "  --mu X                distance-regularization weight (default 0.04)\n"
      << "  --lambda X            edge length weight (default 5)\n"
      << "  --nu X                balloon weight; positive shrinks the interior (default 1)\n"
      << "  --tau X               time step (default 5)\n"
      << "  --rho X               |phi| inside and outside the seed (default 6)\n"
      << "  --margin N            pixels of context around the seed (default 10)\n"
      << "  --z X                 third coordinate written for every point (default 0)\n"
      << "  --help                show this text\n"
      << "\n"
      << "x and y are pixel coordinates on the input (origin at the top-left, x to the\n"
      << "right, y downward). Points are not ordered into a polygon. The seed should\n"
      << "be a simple closed curve around the object. The centroid of its pixels is\n"
      << "the interior seed, matching the original menu handler.\n";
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

bool write_pts(const std::string& path, const std::vector<lsm::Point2>& points, double z,
               std::string& error) {
  std::ofstream out(path);
  if (!out) {
    error = "cannot write " + path;
    return false;
  }
  out.setf(std::ios::fmtflags(0), std::ios::floatfield);
  out.precision(6);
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
  bool use_circle = false;
  double circle_x = 0.0;
  double circle_y = 0.0;
  double circle_radius = 0.0;
  double z = 0.0;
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
      if (value == nullptr || !parse_double(value, options.params.nu)) {
        error = "--nu needs a number";
        return false;
      }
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

  lsm::SegmentOutput output;
  if (!lsm::segment(image, seed, options.params, output, error)) {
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
