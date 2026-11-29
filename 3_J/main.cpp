#include <iostream>
#include <string>
#include <vector>

struct Uzel {
  long long val;
  int id;
};

class Kucha {
 private:
  std::vector<Uzel> v_;
  std::vector<int> p_;

  static int Parent(int i) { return (i - 1) / 2; }
  static int Left(int i) { return 2 * i + 1; }
  static int Right(int i) { return 2 * i + 2; }

  void SwapElement(int i, int j) {
    std::swap(v_[i], v_[j]);
    p_[v_[i].id] = i;
    p_[v_[j].id] = j;
  }

  void SiftUp(int i) {
    while (i > 0 && v_[Parent(i)].val > v_[i].val) {
      SwapElement(Parent(i), i);
      i = Parent(i);
    }
  }

  void SiftDown(int i) {
    int s = i;
    int l = Left(i);
    int r = Right(i);

    if (l < (int)v_.size() && v_[l].val < v_[s].val) {
      s = l;
    }
    if (r < (int)v_.size() && v_[r].val < v_[s].val) {
      s = r;
    }
    if (s != i) {
      SwapElement(i, s);
      SiftDown(s);
    }
  }

 public:
  Kucha() = default;

  void Insert(long long val, int id) {
    v_.push_back({val, id});
    if (id >= (int)p_.size()) {
      p_.resize(id + 1, -1);
    }
    p_[id] = v_.size() - 1;
    SiftUp(v_.size() - 1);
  }

  void ExtractMin() {
    if (v_.empty()) {
      return;
    }
    int mi_id = v_[0].id;
    SwapElement(0, v_.size() - 1);
    v_.pop_back();
    p_[mi_id] = -1;

    if (!v_.empty()) {
      SiftDown(0);
    }
  }

  long long GetMin() { return v_[0].val; }

  void DecreaseKey(int id, long long d) {
    int ind = p_[id];
    v_[ind].val -= d;
    SiftUp(ind);
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(nullptr);

  Kucha x;
  int n;
  std::cin >> n;

  for (int i = 1; i <= n; ++i) {
    std::string s;
    std::cin >> s;

    if (s == "insert") {
      long long k;
      std::cin >> k;
      x.Insert(k, i);
    } else if (s == "getMin") {
      std::cout << x.GetMin() << "\n";
    } else if (s == "extractMin") {
      x.ExtractMin();
    } else if (s == "decreaseKey") {
      int idx;
      long long k;
      std::cin >> idx >> k;
      x.DecreaseKey(idx, k);
    }
  }

  return 0;
}