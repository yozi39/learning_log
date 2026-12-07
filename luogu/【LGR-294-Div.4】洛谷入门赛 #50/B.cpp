#include <bits/stdc++.h>
using namespace std;
using LL = long long;

const int N=0;

int main() {
    LL x, y;
    cin >> x >> y;
    unordered_map<LL, LL> cnt;

    for (LL a = x; a <= y; a++) {
        for (LL d = x; d <= y; d++) {
            cnt[a * d]++;
        }
    }

    LL ans = 0;
    for (auto [product, number] : cnt) {
        ans += number * number;
    }

    cout << ans;
}