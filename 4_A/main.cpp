#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

struct Fenwick {
  int n;
  std::vector<int> tree;

  Fenwick(int n) : n(n), tree(n + 1, 0) {}

  void Add(int i, int val) {
    for (i++; i <= n; i += i & (-i)) {
      tree[i] ^= val;
    }
  }

  int Query(int i) {
    int res = 0;
    for (i++; i > 0; i -= i & (-i)) {
      res ^= tree[i];
    }
    return res;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int h;
  int w;
  std::cin >> h >> w;

  int n;
  int q;
  std::cin >> n >> q;

  std::vector<std::pair<int, int>> init_points;
  init_points.reserve(n);
  for (int i = 0; i < n; ++i) {
    int x;
    int y;
    std::cin >> x >> y;
    init_points.push_back({x, y});
  }

  std::sort(init_points.begin(), init_points.end());
  init_points.erase(std::unique(init_points.begin(), init_points.end()),
                    init_points.end());

  struct QueryInfo {
    int type;
    int x1;
    int y1;
    int x2;
    int y2;
    int x;
    int y;
  };

  std::vector<QueryInfo> queries(q);
  std::vector<int> xs_needed;
  std::vector<int> ys_needed;

  for (int i = 0; i < q; ++i) {
    std::cin >> queries[i].type;
    if (queries[i].type == 1) {
      int x1;
      int y1;
      int x2;
      int y2;
      std::cin >> x1 >> y1 >> x2 >> y2;
      queries[i].x1 = x1;
      queries[i].y1 = y1;
      queries[i].x2 = x2;
      queries[i].y2 = y2;
      xs_needed.push_back(x1 + 1);
      xs_needed.push_back(x2 + 1);
      ys_needed.push_back(y1 + 1);
      ys_needed.push_back(y2 + 1);
    } else {
      int x;
      int y;
      std::cin >> x >> y;
      queries[i].x = x;
      queries[i].y = y;
      xs_needed.push_back(x);
      ys_needed.push_back(y);
    }
  }

  std::sort(xs_needed.begin(), xs_needed.end());
  xs_needed.erase(std::unique(xs_needed.begin(), xs_needed.end()),
                  xs_needed.end());

  std::sort(ys_needed.begin(), ys_needed.end());
  ys_needed.erase(std::unique(ys_needed.begin(), ys_needed.end()),
                  ys_needed.end());

  auto get_x_idx = [&](int x) -> int {
    return static_cast<int>(std::lower_bound(xs_needed.begin(), xs_needed.end(),
                                             x) -
                            xs_needed.begin());
  };

  auto get_y_idx = [&](int y) -> int {
    return static_cast<int>(std::lower_bound(ys_needed.begin(), ys_needed.end(),
                                             y) -
                            ys_needed.begin());
  };

  Fenwick bit_x(static_cast<int>(xs_needed.size()));
  Fenwick bit_y(static_cast<int>(ys_needed.size()));

  int k = 0;

  for (int i = 0; i < q; ++i) {
    if (queries[i].type == 1) {
      int x1 = queries[i].x1;
      int y1 = queries[i].y1;
      int x2 = queries[i].x2;
      int y2 = queries[i].y2;

      bit_x.Add(get_x_idx(x1 + 1), 1);
      bit_x.Add(get_x_idx(x2 + 1), 1);
      bit_y.Add(get_y_idx(y1 + 1), 1);
      bit_y.Add(get_y_idx(y2 + 1), 1);

      k++;
    } else {
      int x = queries[i].x;
      int y = queries[i].y;

      int cx = bit_x.Query(get_x_idx(x));
      int cy = bit_y.Query(get_y_idx(y));
      bool is_init = std::binary_search(init_points.begin(), init_points.end(),
                                        std::make_pair(x, y));
      int init_val = is_init ? 1 : 0;

      int result = init_val ^ (k % 2) ^ cx ^ cy;

      std::cout << (result != 0 ? "YES" : "NO") << '\n';
    }
  }

  return 0;
}