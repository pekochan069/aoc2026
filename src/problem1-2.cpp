import std;
import lib;

auto solve(std::vector<std::uint32_t> &items) -> std::optional<std::uint32_t> {
  std::unordered_map<std::uint32_t, std::size_t> count = lib::count(items);

  if (items.size() < 3) {
    return std::nullopt;
  }

  std::vector<std::pair<std::uint32_t, std::size_t>> count_vec(count.begin(),
                                                               count.end());

  return std::ranges::fold_left(
      lib::to_sorted(count_vec,
                     [](const auto &a, const auto &b) {
                       if (a.second != b.second) {
                         return a.second < b.second;
                       } else {
                         return a.first < b.first;
                       }
                     }) |
          std::views::take(3) |
          std::views::transform([](const auto &pair) { return pair.first; }),
      1, std::multiplies{});
}

auto main(int argc, char **argv) -> int {
  if (argc != 2) {
    std::println(std::cerr, "Usage: problem1-2 file_name.txt");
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

  std::vector<std::uint32_t> items{};

  std::string line;
  while (std::getline(ifs, line)) {
    std::uint32_t value = 0;

    auto [ptr, ec] =
        std::from_chars(line.data(), line.data() + line.size(), value);

    if (ec == std::errc{} && ptr == line.data() + line.size()) {
      items.push_back(value);
    } else {
      ifs.close();
      std::println(std::cerr, "invalid value: {}", line);
      std::exit(1);
    }
  }

  ifs.close();

  const auto result = solve(items);

  if (result.has_value()) {
    std::println("{}", result.value());
  } else {
    std::println(std::cerr, "not enough common IDs");
    std::exit(1);
  }
}