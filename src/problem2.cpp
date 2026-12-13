import std;
import lib;

auto solve(const std::string_view program) -> std::uint32_t {
  std::uint32_t cursor = 0;
  std::uint32_t last_char = 1;

  for (const char c : program) {
    switch (c) {
    case 'r': {
      cursor += 7 - last_char;
      last_char = 1;
      break;
    }
    case 'o': {
      std::uint32_t tmp = (7 - last_char) % 6 + 1;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 2;
      break;
    }
    case 'y': {
      std::uint32_t tmp = (7 - last_char) % 6 + 2;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 3;
      break;
    }
    case 'g': {
      std::uint32_t tmp = (7 - last_char) % 6 + 3;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 4;
      break;
    }
    case 'b': {
      std::uint32_t tmp = (7 - last_char) % 6 + 4;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 5;
      break;
    }
    case 'v': {
      std::uint32_t tmp = (7 - last_char) % 6 + 5;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 6;
      break;
    }
    default:
      continue;
    }
  }

  return cursor;
}

auto main(int argc, const char **argv) -> int {
  if (argc != 2) {
    std::println(std::cerr, "Usage: problem2 file_name.txt");
    std::exit(1);
  }

  const std::filesystem::path file_path{argv[1]};

  if (!std::filesystem::exists(file_path)) {
    std::println(std::cerr, "file {} does not exists", file_path.root_path());
    std::exit(1);
  }

  if (!std::filesystem::is_regular_file(file_path)) {
    std::println(std::cerr, "{} is not a file", file_path.root_path());
    std::exit(1);
  }

  std::ifstream ifs{file_path};

  if (!ifs.is_open()) {
    std::println(std::cerr, "cannot open file: {}", file_path.root_path());
    std::exit(1);
  }

  std::string program;

  if (!std::getline(ifs, program)) {
    ifs.close();
    std::println(std::cerr, "cannot read program");
    std::exit(1);
  }

  ifs.close();

  std::println("{}", solve(program));
}
