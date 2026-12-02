#pragma once

// PGM (P2 ASCII or P5 binary) grayscale I/O.
// Samples are stored as written. They are not rescaled to the full 16-bit range.
// A maxval above 255 is read and written as 16-bit big-endian P5.
// For P5, exactly one whitespace byte after maxval separates the header from
// the raster. The CLI --window flag is a separate rescale, applied after this.

#include "lsm/level_set.hpp"

#include <istream>
#include <ostream>
#include <string>

namespace lsm {

bool read_pgm(std::istream& in, Image& image, std::string& error);
bool write_pgm(std::ostream& out, const Image& image, std::string& error);

bool load_pgm(const std::string& path, Image& image, std::string& error);
bool save_pgm(const std::string& path, const Image& image, std::string& error);

}  // namespace lsm
