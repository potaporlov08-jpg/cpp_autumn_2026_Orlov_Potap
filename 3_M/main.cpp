#include <iostream>

const int cMinInf = -1000000005;
const int cMaxH = 1005;
const int cMaxN = 1000005;

const int cCmdInsert = 0;
const int cCmdMerge = 1;
const int cCmdDelete = 2;
const int cCmdChangeKey = 3;
const int cCmdGetMin = 4;
const int cCmdExtractMin = 5;

class BinomialKucha;

struct Node {
  Node* parent;
  Node* child;
  Node* next;
  BinomialKucha* heap;
  int val;
  int ind;
  int deg;
};

Node g_pool[cMaxN];
int g_pool_pos = 1;
Node* g_nodes[cMaxN];

class BinomialKucha {
 private:
  Node* head_;
  Node* min_;

  static void SwapInt(int& a, int& b) {
    int t = a;
    a = b;
    b = t;
  }

  static void SwapNode(Node*& a, Node*& b) {
    Node* t = a;
    a = b;
    b = t;
  }

  static Node* MergeTrees(Node* a, Node* b) {
    if (a->val > b->val || (a->val == b->val && a->ind > b->ind)) {
      SwapNode(a, b);
    }
    b->next = a->child;
    a->child = b;
    b->parent = a;
    a->deg += 1;
    return a;
  }

  static Node* MergeList(Node* a, Node* b) {
    if (a == nullptr) {
      return b;
    }
    if (b == nullptr) {
      return a;
    }
    Node* res = nullptr;
    Node* t = nullptr;
    while (a != nullptr && b != nullptr) {
      Node* c;
      if (a->deg < b->deg) {
        c = a;
        a = a->next;
      } else {
        c = b;
        b = b->next;
      }
      if (res == nullptr) {
        res = t = c;
      } else {
        t->next = c;
        t = c;
      }
    }
    if (a != nullptr) {
      t->next = a;
    }
    if (b != nullptr) {
      t->next = b;
    }
    return res;
  }

  void UpdMin() {
    if (head_ == nullptr) {
      min_ = nullptr;
      return;
    }
    Node* c = head_;
    min_ = c;
    while (c != nullptr) {
      if (c->val < min_->val || (c->val == min_->val && c->ind < min_->ind)) {
        min_ = c;
      }
      c = c->next;
    }
  }

 public:
  BinomialKucha() : head_(nullptr), min_(nullptr) {}

  void Insert(int val, int ind, Node* arr[]) {
    Node* node = &g_pool[g_pool_pos++];
    node->val = val;
    node->ind = ind;
    node->deg = 0;
    node->parent = nullptr;
    node->child = nullptr;
    node->next = nullptr;
    node->heap = this;

    arr[ind] = node;

    BinomialKucha a;
    a.head_ = node;
    a.min_ = node;
    MergeKuchi(a);
  }

  void MergeKuchi(BinomialKucha& k) {
    if (&k == this) {
      return;
    }
    if (k.head_ == nullptr) {
      k.min_ = nullptr;
      UpdMin();
      return;
    }
    if (head_ == nullptr) {
      head_ = k.head_;
      k.head_ = nullptr;
      k.min_ = nullptr;

      Node* c = head_;
      while (c != nullptr) {
        c->heap = this;
        c = c->next;
      }
      UpdMin();
      return;
    }

    Node* a = head_;
    Node* b = k.head_;
    head_ = nullptr;
    min_ = nullptr;
    k.head_ = nullptr;
    k.min_ = nullptr;

    Node* m = MergeList(a, b);
    if (m == nullptr) {
      return;
    }

    Node* prev = nullptr;
    Node* c = m;
    Node* nx = c->next;

    while (nx != nullptr) {
      if (c->deg != nx->deg ||
          (nx->next != nullptr && nx->next->deg == c->deg)) {
        prev = c;
        c = nx;
      } else {
        if (c->val < nx->val || (c->val == nx->val && c->ind < nx->ind)) {
          c->next = nx->next;
          c = MergeTrees(c, nx);
        } else {
          if (prev == nullptr) {
            m = nx;
          } else {
            prev->next = nx;
          }
          nx = MergeTrees(nx, c);
          c = nx;
        }
      }
      nx = c->next;
    }

    head_ = m;
    c = head_;
    while (c != nullptr) {
      c->heap = this;
      c = c->next;
    }
    UpdMin();
  }

