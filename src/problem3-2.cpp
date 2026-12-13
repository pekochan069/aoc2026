import std;
import lib;

auto solve(const std::vector<std::string> &grid) -> std::uint32_t {
  std::uint32_t squares = 0;
  const std::size_t size = grid.size();

  for (std::size_t square_size = 1; square_size <= size; ++square_size) {
    for (std::size_t i = 0; i < size - square_size; ++i) {
      for (std::size_t j = 0; j < size - square_size; ++j) {
        if (grid[i][j] == '#' && grid[i + square_size][j] == '#' &&
            grid[i][j + square_size] == '#' &&
            grid[i + square_size][j + square_size] == '#') {
          squares += 1;
        }
      }
    }
  }

  return squares;
}

auto main(int argc, char **argv) -> int {
  std::optional<std::ifstream> maybe_ifs = lib::get_ifs(argc, argv);
  if (!maybe_ifs) {
    std::exit(1);
  }
  std::ifstream &ifs = maybe_ifs.value();

  std::vector<std::string> grid{};

  std::string line;
  while (std::getline(ifs, line)) {
    grid.push_back(std::move(line));
  }

  ifs.close();

  std::println("{}", solve(grid));
}