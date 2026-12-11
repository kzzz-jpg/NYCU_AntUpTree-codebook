#include <bits/stdc++.h>
#include <cassert>
#include "string/kmp.hpp"
#include "string/z_algo.hpp"
#include "string/ac_automaton.hpp"
#include "string/suffix_array.hpp"
#include "data_structure/sparse_table.hpp"
using namespace std;

static mt19937_64 rng;

static int rnd(int l, int r) {
    return uniform_int_distribution<int>(l, r)(rng);
}

static string rand_str(int n, int alpha, bool raw_bytes = false) {
    string s(n, 'a');
    for (int i = 0; i < n; ++i) {
        if (raw_bytes) s[i] = char(rnd(0, alpha - 1));
        else s[i] = char('a' + rnd(0, alpha - 1));
    }
    return s;
}

static vector<int> brute_prefix(const string& s) {
    int n = s.size();
    vector<int> pi(n + 1);
    for (int i = 1; i <= n; ++i) {
        for (int len = i - 1; len >= 1; --len) {
            if (s.compare(0, len, s, i - len, len) == 0) {
                pi[i] = len;
                break;
            }
        }
    }
    return pi;
}

static vector<int> brute_z(const string& s) {
    int n = s.size();
    vector<int> z(n + 1);
    for (int i = 1; i <= n; ++i) {
        int k = 0;
        while (i - 1 + k < n && s[k] == s[i - 1 + k]) ++k;
        z[i] = k;
    }
    return z;
}

static vector<int> brute_match(const string& t, const string& p) {
    int n = t.size(), m = p.size();
    assert(m >= 1);
    vector<int> pos(1);
    for (int i = 0; i + m <= n; ++i) {
        if (t.compare(i, m, p) == 0) pos.push_back(i + 1);
    }
    return pos;
}

static int brute_lcp(const string& s, int i, int j) {
    int n = s.size(), h = 0;
    while (i - 1 + h < n && j - 1 + h < n && s[i - 1 + h] == s[j - 1 + h]) ++h;
    return h;
}

static bool suffix_less_unsigned(const string& s, int i, int j) {
    int n = s.size();
    int a = i - 1, b = j - 1;
    while (a < n && b < n) {
        unsigned char ca = s[a], cb = s[b];
        if (ca != cb) return ca < cb;
        ++a; ++b;
    }
    return a == n && b < n;
}

static void check_kmp_and_z_single(const string& s) {
    auto pi = KMP::prefix(s);
    auto bpi = brute_prefix(s);
    assert(pi == bpi);
    auto z = ZAlgo::build(s);
    auto bz = brute_z(s);
    assert(z == bz);
}

static void check_sa_single(const string& s, bool check_all_pairs) {
    int n = s.size();
    SuffixArray sa(s);
    assert(sa.n == n);
    assert((int)sa.sa.size() == n + 1);
    assert((int)sa.rk.size() == n + 1);
    assert((int)sa.lcp.size() == n + 1);
    assert(sa.sa[0] == 0 && sa.rk[0] == 0 && sa.lcp[0] == 0);
    if (n == 0) return;

    vector<int> seen(n + 1);
    for (int i = 1; i <= n; ++i) {
        int p = sa.sa[i];
        assert(1 <= p && p <= n);
        assert(!seen[p]);
        seen[p] = 1;
        assert(sa.rk[p] == i);
    }
    assert(sa.lcp[1] == 0);
    for (int i = 2; i <= n; ++i) {
        assert(suffix_less_unsigned(s, sa.sa[i - 1], sa.sa[i]));
        assert(sa.lcp[i] == brute_lcp(s, sa.sa[i - 1], sa.sa[i]));
    }

    if (check_all_pairs && n <= 40) {
        set<string> subs;
        for (int i = 0; i < n; ++i)
            for (int len = 1; i + len <= n; ++len)
                subs.insert(s.substr(i, len));
        long long distinct = 1LL * n * (n + 1) / 2;
        for (int i = 2; i <= n; ++i) distinct -= sa.lcp[i];
        assert(distinct == (long long)subs.size());

        vector<long long> lcp_ll(n + 1);
        for (int i = 1; i <= n; ++i) lcp_ll[i] = sa.lcp[i];
        SparseTable st(lcp_ll);
        for (int i = 1; i <= n; ++i) {
            for (int j = i + 1; j <= n; ++j) {
                int l = min(sa.rk[i], sa.rk[j]) + 1;
                int r = max(sa.rk[i], sa.rk[j]);
                assert(st.qry(l, r) == brute_lcp(s, i, j));
            }
        }
    }
}

