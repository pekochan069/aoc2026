export module lib;

import std;

export namespace lib {
auto get_ifs(int argc, char **argv) -> std::optional<std::ifstream> {
  if (argc != 2) {
    std::println(std::cerr, "Usage: problem2 file_name.txt");
    return std::nullopt;
  }

  const std::filesystem::path file_path{argv[1]};

  if (!std::filesystem::exists(file_path)) {
    std::println(std::cerr, "file {} does not exists", file_path.root_path());
    return std::nullopt;
  }

  if (!std::filesystem::is_regular_file(file_path)) {
    std::println(std::cerr, "{} is not a file", file_path.root_path());
    return std::nullopt;
  }

  std::ifstream ifs{file_path};

  if (!ifs.is_open()) {
    std::println(std::cerr, "cannot open file: {}", file_path.root_path());
    return std::nullopt;
  }

  return std::make_optional(std::move(ifs));
}

template <typename T,
          std::strict_weak_order<const T &, const T &> Comp = std::ranges::less>
auto to_sorted(std::vector<T> items, Comp compare_funcion = std::ranges::less{})
    -> std::vector<T> {
  std::sort(items.begin(), items.end(), compare_funcion);
  return items;
}

template <typename T,
          std::strict_weak_order<const T &, const T &> Comp = std::ranges::less>
auto remove_duplicates(std::vector<T> items,
                       Comp compare_funcion = std::ranges::less{})
    -> std::vector<T> {
  std::sort(items.begin(), items.end(), compare_funcion);
  items.erase(std::unique(items.begin(), items.end()), items.end());
  return items;
}

template <typename T>
auto count(const std::vector<T> &items) -> std::unordered_map<T, std::size_t> {
  std::unordered_map<T, std::size_t> counts{};

  for (const auto &v : items) {
    if (counts.contains(v)) {
      counts[v] += 1;
    } else {
      counts[v] = 1;
    }
  }

  return counts;
}

namespace error {
class capacity_exceeded_error : std::exception {
public:
  auto what() const noexcept -> const char * {
    return "Cannot push value to full array";
  }
};
} // namespace error

template <typename T, std::size_t N> struct Array {
  std::size_t capacity = N;
  std::size_t size;
  T data[N];

  Array(const std::initializer_list<T> init) : size{init.size()}, data{init} {}

  auto operator[](const std::size_t at) -> T & { return this->data[at]; }

  auto at(const std::size_t at) -> std::optional<T &> {
    if (at >= this->capacity || at >= this->size) {
      return std::nullopt;
    }

    return std::make_optional(this->data[at]);
  }

  auto push_back(const T &value)
      -> std::expected<std::size_t, error::capacity_exceeded_error> {
    if (this->size == this->capacity) {
      return std::unexpected(error::capacity_exceeded_error{});
    }

    this->data[size] = auto{value};
    this->size += 1;
  }

  auto push_back(T &&value)
      -> std::expected<std::size_t, error::capacity_exceeded_error> {
    if (this->size == this->capacity) {
      return std::unexpected(error::capacity_exceeded_error{});
    }

    this->data[size] = std::move(value);
    this->size += 1;
  }
};

template <typename T, std::size_t N> struct DynamicArray {};
} // namespace lib
