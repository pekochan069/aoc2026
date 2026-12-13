import std;
import lib;

auto rearrange(const std::string_view program) -> std::vector<std::uint32_t> {
  std::vector<std::uint32_t> integers{};

  for (const char c : program) {
    switch (c) {
    case 'r': {
      integers.push_back(1);
      break;
    }
    case 'o': {
      integers.push_back(2);
      break;
    }
    case 'y': {
      integers.push_back(3);
      break;
    }
    case 'g': {
      integers.push_back(4);
      break;
    }
    case 'b': {
      integers.push_back(5);
      break;
    }
    case 'v': {
      integers.push_back(6);
      break;
    }
    default:
      continue;
    }
  }

  std::sort(integers.begin(), integers.end(),
            [](const std::uint32_t a, const std::uint32_t b) {
              return (a == 1 ? 7 : a) > (b == 1 ? 7 : b);
            });

  return integers;
}

auto solve(const std::string_view program) -> std::uint32_t {
  std::uint32_t cursor = 0;
  std::uint32_t last_char = 1;

  auto rearranged_program = rearrange(program);

  for (const std::uint32_t c : rearranged_program) {
    switch (c) {
    case 1: {
      cursor += 7 - last_char;
      last_char = 1;
      break;
    }
    case 2: {
      std::uint32_t tmp = (7 - last_char) % 6 + 1;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 2;
      break;
    }
    case 3: {
      std::uint32_t tmp = (7 - last_char) % 6 + 2;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 3;
      break;
    }
    case 4: {
      std::uint32_t tmp = (7 - last_char) % 6 + 3;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 4;
      break;
    }
    case 5: {
      std::uint32_t tmp = (7 - last_char) % 6 + 4;
      cursor += tmp > 6 ? tmp - 6 : tmp;
      last_char = 5;
      break;
    }
    case 6: {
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
