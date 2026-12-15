#include <iostream>
#include <utility>
#include <vector>

class SparseTable {
 private:
  using Pair = std::pair<int, int>;

  int n_;
  std::vector<int> arr_;
  std::vector<int> lg_;
  std::vector<std::vector<Pair>> table_;

  void Add(int idx, Pair* res) const {
    if (idx == -1 || idx == res->first || idx == res->second) {
      return;
    }
    if (res->first == -1 || arr_[idx] < arr_[res->first]) {
      res->second = res->first;
      res->first = idx;
    } else if (res->second == -1 || arr_[idx] < arr_[res->second]) {
      res->second = idx;
    }
  }

  Pair Merge(const Pair& x, const Pair& y) const {
    Pair res(-1, -1);
    Add(x.first, &res);
    Add(x.second, &res);
    Add(y.first, &res);
    Add(y.second, &res);
    return res;
  }

 public:
  explicit SparseTable(const std::vector<int>& arr)
      : n_(static_cast<int>(arr.size())), arr_(arr), lg_(arr.size() + 1, 0) {
    for (int i = 2; i <= n_; i++) {
      lg_[i] = lg_[i / 2] + 1;
    }
    table_.push_back(std::vector<Pair>(n_));
    for (int i = 0; i < n_; i++) {
      table_[0][i] = Pair(i, -1);
    }
    for (int k = 1; (1 << k) <= n_; k++) {
      table_.push_back(std::vector<Pair>(n_ - (1 << k) + 1));
      for (int i = 0; i + (1 << k) <= n_; i++) {
        int j = i + (1 << (k - 1));
        table_[k][i] = Merge(table_[k - 1][i], table_[k - 1][j]);
      }
    }
  }

  int Query(int left, int right) const {
    int k = lg_[right - left + 1];
    int j = right - (1 << k) + 1;
    Pair res = Merge(table_[k][left], table_[k][j]);
    return arr_[res.second];
  }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n;
  int q;
  std::cin >> n >> q;
  std::vector<int> arr(n);
  for (int i = 0; i < n; i++) {
    std::cin >> arr[i];
  }

  SparseTable table(arr);
  for (int i = 0; i < q; i++) {
    int l;
    int r;
    std::cin >> l >> r;
    std::cout << table.Query(l - 1, r - 1) << "\n";
  }

  return 0;
}