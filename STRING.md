# 字串模板

`string/` 的標頭可獨立 include；比賽抄寫時使用共同前置。C++23 編譯環境，實作只需 C++17。

## 索引約定

- 輸入字串採 C++ 標準 `std::string`（STL 例外 0-based：`s[0..n-1]`，可直接配合 `cin >> s`）。
- 所有對外陣列與位置皆採 **1-based**（多開一格，有效位置 `[1..n]` 或 `[1..k]`，第 0 格不用）。
- 1-based 位置 `i` 對應字元 `s[i-1]`；長度 `m` 的匹配起點 `i` 對應閉區間 `[i, i+m-1]`（即 `s.substr(i-1, m)`）。

## KMP `kmp.hpp`

```cpp
auto pi = KMP::prefix(s);        // pi[1..n]
auto pos = KMP::match(text, pat); // pos[1..k]
```

- `prefix(s)`：回傳前綴函數 `pi[1..n]`，`pi[i]` 為前綴 `s[0..i-1]` 的最長真前綴同時為真後綴的長度（`pi[1]=0`）。空字串回傳 `{0}`。
- 最小週期長度為 `n - pi[n]`（若整除 `n` 則為嚴格重複週期）。
- `match(t, p)`：回傳 `p` 在 `t` 中所有（含重疊）出現的 1-based 起始位置 `pos[1..k]`；要求 `p` 非空，無匹配時回傳 `{0}`。
- 不使用分隔字元，支援任意 `char`（含負位元組與 `'\0'`）。
- 時間 $O(|t|+|p|)$，空間 $O(|p|)$（另計輸出）。

## Z 演算法 `z_algo.hpp`

```cpp
auto z = ZAlgo::build(s);         // z[1..n], z[1]=n
auto pos = ZAlgo::match(text, pat); // pos[1..k]
```

- `build(s)`：回傳 `z[1..n]`，`z[i]` 為 `s` 與後綴 `s[i-1..n-1]` 的最長共同前綴長；統一定義 `z[1]=n`，空字串回傳 `{0}`。
- `match(t, p)`：利用 `build(p)` 維護 Z-box 計算 `p` 與每個後綴 `t[i-1..]` 的最長共同前綴，回傳所有出現起點 `pos[1..k]`；要求 `p` 非空，支援任意 `char`。
- 時間 $O(|t|+|p|)$，空間 $O(|p|)$（另計輸出）。

## Aho-Corasick 自動機 `ac_automaton.hpp`

```cpp
AC ac;
int id1 = ac.add("he");
int id2 = ac.add("she");
ac.build();
auto cnt = ac.count(text); // cnt[id1], cnt[id2]
```

- 預設字元集為小寫英文字母（`A=26, B='a'`），若需其他連續字元集可直接修改常數 `A, B`；所有輸入字元須落在 `[B, B+A-1]`。
- 根節點為 `1`，節點 `0` 為虛點。內部轉移陣列 `go[u][c]` 的字元下標 `c` 例外為 0-based `[0..A-1]`。
- `add(s)`：加入非空模式串，回傳 1-based 模式編號 `id`（允許重複插入相同字串，各自對應 `end[id]`）。
- `build()`：於所有 `add` 完成後呼叫一次，建立失配指標 `fail`、補齊完整 DFA 轉移表 `go[u][c]`，並記錄所有非根節點的 BFS 拓撲序 `ord[1..]`（`fail[1]=1`）。`build()` 後不可再 `add()`。
- `count(t)`：將 `t` 跑過自動機後沿 `ord` 逆序在 fail 樹上累加，回傳各模式串在 `t` 中的出現次數 `res[1..m]`（允許重疊）。
- 進行自動機 DP 時，可直接讀取狀態 `1..(int)go.size()-1`、轉移 `go[u][c]` 與順序 `ord[1..]`（順向沿 fail 樹下傳權值／禁止標記）。
- 令 $S$ 為 Trie 總節點數（含根），建構與空間 $O(S\cdot A)$，`count(t)` 時間 $O(|t|+S)$。

## 後綴陣列與 LCP `suffix_array.hpp`

```cpp
SuffixArray sa(s);
// sa.sa[1..n], sa.rk[1..n], sa.lcp[1..n]
```

- 倍增法加計數排序建構後綴陣列，並以 Kasai 演算法計算相鄰後綴 LCP。
- 以 `(unsigned char)s[i-1]+1` 編碼，故以無號位元組字典序比較，支援任意 `char` 值（含 `'\0'` 與非 ASCII 位元組）。空字串回傳僅含第 0 格的陣列。
- `sa[1..n]`：所有非空後綴排序後的 1-based 起點。
- `rk[1..n]`：後綴名次，滿足 `rk[sa[i]] = i`。
- `lcp[1..n]`：`lcp[1] = 0`，`lcp[i] = LCP(sa[i-1], sa[i])`（$2\le i\le n$）。
- 常見應用：
  - 任意兩不同後綴 $i, j$ 的 LCP：對 `lcp` 建稀疏表（`SparseTable`），查詢閉區間 $[\min(rk[i],rk[j])+1,\max(rk[i],rk[j])]$ 的最小值。
  - 相異非空子字串數：$\frac{n(n+1)}{2}-\sum_{i=2}^n \text{lcp}[i]$。
- 時間 $O(n\log n)$，空間 $O(n)$。

## 驗證

`bash tests/string/run.sh` 執行暴力對拍、C++17 / C++23 編譯、ASan/UBSan 與獨立標頭 include 檢查。結果見 `tests/string/VALIDATION.md`。