static void test_kmp_and_z() {
    // Edge and structured cases
    vector<string> fixed = {
        "", "a", "aa", "ab", "ba", "aaa", "aba", "abba",
        "aaaaaaa", "ababababa", "abaababaabaab", "mississippi", "banana"
    };
    fixed.push_back(string("\0\0a\0\xff\x80\xff\0", 8));
    // Fibonacci strings
    string f1 = "a", f2 = "b";
    for (int i = 0; i < 8; ++i) {
        string f3 = f2 + f1;
        fixed.push_back(f3);
        f1 = f2; f2 = f3;
    }
    // Thue-Morse
    string tm = "a";
    for (int i = 0; i < 6; ++i) {
        string inv = tm;
        for (char& c : inv) c = (c == 'a' ? 'b' : 'a');
        tm += inv;
        fixed.push_back(tm);
    }
    for (const auto& s : fixed) check_kmp_and_z_single(s);

    // Exhaustive binary strings len 0..10
    for (int len = 0; len <= 10; ++len) {
        for (int mask = 0; mask < (1 << len); ++mask) {
            string s(len, 'a');
            for (int i = 0; i < len; ++i)
                if ((mask >> i) & 1) s[i] = 'b';
            check_kmp_and_z_single(s);
        }
    }

    // Match edge cases
    assert(KMP::match("", "a") == vector<int>({0}));
    assert(ZAlgo::match("", "a") == vector<int>({0}));
    assert(KMP::match("a", "aa") == vector<int>({0}));
    assert(ZAlgo::match("a", "aa") == vector<int>({0}));
    assert(KMP::match("aaaa", "aa") == vector<int>({0, 1, 2, 3}));
    assert(ZAlgo::match("aaaa", "aa") == vector<int>({0, 1, 2, 3}));
    assert(KMP::match("aaa", "a") == vector<int>({0, 1, 2, 3}));
    assert(ZAlgo::match("aaa", "a") == vector<int>({0, 1, 2, 3}));
    string bin_t("\0\xff\0\xff\0", 5), bin_p("\0\xff\0", 3);
    assert(KMP::match(bin_t, bin_p) == vector<int>({0, 1, 3}));
    assert(ZAlgo::match(bin_t, bin_p) == vector<int>({0, 1, 3}));

    // Random stress
    vector<int> alphas = {1, 2, 3, 4, 26, 256};
    for (int it = 0; it < 3000; ++it) {
        int a = alphas[rnd(0, (int)alphas.size() - 1)];
        bool raw = (a == 256);
        int n = rnd(0, 120);
        string t = rand_str(n, a, raw);
        check_kmp_and_z_single(t);
        int m = rnd(1, 30);
        string p;
        if (n > 0 && rnd(0, 1) == 0) {
            int l = rnd(0, n - 1);
            int len = rnd(1, min(m, n - l));
            p = t.substr(l, len);
        } else {
            p = rand_str(m, a, raw);
        }
        auto bm = brute_match(t, p);
        auto km = KMP::match(t, p);
        auto zm = ZAlgo::match(t, p);
        assert(km == bm);
        assert(zm == bm);
    }

    // Large linear-time sanity
    string big_t(200000, 'a'), big_p(50000, 'a');
    auto km = KMP::match(big_t, big_p);
    auto zm = ZAlgo::match(big_t, big_p);
    assert((int)km.size() - 1 == 150001);
    assert(km == zm);
    cout << "KMP + ZAlgo: PASS\n";
}

static void verify_ac_structure(const AC& ac, const vector<string>& pats) {
    int nodes = ac.go.size();
    assert(nodes >= 2);
    assert(ac.fail[0] == 0 && ac.fail[1] == 1);
    assert((int)ac.ord.size() == nodes - 1); // dummy 0 + nodes 2..nodes-1
    assert(ac.ord[0] == 0);

    // Reconstruct string represented by each trie node via DFS on original patterns
    vector<string> label(nodes);
    set<string> all_prefixes = {""};
    for (const auto& p : pats) {
        for (int len = 1; len <= (int)p.size(); ++len)
            all_prefixes.insert(p.substr(0, len));
    }
    map<string, int> str_to_node;
    str_to_node[""] = 1;
    for (int id = 1; id < (int)pats.size(); ++id) {
        // Walk from root along DFA: for actual prefixes of pats, go[u][c] is original trie edge
        int u = 1;
        string cur;
        for (char ch : pats[id]) {
            u = ac.go[u][ch - AC::B];
            cur.push_back(ch);
            if (!str_to_node.count(cur)) {
                str_to_node[cur] = u;
                label[u] = cur;
            } else {
                assert(str_to_node[cur] == u);
            }
        }
        assert(ac.end[id] == u);
    }
    assert((int)str_to_node.size() == nodes - 1);

    // Verify topological order and fail links
    vector<int> pos_in_ord(nodes, -1);
    pos_in_ord[1] = 0;
    for (int i = 1; i < (int)ac.ord.size(); ++i) {
        int u = ac.ord[i];
        assert(2 <= u && u < nodes);
        assert(pos_in_ord[u] == -1);
        pos_in_ord[u] = i;
        int f = ac.fail[u];
        assert(1 <= f && f < nodes);
        assert(pos_in_ord[f] != -1 && pos_in_ord[f] < i);
        // Longest proper suffix of label[u] in all_prefixes must equal label[f]
        const string& su = label[u];
        string expected_fail;
        for (int k = 1; k < (int)su.size(); ++k) {
            string suf = su.substr(k);
            if (all_prefixes.count(suf)) {
                expected_fail = suf;
                break;
            }
        }
        assert(label[f] == expected_fail);
    }
}

