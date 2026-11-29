#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class DOOTREZKI {
  std::vector<long long> ys_;
  std::vector<long long> c_;
  std::vector<long long> dlini_;
  long long size_;

  void Long(long long i, long long tl, long long tr) {
    if (c_[i] > 0) {
      dlini_[i] = ys_[tr + 1] - ys_[tl];
    } else if (tl == tr) {
      dlini_[i] = 0;
    } else {
      dlini_[i] = dlini_[2 * i] + dlini_[2 * i + 1];
    }
  }

  void Update(long long i, long long tl, long long tr, long long l, long long r,
              long long d) {
    if (l > r) {
      return;
    }
    if (l == tl && r == tr) {
      c_[i] += d;
      Long(i, tl, tr);
      return;
    }
    long long tm = (tl + tr) / 2;
    Update(2 * i, tl, tm, l, std::min(r, tm), d);
    Update(2 * i + 1, tm + 1, tr, std::max(l, tm + 1), r, d);
    Long(i, tl, tr);
  }

 public:
  DOOTREZKI(const std::vector<long long>& ys) {
    ys_ = ys;
    size_ = static_cast<long long>(ys_.size()) - 1;
    if (size_ <= 0) {
      size_ = 0;
      return;
    }
    c_.resize(4 * size_, 0);
    dlini_.resize(4 * size_, 0);
  }

  void Add(long long l, long long r) { Update(1, 0, size_ - 1, l, r - 1, 1); }

  void Remove(long long l, long long r) {
    Update(1, 0, size_ - 1, l, r - 1, -1);
  }

  long long Dlina() {
    if (size_ <= 0) {
      return 0;
    }
    return dlini_[1];
  }
};

struct Pram {
  long long x1;
  long long y1;
  long long x2;
  long long y2;
};

struct Sobitie {
  long long x;
  long long l;
  long long r;
  long long d;
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  long long n;
  std::cin >> n;
  std::vector<Pram> rects;
  for (long long i = 0; i < n; ++i) {
    long long x1;
    long long y1;
    long long x2;
    long long y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 != x2 && y1 != y2) {
      rects.push_back({x1, y1, x2, y2});
    }
  }
  if (rects.empty()) {
    std::cout << 0 << "\n";
    return 0;
  }
  std::vector<long long> ys;
  long long lr = static_cast<long long>(rects.size());
  ys.reserve(2 * lr);
  for (long long i = 0; i < lr; ++i) {
    ys.push_back(rects[i].y1);
    ys.push_back(rects[i].y2);
  }
  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());

  std::vector<Sobitie> sob;
  sob.reserve(2 * lr);
  for (long long i = 0; i < lr; ++i) {
    int li =
        int(std::lower_bound(ys.begin(), ys.end(), rects[i].y1) - ys.begin());
    int ri =
        int(std::lower_bound(ys.begin(), ys.end(), rects[i].y2) - ys.begin());
    sob.push_back({rects[i].x1, li, ri, 1});
    sob.push_back({rects[i].x2, li, ri, -1});
  }
  std::sort(sob.begin(), sob.end(),
            [](const Sobitie& a, const Sobitie& b) { return a.x < b.x; });
  DOOTREZKI do1(ys);
  long long ans = 0;
  long long s = static_cast<long long>(sob.size());
  long long start_x = sob[0].x;
  do1.Add(sob[0].l, sob[0].r);
  for (long long i = 1; i < s; ++i) {
    long long c_x = sob[i].x;
    ans += (c_x - start_x) * do1.Dlina();
    if (sob[i].d == 1) {
      do1.Add(sob[i].l, sob[i].r);
    } else {
      do1.Remove(sob[i].l, sob[i].r);
    }
    start_x = c_x;
  }
  std::cout << ans << "\n";
  return 0;
}