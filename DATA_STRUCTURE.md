# NYCU_AntUpTree — 資料結構 — 雙欄／1-based 版

本版先收錄指定的 16 項資料結構。所有 `.hpp` 均可獨立 include；以 GNU C++17 為基準，也測試 C++23。使用 `bits/stdc++.h` 與 GCC/Clang 的 `__int128` 擴充，並非原生 MSVC 模板。

## 統一約定

- 一般陣列索引為 **1-based**，區間為 **[l,r]**，第 k 小的 k 為 **1-based**。
- 所有傳入的資料陣列（含座標 xs、KD 點集、KTT 的 k 與 b）都開 n+1 格，第 0 格不用；實際資料放在 1..n。座標數值本身可為負數，不需要加 1。
- 所有呼叫需滿足索引、根與區間界限。除支援空結構的 BIT、BIT2D、TimeSeg、KDTree、Treap、Splay、PersistentTreap 外，建構陣列／長度不可為空。
- 合法非空查詢須滿足 1 <= l <= r <= n；對拍亦測試 r=l-1 的空區間（第 k 小與稀疏表不接受空區間）。一般數值用 long long；需自行保證中間運算不溢位。LiChao、KTT、KDTree 距離用 __int128，仍有各項列出的數值範圍。
- 程式碼刻意少註解，使用方法放在本文件與 PDF。各模板無跨檔依賴；時間線段樹所需 RollbackDSU 已放同檔。
- KTT 暫按 Kinetic Tournament Tree；在線相異元素為靜態陣列的在線查詢，KD tree 為靜態版，平衡樹用途見下表。

序列插入 `insert(i,v)` 表示插在第 i 個元素前，`i=1` 插到開頭、`i=n+1` 插到尾端。可持久化版本的 root 參數放最前面。`split(root,k)` 的 k 仍是切出前 k 個元素的**數量**。內部節點編號 0 代表空節點，前綴版本 rt[0] 代表空前綴，與輸入資料從 1 開始不衝突。

```cpp
int n = 3;
vector<long long> a(n + 1);
a[1] = 10; a[2] = 20; a[3] = 30;
RangeKth s(a);
cout << s.kth(1, 3, 2); // 20
```

## 收錄範圍

| 項目 | 檔案 | 介面重點 |
|---|---|---|
| 雙懶標線段樹 | `data_structure/lazy_seg.hpp` | `LazySeg s(a)` |
| 動態開點線段樹 | `data_structure/dynamic_seg.hpp` | `DynamicSeg s(-1000000000LL,1000000000LL)` |
| 可持久化線段樹 | `data_structure/persistent_seg.hpp` | `PersistentSeg s(n)` |
| 區間第 k 小 | `data_structure/range_kth.hpp` | `RangeKth s(a)` |
| 在線區間相異元素 | `data_structure/range_distinct.hpp` | `RangeDistinct s(a)` |
| 李超線段樹（可插線段） | `data_structure/li_chao.hpp` | `LiChao s(xs)` |
| 時間線段樹 | `data_structure/time_seg.hpp` | `TimeSeg s(T)` |
| 線段樹套樹 | `data_structure/seg_of_seg.hpp` | `SegOfSeg s(a,m)` |
| BIT 上二分搜 | `data_structure/bit.hpp` | `BIT s(n)` |
| 二維 BIT | `data_structure/bit_2d.hpp` | `BIT2D s(n,m)` |
| 稀疏表 | `data_structure/sparse_table.hpp` | `SparseTable s(a)` |
| KTT | `data_structure/ktt.hpp` | `KTT s(k,b)` |
| KD tree | `data_structure/kd_tree.hpp` | `KDTree s(pts)` |
| Treap | `data_structure/treap.hpp` | `Treap s` |
| Splay | `data_structure/splay.hpp` | `Splay s(a)` |
| 可持久化 treap | `data_structure/persistent_treap.hpp` | `PersistentTreap s(a)` |

## 使用方法

### 雙懶標線段樹

區間指定值、區間加與區間和。`set(l,r,v)` 指定，`add(l,r,v)` 加值。輸入至少一個有效元素，總和與懶標須在 long long 內。建構 O(n)，操作 O(log n)，空間 O(n)。

```cpp
LazySeg s(a); s.set(l,r,v); s.add(l,r,v); auto ans=s.qry(l,r);
```

### 動態開點線段樹

初始全零，支援巨大整數座標域的區間加、區間和。`[lo,hi]` 必須非空，`hi-lo+1` 與乘積、總和需在 long long 內。查詢不開點。U=hi-lo+1，操作 O(log U)，q 次更新空間 O(q log U)。

```cpp
DynamicSeg s(-1000000000LL,1000000000LL); s.upd(l,r,v); auto ans=s.qry(l,r);
```

### 可持久化線段樹

單點加、歷史版本區間和。根 `0` 是全零版本，`upd(root,i,v)` 回傳新根，舊根不變；自行用 `vector<int>` 保存各版本。單點賦值可先查舊值再加差。操作 O(log n)，q 次更新空間 O(q log n)。

