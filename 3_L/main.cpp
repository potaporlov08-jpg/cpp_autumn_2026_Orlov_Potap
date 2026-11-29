#include <iostream>
#include <vector>

const int cI1 = 1;
const int cI2 = 2;
const int cI3 = 3;
const int cI4 = 4;
const int cI5 = 5;
const int cI6 = 6;

struct Uzel {
  int val;
  int id;
};
class MinKucha {
  std::vector<Uzel> v_;
  static int Parent(int i) { return (i - 1) / 2; }
  static int Left(int i) { return 2 * i + 1; }
  static int Right(int i) { return 2 * i + 2; }

 public:
  void Push(int val, int id) {
    v_.push_back({val, id});
    SiftUp((int)v_.size() - 1);
  }
  Uzel Pop() {
    Uzel res = v_[0];
    v_[0] = v_.back();
    v_.pop_back();
    if (!v_.empty()) {
      SiftDown(0);
    }
    return res;
  }
  Uzel Top() { return v_[0]; }
  bool Empty() { return v_.empty(); }
  void Clear() { v_.clear(); }

 private:
  void SiftUp(int i) {
    while (i > 0 && v_[Parent(i)].val > v_[i].val) {
      std::swap(v_[Parent(i)], v_[i]);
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
      std::swap(v_[i], v_[s]);
      SiftDown(s);
    }
  }
};
class MaxKucha {
  std::vector<Uzel> v_;
  static int Parent(int i) { return (i - 1) / 2; }
  static int Left(int i) { return 2 * i + 1; }
  static int Right(int i) { return 2 * i + 2; }

 public:
  void Push(int val, int id) {
    v_.push_back({val, id});
    SiftUp((int)v_.size() - 1);
  }
  Uzel Pop() {
    Uzel res = v_[0];
    v_[0] = v_.back();
    v_.pop_back();
    if (!v_.empty()) {
      SiftDown(0);
    }
    return res;
  }
  Uzel Top() { return v_[0]; }
  bool Empty() { return v_.empty(); }
  void Clear() { v_.clear(); }

 private:
  void SiftUp(int i) {
    while (i > 0 && v_[Parent(i)].val < v_[i].val) {
      std::swap(v_[Parent(i)], v_[i]);
      i = Parent(i);
    }
  }
  void SiftDown(int i) {
    int s = i;
    int l = Left(i);
    int r = Right(i);
    if (l < (int)v_.size() && v_[l].val > v_[s].val) {
      s = l;
    }
    if (r < (int)v_.size() && v_[r].val > v_[s].val) {
      s = r;
    }
    if (s != i) {
      std::swap(v_[i], v_[s]);
      SiftDown(s);
    }
  }
};
void CleanMin(MinKucha& kucha, std::vector<int>& del) {
  while (!kucha.Empty() && del[kucha.Top().id] == 0) {
    kucha.Pop();
  }
}
void CleanMax(MaxKucha& kucha, std::vector<int>& del) {
  while (!kucha.Empty() && del[kucha.Top().id] == 0) {
    kucha.Pop();
  }
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);
  int q;
  std::cin >> q;
  MinKucha min_kucha;
  MaxKucha max_kucha;
  std::vector<int> del;
  int x;
  x = 0;
  for (int i = 0; i < q; ++i) {
    int c;
    std::cin >> c;
    if (c == 0) {
      int el;
      std::cin >> el;
      int id = (int)del.size();
      del.push_back(1);
      min_kucha.Push(el, id);
      max_kucha.Push(el, id);
      x += 1;
      std::cout << "ok" << "\n";
    } else if (c == cI1) {
      if (x == 0) {
        std::cout << "error" << "\n";
      } else {
        CleanMin(min_kucha, del);
        Uzel uzel = min_kucha.Pop();
        del[uzel.id] = 0;
        x -= 1;
        std::cout << uzel.val << "\n";
      }
    } else if (c == cI2) {
      if (x == 0) {
        std::cout << "error" << "\n";
      } else {
        CleanMin(min_kucha, del);
        std::cout << min_kucha.Top().val << "\n";
      }
    } else if (c == cI3) {
      if (x == 0) {
        std::cout << "error" << "\n";
      } else {
        CleanMax(max_kucha, del);
        Uzel uzel = max_kucha.Pop();
        del[uzel.id] = 0;
        x -= 1;
        std::cout << uzel.val << "\n";
      }
    } else if (c == cI4) {
      if (x == 0) {
        std::cout << "error" << "\n";
      } else {
        CleanMax(max_kucha, del);
        std::cout << max_kucha.Top().val << "\n";
      }
    } else if (c == cI5) {
      std::cout << x << "\n";
    } else if (c == cI6) {
      min_kucha.Clear();
      max_kucha.Clear();
      del.clear();
      x = 0;
      std::cout << "ok" << "\n";
    }
  }
  return 0;
}