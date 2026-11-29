#include <deque>
#include <iostream>
#include <vector>

int main() {
  int n;
  std::cin >> n;
  int s = 0;
  std::deque<int> l;
  std::deque<int> r;
  for (int i = 0; i < n; ++i) {
    char x;
    std::cin >> x;
    if (x == '+') {
      int k;
      std::cin >> k;
      if (s % 2 == 0 && s >= 2) {
        l.push_back(r.front());
        r.pop_front();
        r.push_back(k);
      } else if (s == 0) {
        l.push_back(k);
      } else {
        r.push_back(k);
      }
      s += 1;
    } else if (x == '*') {
      int k;
      std::cin >> k;
      if (s % 2 == 0) {
        l.push_back(k);
      } else {
        r.push_front(k);
      }
      s += 1;
    } else {
      if (s % 2 == 0) {
        std::cout << l.front() << "\n";
        l.pop_front();
        l.push_back(r.front());
        r.pop_front();
      } else {
        std::cout << l.front() << "\n";
        l.pop_front();
      }
      s -= 1;
    }
  }
  return 0;
}