```cpp
PersistentSeg s(n); int r0=0, r1=s.upd(r0,i,v); auto ans=s.qry(r1,l,r);
```

### 區間第 k 小

靜態陣列主席樹，自動離散化 long long 值。查詢回傳原值，`1 <= k <= r-l+1`，區間不可為空。sigma 為相異值數；建構及空間 O(n log(sigma+1))，查詢 O(log(sigma+1))。不支援修改原陣列。

```cpp
RangeKth s(a); auto ans=s.kth(l,r,k);
```

### 在線區間相異元素

以每個前綴的最後出現位置建立持久化版本，查詢 `[l,r]` 的不同元素數。查詢可依賴前一個答案，無需離線排序；此處「在線」指查詢，原陣列不支援修改。建構及空間 O(n log n)，查詢 O(log n)。

```cpp
RangeDistinct s(a); int ans=s.qry(l,r);
```

### 李超線段樹（可插線段）

維護最小值；直線是 `y=k*x+b`，`segment(L,R,k,b)` 只在座標閉區間 `[L,R]` 生效。建構時收集所有會查詢的 x，插線端點不必在 xs 內。回傳 __int128，無覆蓋線回傳 `LiChao::inf`。建構 O(M log M)，整線 O(log M)，線段 O(log² M)，查詢 O(log M)，空間 O(M)。保守要求 |k|、|b|、|x| <= 10^18。

```cpp
LiChao s(xs); s.add(k,b); s.segment(L,R,k,b); auto ans=s.qry(x);
```

### 時間線段樹

已附可回滾 DSU，可直接用於離線動態連通性。`add(l,r,u,v)` 表示邊在時間 `[l,r]` 存在，`run` 依序走訪時間點，callback 中可用 `find` 與 `cc`（連通分量數）。DSU 不做路徑壓縮。需先自行用 map 整理每條邊的生存區間；重複邊用計數器處理 0↔1 轉換，未刪除者右端為 T；時間與頂點編號皆為 1..T、1..n，若邊在時間 r 刪除則生存區間右端為 r-1。E 個生存區間總時間 O(E log(T+1) log(n+1)+T)，另計 callback；空間 O(n+T+E log(T+1))。

```cpp
TimeSeg s(T); RollbackDSU d(n); s.add(l,r,u,v);
s.run(d, [&](int tm, const RollbackDSU& cur) { /* answer at tm */ });
```

### 線段樹套樹

外層位置線段樹、內層動態值域線段樹。輸入 `vector<int>`，值域 `[1,m]`；支援單點賦值、區間第 k 小、區間小於 x 的元素數。排名為 `less(l,r,x)+1`，第 k 小回傳離散化編號。可先收集初始值與未來修改值離散化；若原值域已有限且可接受，直接傳 m。操作 O(log n log m)，建構 O(n log n log m)。節點不回收，q 次更新空間上界 O((n+q) log n log m)，常數與記憶體需求較高。

```cpp
SegOfSeg s(a,m); s.set(i,x); int k=s.kth(l,r,rank); int c=s.less(l,r,x);
```

### BIT 上二分搜

單點加、前綴和與區間和。`sum(r)` 為 `[1,r]` 的和；`lower_bound(k)` 找最小 1-based i，使 `[1,i]` 的和 >= k。找不到回傳 n+1，k<=0 回傳 1。二分搜尋時每個點的值必須非負；更新差量本身可以是負值。所有操作 O(log n)，空間 O(n)。

```cpp
BIT s(n); s.add(i,v); auto ans=s.qry(l,r); int i=s.lower_bound(k);
```

### 二維 BIT

稠密二維 BIT，支援單點加、矩形和。`sum(x,y)` 為 `[1,x] × [1,y]`；`qry(xl,xr,yl,yr)` 同樣左閉右閉。操作 O(log n log m)，初始化及空間 O(nm)，不適用於直接配置巨大稀疏座標域。

```cpp
BIT2D s(n,m); s.add(x,y,v); auto ans=s.qry(xl,xr,yl,yr);
```

### 稀疏表

靜態 RMQ 最小值。建構及空間 O(n log n)，查詢 O(1)，區間不可為空。可將兩處 min 換成 max、gcd 等具結合律與冪等性的運算；不可直接換成 sum。

```cpp
SparseTable s(a); auto ans=s.qry(l,r);
```

### KTT

此版 KTT 指 Kinetic Tournament Tree。固定斜率 k[i]、初始值 b[i]；`upd(l,r,dx,dy)` 對每個值加上 `k[i]*dx+dy`，其中 dx 必須是非負整數，dy 可正可負。`qry` 查區間最大值，回傳 __int128。可用 k[i]=i 表示公差非負的區間等差加。固定斜率，不支援斜率修改或時間倒退。建構 O(n)、空間 O(n)、查詢 O(log n)；單次更新最壞 O(n)，以 E 表示整段操作中額外展開的失效節點數，q 次更新的實際總時間 O(q log n+E)。不把單次更新宣稱為 O(log n)。要求所有中間值、累積懶標與乘积絕對值 <2^118。

