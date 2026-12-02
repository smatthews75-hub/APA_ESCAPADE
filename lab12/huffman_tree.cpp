/*
f 1110001 but i got 1011111
d 10111 but i got 11100
. 111001 but i got 101110
K 1110000 but i got 1011110
, 100100 but i got 100010
r 100011 but i got 100101
*/

#include <bits/stdc++.h>
using namespace std;
typedef long long ll;

// Parse decimal string into integer scaled by 1e12 (exact, no float error).
static ll parseFreq(const string& s) {
    if (s.find('e') != string::npos || s.find('E') != string::npos) {
        return llround(strtold(s.c_str(), nullptr) * 1e12L);
    }
    ll ip = 0; size_t i = 0;
    while (i < s.size() && isspace((unsigned char)s[i])) i++;
    while (i < s.size() && isdigit((unsigned char)s[i])) ip = ip * 10 + (s[i++] - '0');
    ll fp = 0; int digits = 0;
    if (i < s.size() && s[i] == '.') {
        i++;
        while (i < s.size() && isdigit((unsigned char)s[i])) {
            if (digits < 12) { fp = fp * 10 + (s[i] - '0'); digits++; }
            i++;
        }
    }
    while (digits < 12) { fp *= 10; digits++; }
    return ip * 1000000000000LL + fp;
}

int main() {
    string line;
    getline(cin, line);
    int n = atoi(line.c_str());
    vector<string> sym(n);
    vector<ll> fr(n);
    for (int i = 0; i < n; i++) {
        getline(cin, line);
        while (!line.empty() && (line.back() == '\r' || line.back() == '\n')) line.pop_back();
        size_t p = line.rfind(' ');
        sym[i] = line.substr(0, p);       // symbol may itself be a space
        fr[i] = parseFreq(line.substr(p + 1));
    }
    // lexicographic rank of each symbol (byte order == code point order for UTF-8)
    vector<int> ord(n);
    iota(ord.begin(), ord.end(), 0);
    stable_sort(ord.begin(), ord.end(), [&](int a, int b) { return sym[a] < sym[b]; });
    vector<int> rk(n);
    for (int i = 0; i < n; i++) rk[ord[i]] = i;

    int total = 2 * n - 1;
    vector<int> L(total, -1), R(total, -1);
    // (freq, smallest lexicographic rank in subtree, node id)
    typedef tuple<ll, int, int> T;
    priority_queue<T, vector<T>, greater<T>> pq;
    for (int i = 0; i < n; i++) pq.emplace(fr[i], rk[i], i);
    int node = n;
    while (pq.size() > 1) {
        auto [f1, k1, a] = pq.top(); pq.pop();
        auto [f2, k2, b] = pq.top(); pq.pop();
        L[node] = a; R[node] = b;
        pq.emplace(f1 + f2, min(k1, k2), node);
        node++;
    }
    int root = (n > 1) ? node - 1 : 0;
    vector<string> code(n);
    vector<pair<int, string>> st;
    st.push_back({root, ""});
    while (!st.empty()) {
        auto [v, c] = st.back(); st.pop_back();
        if (v < n) { code[v] = c.empty() ? "0" : c; continue; }
        st.push_back({R[v], c + "1"});
        st.push_back({L[v], c + "0"});
    }
    for (int i = 0; i < n; i++) printf("%s %s\n", sym[i].c_str(), code[i].c_str());
}