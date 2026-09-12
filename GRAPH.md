# 圖論與樹模板

C++17、1-based、閉區間。16 份核心涵蓋 16 項目；重剖 LCA 與 HLD 各自獨立，vBCC 與圓方樹各自獨立。

## SCC 縮點

`SCC s(n); s.add(u,v); s.build();`。`id[u]` 為分量編號，`grp[c]` 為分量內原點，`dag[c]` 為去重縮點圖。跨分量邊滿足 $id[u]>id[v]$，編號遞減即拓撲序。Tarjan $O(n+m)$；縮點去重另需排序。可重複 build。
原始碼：`src/01_scc.hpp`

## 2SAT

依賴 SCC。`either(x,a,y,b)` 加入 $(x=a)\lor(y=b)$；`imply(x,a,y,b)` 加入 $(x=a)\Rightarrow(y=b)$；`force(x,a)` 固定值。`solve()` 回傳是否有解；有解才讀取 `ans[1..n]`。變數從 1 起，值為 0/1。此版本包含 SCC 縮點去重的排序成本。
原始碼：`src/02_sat.hpp`

## eBCC：橋與邊雙連通分量

無向圖，可重邊、自環、不連通。`add` 回傳從 1 起的邊號；`build()` 後 `br[k]` 判斷橋，`id[u]` 為移除橋後的分量，`tr` 為橋森林。以邊號跳過父邊。時間、空間 $O(n+m)$。
原始碼：`src/03_ebcc.hpp`

## vBCC：割點與點雙連通分量

無向圖，可重邊、不連通；自環忽略。`build()` 後 `cut[u]` 判斷割點；`blk[1..b]` 列出各點雙的原點。橋形成兩點分量；孤立點形成單點分量。時間、空間 $O(n+m)$。
原始碼：`src/04_vbcc.hpp`

## 圓方樹

先執行 `v.build()`，再以 `BlockCutTree t(n,v.blk);` 建構，鄰接表為 `t.tr`。只接收 1-based 分量列表（第 0 格留空），不依賴 VBCC 類別，也不重跑 Tarjan。時間、空間 $O(n+\sum |blk[i]|)$。原點 $1\ldots n$ 為圓點，分量 $i$ 對應方點 $n+i$；每個方點與該分量全部原點相連。非連通輸入得到森林，孤立原點也會接一個單點分量方點。

方點數為 `blk.size()-1`。原圖 $u,v$ 的分隔割點，是圓方樹路徑的內部圓點（排除端點）。需要 LCA 時逐棵處理，或另接虛根並先判斷原圖連通性。方點權值如何維護依題意另定。

原始碼：`graph/04_block_cut_tree.hpp`

## 二分圖最大權匹配

`Hungarian h(n,m)`：左 $n$ 點、右 $m$ 點，各從 1 起。`add(u,v,w)` 加邊；重邊取最大權，缺邊為 `-INF`。

`any()` 求允許不匹配的最大權匹配，回傳總權；`mat[u]=0` 表未匹配。補 $n$ 個虛擬右點，時間 $O(n^2(m+n))$。

`solve()` 求覆蓋全部左點的最大權匹配，時間 $O(n^2m)$；無解回傳 `nullopt`，有解回傳總權與 mat。允許負權；數值與勢能應遠小於 $2^{60}$。
原始碼：`src/05_hungarian.hpp`

## Dinic

`add(u,v,c)` 加有向非負容量邊，回傳正向索引 $k$；\texttt{k^1} 為反向邊。殘餘邊從索引 2 起。`flow(s,t,lim)` 回傳本次新增流量；$s\ne t$。`side(s)` 為殘餘圖可達點，最大流完成後為最小割源側。一般 $O(n^2m)$。總流量須小於預設 INF；限流停止不保證得到最小割。
原始碼：`src/06_dinic.hpp`

## MCMF

`add(u,v,c,w)` 加容量 $c\ge0$、單位費用 $w$ 的有向邊。`flow(s,t,lim)` 回傳本次新增「流量、最小費用」，優先最大化流量直到 lim。

允許負費用，但輸入殘餘圖不可有正容量負環，即使與源點不連通；偵測到會丟例外。超源 Bellman--Ford 初始化勢能，再用 Dijkstra。$A$ 次增廣時間 $O(nm+A(m+n)\log n)$。容量、距離、勢能、乘積與總費用須在 long long 安全範圍內；有限距離小於 INF。
原始碼：`src/07_mcmf.hpp`

## 最小割樹：Gomory--Hu

依賴 Dinic。僅適用無向非負容量圖；`add(u,v,c)` 加無向邊。`build()` 執行 $n-1$ 次最大流，`tr` 是帶權最小割樹。原圖不同兩點的最小割等於樹上路徑最小邊權。