```cpp
KTT s(k,b); s.upd(l,r,dx,dy); auto ans=s.qry(l,r);
```

### KD tree

靜態二維 KD tree，同時提供最近點距離平方與閉矩形 `[xl,xr] × [yl,yr]` 權重和。點為 `{x,y,w,id}`，id 使用互異非負整數；`nearest(x,y,ban)` 可排除一個 id，沒有合法點回傳 `KDTree::inf`。距離是 __int128，保守要求點與查詢座標絕對值 <=10^18；權重總和在 long long 內。建構期望 O(n log n)，空間 O(n)，最近點／矩形查詢最壞 O(n)，剪枝效果依分布而定。不支援動態插刪點。

```cpp
KDTree s(pts); auto d=s.nearest(x,y); auto ans=s.qry(xl,xr,yl,yr);
```

### Treap

有序多重集合：插入、刪除一份、排名、第 k 小、嚴格前驅 `prev(x)`／後繼 `next(x)`。刪不存在的值不變；前後繼不存在回傳空 optional。排名用 `less(x)+1`，k 從 1 起算。以亂數優先級達到期望 O(log n)，最壞 O(n)；刪除節點不回收，空間按歷史配置節點數計，最壞 O(q)。可傳固定 seed 重現測試。

```cpp
Treap s; s.insert(x); s.erase(x); int r=s.less(x)+1; auto v=s.kth(k);
```

### Splay

隱式鍵序列 Splay，支援在第 i 個位置前插入、區間刪除／翻轉／加值／求和，以及 `at(i)`。內部兩個哨兵已封裝，呼叫者仍使用一般 1-based 位置。建構 O(n)，每次操作攤銷 O(log n)，單次最壞 O(n)。刪除不回收節點，空間 O(n+插入次數)。

```cpp
Splay s(a); s.insert(i,v); s.erase(l,r); s.reverse(l,r); s.upd(l,r,v); auto x=s.qry(l,r);
```

### 可持久化 treap

可持久化序列 Treap，操作與 Splay 對齊。初始根為 `s.rt`；`insert(root,i,v)`、`erase(root,l,r)`、`upd(root,l,r,v)`、`reverse(root,l,r)` 都回傳新根，請自行存版本，不會更新 s.rt。`qry(root,l,r)` 是唯讀、零節點配置。建構 O(n)，更新期望 O(log n) 時間及新節點，查詢期望 O(log n)；空間 O(n+q log n)（期望），極端不平衡時較差。

```cpp
PersistentTreap s(a); int r0=s.rt, r1=s.reverse(r0,l,r); auto ans=s.qry(r1,l,r);
```

## 快速使用

```cpp
#include "data_structure/lazy_seg.hpp"
int main() {
    vector<long long> a = {0, 1, 2, 3};
    LazySeg s(a);
    s.set(1, 3, 4); s.add(1, 3, 1);
    cout << s.qry(1, 3) << '\n'; // 15
}
```

## 驗證與重現

```sh
g++ -std=c++17 -O2 -Wall -Wextra tests/stress.cpp -o stress
./stress 20260911
g++ -std=c++23 -O2 -Wall -Wextra tests/stress.cpp -o stress23
./stress23 42
g++ -std=c++17 -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer tests/stress.cpp -o stress_asan
ASAN_OPTIONS=detect_leaks=0 ./stress_asan 91723
```

`tests/stress.cpp` 對 16 項模板使用暴力容器、排序、掃描或連通標號作為參考，包含任意舊版本分支與唯讀查詢不增節點的檢查。這是本地驗證，尚未提交線上評測。執行環境的 ptrace 使 LeakSanitizer 不可用，因此 sanitizer 執行關閉漏記憶體掃描，保留 AddressSanitizer 與 UndefinedBehaviorSanitizer。

## LaTeX 與 PDF

`codebook.tex` 是可編譯主檔；`chapters.tex` 可單獨收錄進後續總冊，原始碼直接由 `data_structure/` 引入。PDF 的目錄、分類、標題與使用說明均為繁體中文；演算法通用縮寫、程式碼及識別字保留原樣。中文使用思源宋體系列的 Noto Serif CJK TC，程式碼使用 Latin Modern Mono。字型與授權附於 fonts/，可直接編譯。

```sh
xelatex -interaction=nonstopmode -halt-on-error codebook.tex
xelatex -interaction=nonstopmode -halt-on-error codebook.tex
```

A4、模板雙欄且中央有分隔線、無封面、左上角 NYCU_AntUpTree、右上角頁碼與可點目錄。主檔自動補 10 mm × 10 mm 方格紙至恰好 25 頁；若內容超過 25 頁會報錯，需先調整收錄內容。後續演算法可加入章節後重新排版。

KTT 名稱與背景參考：[OI Wiki 原始文件](https://github.com/OI-wiki/OI-wiki/blob/master/docs/ds/kinetic-tournament-tree.md)。本版程式碼自行實作，效能說明採明確的事件計數界限。
