#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

int LowerIdx(const std::vector<int>& arr, int value) {
  return static_cast<int>(std::lower_bound(arr.begin(), arr.end(), value) -
                          arr.begin());
}

int UpperIdx(const std::vector<int>& arr, int value) {
  return static_cast<int>(std::upper_bound(arr.begin(), arr.end(), value) -
                          arr.begin());
}

class FenwickOfFenwicks {
 private:
  std::vector<int> xs_;
  std::vector<std::vector<int>> ys_;
  std::vector<std::vector<long long>> f_;
  int n_;

 public:
  FenwickOfFenwicks(const std::vector<int>& xs,
                    const std::vector<int>& point_x_idx,
                    const std::vector<int>& point_y)
      : xs_(xs), n_(static_cast<int>(xs.size())) {
    ys_.resize(n_ + 1);
    for (int i = 0; i < static_cast<int>(point_x_idx.size()); i++) {
      for (int j = point_x_idx[i]; j <= n_; j += j & -j) {
        ys_[j].push_back(point_y[i]);
      }
    }
    f_.resize(n_ + 1);
    for (int j = 1; j <= n_; j++) {
      std::sort(ys_[j].begin(), ys_[j].end());
      ys_[j].erase(std::unique(ys_[j].begin(), ys_[j].end()), ys_[j].end());
      f_[j].assign(ys_[j].size() + 1, 0);
    }
  }

  void Add(int x_idx, int y, long long delta) {
    for (int j = x_idx; j <= n_; j += j & -j) {
      for (int k = LowerIdx(ys_[j], y) + 1; k < static_cast<int>(f_[j].size());
           k += k & -k) {
        f_[j][k] += delta;
      }
    }
  }

  long long PrefixSum(int x_cnt, int y) const {
    long long result = 0;
    for (int j = x_cnt; j > 0; j -= j & -j) {
      for (int k = UpperIdx(ys_[j], y); k > 0; k -= k & -k) {
        result += f_[j][k];
      }
    }
    return result;
  }

  int CountLE(int x) const { return UpperIdx(xs_, x); }
};

int main() {
  std::ios_base::sync_with_stdio(false);
  std::cin.tie(0);
  std::cout.tie(0);

  int n;
  std::cin >> n;
  std::vector<int> x(n);
  std::vector<int> y(n);
  std::vector<long long> w(n);
  std::vector<int> xs;
  for (int i = 0; i < n; i++) {
    std::cin >> x[i] >> y[i] >> w[i];
    xs.push_back(x[i]);
  }
  std::sort(xs.begin(), xs.end());
  xs.erase(std::unique(xs.begin(), xs.end()), xs.end());

  std::vector<int> x_idx(n);
  for (int i = 0; i < n; i++) {
    x_idx[i] = LowerIdx(xs, x[i]) + 1;
  }

  FenwickOfFenwicks tree(xs, x_idx, y);
  for (int i = 0; i < n; i++) {
    tree.Add(x_idx[i], y[i], w[i]);
  }

  int q;
  std::cin >> q;
  for (int i = 0; i < q; i++) {
    std::string command;
    std::cin >> command;
    if (command == "get") {
      int a;
      int b;
      std::cin >> a >> b;
      std::cout << tree.PrefixSum(tree.CountLE(a), b) << "\n";
    } else {
      int idx;
      long long new_w;
      std::cin >> idx >> new_w;
      idx--;
      tree.Add(x_idx[idx], y[idx], new_w - w[idx]);
      w[idx] = new_w;
    }
  }

  return 0;
}