將 tr 加入倍增 LCA，可用 `query(u,v,true).mn` 在 $O(\log n)$ 查詢。原圖不連通會有 0 權邊。每次最大流須小於 Dinic 的 INF。
原始碼：`src/08_gomory_hu.hpp`

## 重剖 LCA

`HLDLCA h(n)`；`h.add(u,v)` 加邊，`h.build(r)` 預處理，`h.lca(u,v)` 查詢。獨立短版，僅保留 LCA 所需資料。

預處理時間、空間 $O(n)$，查詢 $O(\log n)$。根深度為 1。

## 輕重鏈剖分

`in[u]` 為新編號，`rev[i]` 為原點；子樹閉區間為 $[in[u],out[u]]$。

`path(u,v,f,edge)` 對每段閉區間呼叫 `f(l,r)`。預設點權；`edge=true` 將父邊權存於較深端點並排除 LCA。搭配線段樹通常每次路徑操作 $O(\log^2 n)$。

回呼片段沒有依 $u\to v$ 排序，適用總和、極值、可交換更新。矩陣乘法、字串等方向相關操作需另維護正反序。
原始碼：`src/09_hld.hpp`

## 倍增 LCA：路徑點／邊極值

`w[u]` 存點權；`add(u,v,c)` 存邊權；設定完後 `build(r)`。lca、jump 用法同前。

`query(u,v)` 回傳含兩端點的點權 `mn,mx`；第三參數 true 改查邊權。同點邊路徑為空，回傳 `LLONG_MAX, LLONG_MIN`，不可當成 0。建構 $O(n\log n)$，查詢 $O(\log n)$，只支援靜態權值。
原始碼：`src/10_lca.hpp`

## 重心剖分

提供重心樹與啟用點、最近啟用點距離。原樹無權。`build(r)` 後 `p[c]` 為重心樹父點；`anc[u]` 儲存重心祖先與原樹距離。

`mark(u)` 啟用點（可重複）；`query(u)` 查最近距離，尚無啟用點回傳 -1。不支援取消。預處理時間、空間 $O(n\log n)$，單次 $O(\log n)$。
原始碼：`src/11_centroid.hpp`

## 長鏈剖分

以子樹高度選長兒子，附線性 DP：`ans[u]` 為 $u$ 子樹中點數最多的相對深度，平手取最小深度。`build(r)` 後讀 ans；時間、空間 $O(n)$。

`len[u]` 為高度（葉子為 1），`son[u]` 為長兒子。DP 合併當下 `at(u,d)` 為子樹中距離 u 為 d 的點數。長兒子與父點共用陣列，祖先合併會覆寫子節點 at，事後只讀已保存的 ans，不能將 at 當所有節點的永久 DP 表。
原始碼：`src/12_long_chain.hpp`

## LCT

初始化孤立點、點權 0。`link(u,v)` 接邊，成環則 false；`cut(u,v)` 刪直接邊，不存在則 false；`connected` 查連通。

`set(u,w)` 改點權；`add(u,v,d)` 將整條路徑點權加 d；`query(u,v)` 回傳 `sum,mn,mx,sz`。路徑操作前須確保連通。每次攤銷 $O(\log n)$。

邊權可另設邊點連成 $u-e-v$；路徑加值與極值需依題意調整原點的計數與聚合貢獻。本版維護所有節點的點權，不含子樹聚合。
原始碼：`src/13_lct.hpp`

## ETT：Euler Tour Tree

隱式 Treap 維護歐拉巡迴，每個原點只有一個 self 標記貢獻權值。初始化孤立點、權值 0。`link/cut/connected` 同 LCT；只維護森林。

`set(u,w)` 改單點；`add(u,d)` 對整個連通塊加 d；`sum(u),size(u)` 查連通塊總和、點數，不是路徑操作。斷邊會回收兩個有向邊節點，空間 $O(n)$。隨機優先序，每次更新期望 $O(\log n)$。`reroot` 只改巡迴起點。
原始碼：`src/14_ett.hpp`

## 編譯與驗證

- `all.hpp` 可直接貼入。獨立標頭依賴 `common.hpp`；SAT 另依賴 SCC，GomoryHu 另依賴 Dinic。
- 執行兩次 `xelatex graph_book.tex` 產生含目錄的 25 頁獨立版，尾頁為 1×1 公分方格。
- `chapter.tex` 可合併全書；主文件須有對應前置套件與 `src/` 路徑。
- `g++ -std=c++17 -O2 tests/test.cpp -o test && ./test` 執行固定種子對拍。
- 中文字體為 Noto Serif CJK TC，授權在 `fonts/OFL.txt`；程式字體為 DejaVu Sans Mono。

數值須避免溢位。靜態樹輸入須為非空樹；遞迴需注意深鏈堆疊。
