#include <algorithm>
#include <iostream>
#include <vector>

class FenwickTree {
 private:
  std::vector<long long> f_;
  int n_;

 public:
  explicit FenwickTree(int size) : f_(size + 1, 0), n_(size) {}

  long long PrefixSum(int idx) const {
    long long result = 0;
    for (; idx > 0; idx -= idx & -idx) {
      result += f_[idx];
    }
    return result;
  }

  void Add(int idx, long long delta) {
    for (; idx <= n_; idx += idx & -idx) {
      f_[idx] += delta;
    }
  }
};

struct Event {
  int v;
  int l;
  int r;
  int sign;
  int id;
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<int> pos(n + 1);
  for (int i = 0; i < n; i++) {
    int value;
    std::cin >> value;
    pos[value] = i;
  }

  std::vector<Event> events;
  for (int i = 0; i < q; i++) {
    int l;
    int r;
    int x;
    int y;
    std::cin >> l >> r >> x >> y;
    Event event1 = {y, l, r, 1, i};
    Event event2 = {x - 1, l, r, -1, i};
    events.push_back(event1);
    if (x > 1) {
      events.push_back(event2);
    }
  }
  std::sort(events.begin(), events.end(),
            [](const Event& lhs, const Event& rhs) { return lhs.v < rhs.v; });

  FenwickTree tree(n);

  std::vector<int> ans(q);
  int j = 0;
  for (int v = 1; v <= n; v++) {
    tree.Add(pos[v] + 1, 1);
    while (j < static_cast<int>(events.size()) && events[j].v <= v) {
      ans[events[j].id] += events[j].sign * (tree.PrefixSum(events[j].r) -
                                             tree.PrefixSum(events[j].l - 1));
      j++;
    }
  }

  for (int i = 0; i < q; i++) {
    std::cout << ans[i] << "\n";
  }

  return 0;
}