#include <algorithm>
#include <iostream>
#include <vector>

struct Event {
  int x;
  int y1;
  int y2;
  int delta;
};

class SegmentTree {
 private:
  std::vector<int> ys_;
  int n_;
  std::vector<int> cnt_;
  std::vector<long long> len_;

  void Update(int v, int tl, int tr, int left, int right, int delta) {
    if (left > right) {
      return;
    }
    if (tl == left && tr == right) {
      cnt_[v] += delta;
    } else {
      int tm = (tl + tr) / 2;
      Update(2 * v, tl, tm, left, std::min(right, tm), delta);
      Update(2 * v + 1, tm + 1, tr, std::max(left, tm + 1), right, delta);
    }
    if (cnt_[v] > 0) {
      len_[v] = ys_[tr + 1] - ys_[tl];
    } else if (tl == tr) {
      len_[v] = 0;
    } else {
      len_[v] = len_[2 * v] + len_[2 * v + 1];
    }
  }

 public:
  explicit SegmentTree(const std::vector<int>& ys)
      : ys_(ys),
        n_(static_cast<int>(ys.size()) - 1),
        cnt_(4 * ys.size(), 0),
        len_(4 * ys.size(), 0) {}

  void Add(int left, int right, int delta) {
    Update(1, 0, n_ - 1, left, right - 1, delta);
  }

  long long Covered() const { return len_[1]; }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n;
  std::cin >> n;
  std::vector<Event> events;
  std::vector<int> ys;
  for (int i = 0; i < n; i++) {
    int x1;
    int y1;
    int x2;
    int y2;
    std::cin >> x1 >> y1 >> x2 >> y2;
    if (x1 == x2 || y1 == y2) {
      continue;
    }
    events.push_back({x1, y1, y2, 1});
    events.push_back({x2, y1, y2, -1});
    ys.push_back(y1);
    ys.push_back(y2);
  }

  if (events.empty()) {
    std::cout << 0 << "\n";
    return 0;
  }

  std::sort(ys.begin(), ys.end());
  ys.erase(std::unique(ys.begin(), ys.end()), ys.end());
  std::sort(events.begin(), events.end(),
            [](const Event& a, const Event& b) { return a.x < b.x; });

  SegmentTree tree(ys);
  long long area = 0;
  int prev_x = events[0].x;
  for (const Event& e : events) {
    area += tree.Covered() * (e.x - prev_x);
    prev_x = e.x;
    int left = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), e.y1) -
                                ys.begin());
    int right = static_cast<int>(std::lower_bound(ys.begin(), ys.end(), e.y2) -
                                 ys.begin());
    tree.Add(left, right, e.delta);
  }

  std::cout << area << "\n";
  return 0;
}