static void test_ac() {
    // Zero patterns
    {
        AC ac;
        ac.build();
        assert(ac.count("") == vector<int>({0}));
        assert(ac.count("abcdefz") == vector<int>({0}));
    }
    // Classic + duplicate + boundary chars
    {
        AC ac;
        vector<string> pats = {"", "he", "she", "his", "hers", "he", "a", "z", "az", "za", "aaa"};
        for (int i = 1; i < (int)pats.size(); ++i) {
            int id = ac.add(pats[i]);
            assert(id == i);
        }
        ac.build();
        verify_ac_structure(ac, pats);
        string t = "ahishersazaaazhe";
        auto res = ac.count(t);
        assert((int)res.size() == (int)pats.size());
        assert(res[0] == 0);
        for (int i = 1; i < (int)pats.size(); ++i) {
            int expect = (int)brute_match(t, pats[i]).size() - 1;
            assert(res[i] == expect);
        }
        assert(ac.count("") == vector<int>(pats.size(), 0));
    }

    // Random stress tests
    vector<int> alphas = {1, 2, 3, 5, 26};
    for (int it = 0; it < 2000; ++it) {
        int a = alphas[rnd(0, (int)alphas.size() - 1)];
        int n = rnd(0, 150);
        string t = rand_str(n, a);
        int m = rnd(0, 25);
        AC ac;
        vector<string> pats(1);
        for (int i = 1; i <= m; ++i) {
            string p;
            if (i > 1 && rnd(0, 5) == 0) {
                p = pats[rnd(1, i - 1)]; // duplicate pattern
            } else if (n > 0 && rnd(0, 1) == 0) {
                int l = rnd(0, n - 1);
                int len = rnd(1, min(15, n - l));
                p = t.substr(l, len);
            } else {
                p = rand_str(rnd(1, 15), a);
            }
            int id = ac.add(p);
            assert(id == i);
            pats.push_back(p);
        }
        ac.build();
        if (it < 400) verify_ac_structure(ac, pats);
        auto res = ac.count(t);
        assert((int)res.size() == m + 1 && res[0] == 0);
        for (int i = 1; i <= m; ++i) {
            int expect = (int)brute_match(t, pats[i]).size() - 1;
            assert(res[i] == expect);
        }
    }

    // Large performance sanity
    {
        AC ac;
        string big_t = rand_str(200000, 4);
        int m = 1000;
        for (int i = 1; i <= m; ++i) {
            int l = rnd(0, 199900);
            ac.add(big_t.substr(l, rnd(1, 50)));
        }
        ac.build();
        auto res = ac.count(big_t);
        for (int i = 1; i <= m; ++i) assert(res[i] >= 1);
    }
    cout << "AC Automaton: PASS\n";
}

static void test_suffix_array() {
    vector<string> fixed = {
        "", "a", "aa", "ab", "ba", "aaa", "aba", "abba",
        "banana", "mississippi", "aaaaaaa", "abababab",
        "zyxwvutsrqponmlkjihgfedcba", "abcdefghijklmnopqrstuvwxyz"
    };
    fixed.push_back(string("\0", 1));
    fixed.push_back(string("\xff", 1));
    fixed.push_back(string("\xff\x00\x80\x7f\x00\xff\x80", 7));
    for (const auto& s : fixed) check_sa_single(s, true);

    // Exhaustive binary strings len 0..10
    for (int len = 0; len <= 10; ++len) {
        for (int mask = 0; mask < (1 << len); ++mask) {
            string s(len, 'a');
            for (int i = 0; i < len; ++i)
                if ((mask >> i) & 1) s[i] = 'b';
            check_sa_single(s, len <= 8);
        }
    }

    // Random stress across alphabets including full 0..255 bytes
    vector<int> alphas = {1, 2, 3, 4, 26, 256};
    for (int it = 0; it < 2000; ++it) {
        int a = alphas[rnd(0, (int)alphas.size() - 1)];
        bool raw = (a == 256);
        int n = rnd(0, 120);
        string s = rand_str(n, a, raw);
        check_sa_single(s, n <= 35);
    }

    // Large sanity
    {
        string big = rand_str(100000, 4);
        SuffixArray sa(big);
        assert(sa.n == 100000 && sa.lcp[1] == 0);
        for (int i = 1; i <= sa.n; ++i) assert(sa.rk[sa.sa[i]] == i);
        string same(100000, 'a');
        SuffixArray sa2(same);
        for (int i = 1; i <= 100000; ++i) {
            assert(sa2.sa[i] == 100001 - i);
            assert(sa2.lcp[i] == i - 1);
        }
    }
    cout << "SuffixArray + Kasai LCP: PASS\n";
}

int main(int argc, char** argv) {
    uint64_t seed = argc > 1 ? stoull(argv[1]) : 20261211ULL;
    rng.seed(seed);
    cout << "seed=" << seed << "\n";
    test_kmp_and_z();
    test_ac();
    test_suffix_array();
    cout << "ALL STRING TESTS PASS\n";
    return 0;
}
