#include "lsm/pgm.hpp"

#include <cctype>
#include <fstream>
#include <string>
#include <vector>

namespace lsm {
namespace {

// Skips whitespace and # comments, then reads one token.
// For the header, the byte that ends the token matters: P5 samples begin on
// the next byte. A '#' comment is consumed through its newline, and a CRLF
// pair is treated as one separator so it is not read as a sample.
bool read_header_token(std::istream& in, std::string& token, char& terminator, std::string& error) {
  token.clear();
  terminator = 0;
  char character = 0;
  bool found = false;
  while (in.get(character)) {
    const unsigned char uch = static_cast<unsigned char>(character);
    if (std::isspace(uch)) {
      continue;
    }
    if (character == '#') {
      std::string discarded;
      std::getline(in, discarded);
      continue;
    }
    found = true;
    break;
  }
  if (!found) {
    error = "unexpected end of PGM header";
    return false;
  }

  token.push_back(character);
  while (in.get(character)) {
    const unsigned char uch = static_cast<unsigned char>(character);
    if (character == '#') {
      terminator = character;
      std::string discarded;
      std::getline(in, discarded);
      return true;
    }
    if (std::isspace(uch)) {
      terminator = character;
      if (character == '\r' && in.peek() == '\n') {
        in.get();
      }
      return true;
    }
    token.push_back(character);
  }
  return true;
}

bool read_text_token(std::istream& in, std::string& token, std::string& error) {
  char terminator = 0;
  return read_header_token(in, token, terminator, error);
}

bool parse_int(const std::string& token, int& value, int max_value, bool allow_zero, std::string& error,
               const char* name) {
  if (token.empty() || token.size() > 9) {
    error = std::string("invalid PGM ") + name;
    return false;
  }
  int parsed = 0;
  for (char character : token) {
    if (character < '0' || character > '9') {
      error = std::string("invalid PGM ") + name;
      return false;
    }
    parsed = parsed * 10 + (character - '0');
  }
  if (parsed > max_value || (parsed == 0 && !allow_zero)) {
    error = std::string("invalid PGM ") + name;
    return false;
  }
  value = parsed;
  return true;
}

}  // namespace

bool read_pgm(std::istream& in, Image& image, std::string& error) {
  image = Image{};
  std::string token;
  char terminator = 0;
  if (!read_header_token(in, token, terminator, error)) {
    return false;
  }
  if (token != "P2" && token != "P5") {
    error = "PGM magic must be P2 or P5";
    return false;
  }
  const bool binary = token == "P5";

  int width = 0;
  int height = 0;
  int maxval = 0;
  if (!read_header_token(in, token, terminator, error) ||
      !parse_int(token, width, 16384, false, error, "width")) {
    if (error.empty()) {
      error = "invalid PGM width";
    }
    return false;
  }
  if (!read_header_token(in, token, terminator, error) ||
      !parse_int(token, height, 16384, false, error, "height")) {
    if (error.empty()) {
      error = "invalid PGM height";
    }
    return false;
  }
  if (!read_header_token(in, token, terminator, error) ||
      !parse_int(token, maxval, 65535, false, error, "maxval")) {
    if (error.empty()) {
      error = "invalid PGM maxval";
    }
    return false;
  }

  const long long count64 = static_cast<long long>(width) * height;
  Image loaded;
  loaded.width = width;
  loaded.height = height;
  loaded.pixels.resize(static_cast<std::size_t>(count64));

  if (binary) {
    if (terminator == 0) {
      error = "PGM pixel data ended early";
      return false;
    }
    const bool two_bytes = maxval > 255;
    for (long long index = 0; index < count64; ++index) {
      int sample = 0;
      if (two_bytes) {
        const int hi = in.get();
        const int lo = in.get();
        if (hi == std::char_traits<char>::eof() || lo == std::char_traits<char>::eof()) {
          error = "PGM pixel data ended early";
          return false;
        }
        sample = (hi << 8) | lo;
      } else {
        sample = in.get();
        if (sample == std::char_traits<char>::eof()) {
          error = "PGM pixel data ended early";
          return false;
        }
      }
      if (sample > maxval) {
        error = "PGM sample exceeds maxval";
        return false;
      }
      loaded.pixels[static_cast<std::size_t>(index)] = static_cast<std::uint16_t>(sample);
    }
  } else {
    for (long long index = 0; index < count64; ++index) {
      int sample = 0;
      if (!read_text_token(in, token, error) ||
          !parse_int(token, sample, maxval, true, error, "sample")) {
        if (error.empty() || error == "unexpected end of PGM header") {
          error = "PGM pixel data ended early";
        }
        return false;
      }
      loaded.pixels[static_cast<std::size_t>(index)] = static_cast<std::uint16_t>(sample);
    }
  }

  image = std::move(loaded);
  return true;
}

bool write_pgm(std::ostream& out, const Image& image, std::string& error) {
  if (image.width <= 0 || image.height <= 0 ||
      static_cast<long long>(image.width) * image.height !=
          static_cast<long long>(image.pixels.size())) {
    error = "image dimensions do not match its pixels";
    return false;
  }

  int maxval = 255;
  for (std::uint16_t sample : image.pixels) {
    if (static_cast<int>(sample) > maxval) {
      maxval = static_cast<int>(sample);
    }
  }

  out << "P5\n" << image.width << ' ' << image.height << '\n' << maxval << '\n';
  if (maxval > 255) {
    for (std::uint16_t sample : image.pixels) {
      const unsigned char bytes[2] = {static_cast<unsigned char>((sample >> 8) & 0xff),
                                      static_cast<unsigned char>(sample & 0xff)};
      out.write(reinterpret_cast<const char*>(bytes), 2);
    }
  } else {
    for (std::uint16_t sample : image.pixels) {
      const unsigned char byte = static_cast<unsigned char>(sample & 0xff);
      out.write(reinterpret_cast<const char*>(&byte), 1);
    }
  }
  if (!out) {
    error = "failed while writing PGM";
    return false;
  }
  return true;
}

bool load_pgm(const std::string& path, Image& image, std::string& error) {
  std::ifstream in(path, std::ios::binary);
  if (!in) {
    error = "cannot read " + path;
    return false;
  }
  return read_pgm(in, image, error);
}

bool save_pgm(const std::string& path, const Image& image, std::string& error) {
  std::ofstream out(path, std::ios::binary);
  if (!out) {
    error = "cannot write " + path;
    return false;
  }
  return write_pgm(out, image, error);
}

}  // namespace lsm
