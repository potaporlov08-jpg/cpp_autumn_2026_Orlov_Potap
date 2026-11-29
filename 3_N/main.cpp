#include <iostream>
#include <utility>
#include <vector>

struct Node {
  long long l, r, len;
  bool free;
  bool active;
  int prev, next;
};

struct Item {
  long long len, l;
  int idx;
};

bool Better(const Item& a, const Item& b) {
  if (a.len != b.len) {
    return a.len > b.len;
  }
  return a.l < b.l;
}

class MaxHeap {
  std::vector<Item> h_;

  void SiftUp(int i) {
    while (i > 0) {
      int p = (i - 1) / 2;
      if (Better(h_[i], h_[p])) {
        std::swap(h_[i], h_[p]);
        i = p;
      } else {
        break;
      }
    }
  }

  void SiftDown(int i) {
    int n = static_cast<int>(h_.size());
    while (true) {
      int l = 2 * i + 1;
      int r = 2 * i + 2;
      int best = i;
      if (l < n && Better(h_[l], h_[best])) {
        best = l;
      }
      if (r < n && Better(h_[r], h_[best])) {
        best = r;
      }
      if (best == i) {
        break;
      }
      std::swap(h_[i], h_[best]);
      i = best;
    }
  }

 public:
  void Push(const Item& x) {
    h_.push_back(x);
    SiftUp(static_cast<int>(h_.size()) - 1);
  }

  void Pop() {
    if (h_.empty()) {
      return;
    }
    h_[0] = h_.back();
    h_.pop_back();
    if (!h_.empty()) {
      SiftDown(0);
    }
  }

  Item Top() const { return h_[0]; }

  bool Empty() const { return h_.empty(); }
};

class Allocator {
  std::vector<Node> nodes_;
  MaxHeap heap_;
  std::vector<int> alloc_;

  void CleanHeap() {
    while (!heap_.Empty()) {
      Item cur = heap_.Top();
      const Node& nd = nodes_[cur.idx];
      if (!nd.active || !nd.free || nd.len != cur.len || nd.l != cur.l) {
        heap_.Pop();
      } else {
        break;
      }
    }
  }

  int AddNode(long long l, long long r, bool is_free) {
    int idx = static_cast<int>(nodes_.size());
    nodes_.push_back({l, r, r - l + 1, is_free, true, -1, -1});
    return idx;
  }

 public:
  explicit Allocator(long long n, int q) : alloc_(q + 1, -1) {
    nodes_.reserve(2 * q + 1);
    int root = AddNode(1, n, true);
    heap_.Push({n, 1, root});
  }

  long long Allocate(long long x, int i) {
    CleanHeap();
    if (heap_.Empty() || heap_.Top().len < x) {
      return -1;
    }
    Item cur = heap_.Top();
    heap_.Pop();
    int u = cur.idx;
    long long l = nodes_[u].l;
    long long r = nodes_[u].r;
    int old_prev = nodes_[u].prev;
    int old_next = nodes_[u].next;
    nodes_[u].active = false;
    long long alloc_r = l + x - 1;
    int a = AddNode(l, alloc_r, false);
    if (alloc_r < r) {
      int b = AddNode(alloc_r + 1, r, true);
      nodes_[a].prev = old_prev;
      nodes_[a].next = b;
      nodes_[b].prev = a;
      nodes_[b].next = old_next;
      if (old_prev != -1) {
        nodes_[old_prev].next = a;
      }
      if (old_next != -1) {
        nodes_[old_next].prev = b;
      }
      heap_.Push({nodes_[b].len, nodes_[b].l, b});
    } else {
      nodes_[a].prev = old_prev;
      nodes_[a].next = old_next;
      if (old_prev != -1) {
        nodes_[old_prev].next = a;
      }
      if (old_next != -1) {
        nodes_[old_next].prev = a;
      }
    }
    alloc_[i] = a;
    return l;
  }

  void Deallocate(int req) {
    int a = alloc_[req];
    if (a == -1) {
      return;
    }
    long long left = nodes_[a].l;
    long long right = nodes_[a].r;
    int prev = nodes_[a].prev;
    int next = nodes_[a].next;
    nodes_[a].active = false;
    int left_outer = prev;
    if (prev != -1 && nodes_[prev].active && nodes_[prev].free) {
      left = nodes_[prev].l;
      left_outer = nodes_[prev].prev;
      nodes_[prev].active = false;
    }
    int right_outer = next;
    if (next != -1 && nodes_[next].active && nodes_[next].free) {
      right = nodes_[next].r;
      right_outer = nodes_[next].next;
      nodes_[next].active = false;
    }
    int m = AddNode(left, right, true);
    nodes_[m].prev = left_outer;
    nodes_[m].next = right_outer;
    if (left_outer != -1) {
      nodes_[left_outer].next = m;
    }
    if (right_outer != -1) {
      nodes_[right_outer].prev = m;
    }
    heap_.Push({nodes_[m].len, nodes_[m].l, m});
    alloc_[req] = -1;
  }
};

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  long long n;
  int q;
  std::cin >> n >> q;

  Allocator allocator(n, q);

  for (int i = 1; i <= q; ++i) {
    long long k;
    std::cin >> k;
    if (k > 0) {
      std::cout << allocator.Allocate(k, i) << '\n';
    } else {
      allocator.Deallocate(static_cast<int>(-k));
    }
  }
  return 0;
}