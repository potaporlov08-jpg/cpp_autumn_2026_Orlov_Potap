#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class FenvikFenvikov {
  long long n_;
  std::vector<long long> xs_;
  std::vector<std::vector<long long>> ys_;
  std::vector<std::vector<long long>> fen_;

  static void InUpdate(std::vector<long long>& f, long long pos, long long d) {
    long long sf = static_cast<long long>(f.size());
    for (long long i = pos; i < sf; i = i | (i + 1)) {
      f[i] += d;
    }
  }

  static long long InSum(const std::vector<long long>& f, long long pos) {
    if (pos < 0) {
      return 0;
    }
    long long ans = 0;
    for (long long i = pos; i >= 0; i = (i & (i + 1)) - 1) {
      ans += f[i];
    }
    return ans;
  }

 public:
  FenvikFenvikov(std::vector<std::pair<long long, long long>>& points,
                 long long s) {
    xs_.reserve(s);
    for (long long i = 0; i < s; ++i) {
      xs_.push_back(points[i].first);
    }
    std::sort(xs_.begin(), xs_.end());
    xs_.erase(std::unique(xs_.begin(), xs_.end()), xs_.end());
    n_ = static_cast<long long>(xs_.size());
    ys_.resize(n_);
    for (long long i = 0; i < s; ++i) {
      long long xi = static_cast<long long>(
          std::lower_bound(xs_.begin(), xs_.end(), points[i].first) -
          xs_.begin());
      for (long long j = xi; j < n_; j = j | (j + 1)) {
        ys_[j].push_back(points[i].second);
      }
    }
    fen_.resize(n_);
    for (long long i = 0; i < n_; ++i) {
      std::sort(ys_[i].begin(), ys_[i].end());
      ys_[i].erase(std::unique(ys_[i].begin(), ys_[i].end()), ys_[i].end());
      fen_[i].resize(ys_[i].size());
    }
  }

  void Add(long long x, long long y, long long d) {
    long long xi = static_cast<long long>(
        std::lower_bound(xs_.begin(), xs_.end(), x) - xs_.begin());
    for (long long i = xi; i < n_; i = i | (i + 1)) {
      long long pos = static_cast<long long>(
          std::lower_bound(ys_[i].begin(), ys_[i].end(), y) - ys_[i].begin());
      InUpdate(fen_[i], pos, d);
    }
  }

  long long Get(long long a, long long b) {
    long long apos =
        static_cast<long long>(std::upper_bound(xs_.begin(), xs_.end(), a) -
                               xs_.begin()) -
        1;
    if (apos < 0) {
      return 0;
    }
    long long ans = 0;
    for (long long i = apos; i >= 0; i = (i & (i + 1)) - 1) {
      long long pos = static_cast<long long>(
                          std::upper_bound(ys_[i].begin(), ys_[i].end(), b) -
                          ys_[i].begin()) -
                      1;
      ans += InSum(fen_[i], pos);
    }
    return ans;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  long long n;
  std::cin >> n;
  std::vector<long long> vx(n);
  std::vector<long long> vy(n);
  std::vector<long long> vw(n);
  std::vector<std::pair<long long, long long>> points(n);
  for (long long i = 0; i < n; ++i) {
    long long x;
    long long y;
    long long w;
    std::cin >> x >> y >> w;
    vx[i] = x;
    vy[i] = y;
    vw[i] = w;
    points[i] = {x, y};
  }
  long long sp = static_cast<long long>(points.size());
  FenvikFenvikov ff(points, sp);
  for (long long i = 0; i < n; ++i) {
    ff.Add(vx[i], vy[i], vw[i]);
  }
  long long q;
  std::cin >> q;
  for (long long i = 0; i < q; ++i) {
    std::string s;
    std::cin >> s;
    if (s == "change") {
      long long ind;
      long long w;
      std::cin >> ind >> w;
      ff.Add(vx[ind - 1], vy[ind - 1], w - vw[ind - 1]);
      vw[ind - 1] = w;
    } else if (s == "get") {
      long long a;
      long long b;
      std::cin >> a >> b;
      std::cout << ff.Get(a, b) << "\n";
    }
  }
  return 0;
}