  void ExtractMin(Node* arr[]) {
    if (head_ == nullptr || min_ == nullptr) {
      return;
    }

    Node* target = min_;

    if (head_ == min_) {
      head_ = min_->next;
    } else {
      Node* prev = head_;
      while (prev->next != min_) {
        prev = prev->next;
      }
      prev->next = min_->next;
    }

    Node* child = target->child;
    Node* rev = nullptr;
    while (child != nullptr) {
      Node* nx = child->next;
      child->next = rev;
      child->parent = nullptr;
      child->heap = this;
      rev = child;
      child = nx;
    }

    arr[target->ind] = nullptr;

    BinomialKucha t;
    t.head_ = rev;
    MergeKuchi(t);
  }

  static void DecreaseKey(Node* node, int nv, Node* arr[]) {
    if (node->val <= nv) {
      return;
    }
    node->val = nv;

    Node* c = node;
    Node* p = c->parent;

    while (p != nullptr &&
           (c->val < p->val || (c->val == p->val && c->ind < p->ind))) {
      SwapInt(c->val, p->val);
      SwapInt(c->ind, p->ind);
      arr[c->ind] = c;
      arr[p->ind] = p;

      c = p;
      p = c->parent;
    }

    Node* root = c;
    while (root->parent != nullptr) {
      root = root->parent;
    }
    if (root->heap != nullptr) {
      root->heap->UpdMin();
    }
  }

  void DeleteNode(Node* node, Node* arr[]) {
    DecreaseKey(node, cMinInf, arr);
    ExtractMin(arr);
  }

  int GetMin() const {
    if (min_ == nullptr) {
      return -1;
    }
    return min_->val;
  }
};

BinomialKucha heaps[cMaxH];
int g_next = 1;

BinomialKucha* GetHeapPtr(Node* node) {
  Node* root = node;
  while (root->parent != nullptr) {
    root = root->parent;
  }
  return root->heap;
}

int main() {
  std::ios::sync_with_stdio(false);
  std::cin.tie(nullptr);

  int n;
  int q;
  if (!(std::cin >> n >> q)) {
    return 0;
  }
  static_cast<void>(n);

  for (int i = 0; i < q; i++) {
    int cmd;
    std::cin >> cmd;

    if (cmd == cCmdInsert) {
      int a;
      int x;
      std::cin >> a >> x;
      heaps[a].Insert(x, g_next, g_nodes);
      g_next++;
    } else if (cmd == cCmdMerge) {
      int a;
      int b;
      std::cin >> a >> b;
      heaps[b].MergeKuchi(heaps[a]);
    } else if (cmd == cCmdDelete) {
      int idx;
      std::cin >> idx;
      if (idx >= 1 && idx < g_next && g_nodes[idx] != nullptr) {
        Node* node = g_nodes[idx];
        BinomialKucha* hp = GetHeapPtr(node);
        hp->DeleteNode(node, g_nodes);
      }
    } else if (cmd == cCmdChangeKey) {
      int idx;
      int x;
      std::cin >> idx >> x;
      if (idx >= 1 && idx < g_next && g_nodes[idx] != nullptr) {
        Node* node = g_nodes[idx];
        BinomialKucha* hp = GetHeapPtr(node);

        if (x < node->val) {
          BinomialKucha::DecreaseKey(node, x, g_nodes);
        } else if (x > node->val) {
          hp->DeleteNode(node, g_nodes);
          hp->Insert(x, idx, g_nodes);
        }
      }
    } else if (cmd == cCmdGetMin) {
      int a;
      std::cin >> a;
      std::cout << heaps[a].GetMin() << "\n";
    } else if (cmd == cCmdExtractMin) {
      int a;
      std::cin >> a;
      heaps[a].ExtractMin(g_nodes);
    }
  }

  return 0;
}