#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

class MergeSortTree {
  std::vector<std::vector<long long>> tree_;
  long long n_;
  long long qx_ = 0;
  long long qy_ = 0;

  static std::vector<long long> Merge(std::vector<long long>& a,
                                      std::vector<long long>& b) {
    long long n = a.size();
    long long m = b.size();
    std::vector<long long> c(n + m);
    long long i = 0;
    long long j = 0;
    while (i < n || j < m) {
      if (j == m || (i < n && a[i] <= b[j])) {
        c[i + j] = a[i];
        i += 1;
      } else {
        c[i + j] = b[j];
        j += 1;
      }
    }
    return c;
  }

  void Build(std::vector<long long>& p, long long i, long long tl,
             long long tr) {
    if (tl == tr) {
      std::vector<long long> k(1);
      k[0] = p[tl];
      tree_[i] = k;
    } else {
      long long tm = (tl + tr) / 2;
      Build(p, 2 * i, tl, tm);
      Build(p, 2 * i + 1, tm + 1, tr);
      std::vector<long long> k;
      k = Merge(tree_[2 * i], tree_[2 * i + 1]);
      tree_[i] = k;
    }
  }

  long long ChislaVUzle(long long i, long long x, long long y) {
    long long xi = std::lower_bound(tree_[i].begin(), tree_[i].end(), x) -
                   tree_[i].begin();
    long long yi = std::upper_bound(tree_[i].begin(), tree_[i].end(), y) -
                   tree_[i].begin();
    return yi - xi;
  }

  long long Zapros(long long i, long long tl, long long tr, long long l,
                   long long r) {
    if (l > r) {
      return 0;
    }
    if (l == tl && r == tr) {
      return ChislaVUzle(i, qx_, qy_);
    }
    long long tm = (tl + tr) / 2;
    long long a = Zapros(2 * i, tl, tm, l, std::min(r, tm));
    long long b = Zapros(2 * i + 1, tm + 1, tr, std::max(l, tm + 1), r);
    return a + b;
  }

 public:
  MergeSortTree(std::vector<long long>& p) {
    n_ = p.size();
    tree_.resize(4 * n_, {});
    if (n_ > 0) {
      Build(p, 1, 0, n_ - 1);
    }
  }

  long long Query(long long l, long long r, long long x, long long y) {
    qx_ = x;
    qy_ = y;
    return Zapros(1, 0, n_ - 1, l, r);
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  long long n;
  long long q;
  std::cin >> n >> q;
  std::vector<long long> p(n);
  for (long long i = 0; i < n; ++i) {
    std::cin >> p[i];
  }
  MergeSortTree do1(p);
  for (long long i = 0; i < q; ++i) {
    long long l;
    long long r;
    long long x;
    long long y;
    std::cin >> l >> r >> x >> y;
    long long ans = do1.Query(l - 1, r - 1, x, y);
    std::cout << ans << "\n";
  }
  return 0;
}