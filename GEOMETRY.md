# 計算幾何模板

七項模板對應 `geometry/` 與 `geometry.tex`。所有對外 vector 都配置第 0 格，有效元素從 1 起；多邊形首點不在結尾重複。標頭可獨立 include，抄入比賽程式時，依賴 `basic.hpp` 的模板須先貼 Geo。程式使用 C++17 功能，整數精確運算另使用競賽環境 GCC/Clang 的 `__int128` 擴充。

## 基礎計算幾何 `basic.hpp`

`Geo::P {x,y}` 為 long double 點，提供向量四則、dot、cross、norm2、len、rot。`rot(p,t)` 逆時針轉 t 弧度；`cross(a,b,c)` 是 `(b-a) × (c-a)`。

- `onSeg(p,a,b)`：p 是否位於閉線段，支援 a=b。
- `segInter(a,b,c,d)`：兩閉線段有無交集，含端點接觸、重合與零長度。
- `lineInter(a,b,c,d)`：兩無限直線的交點，平行／重合回傳 nullopt；a≠b、c≠d。
- `project(p,a,b)`：點到無限直線的投影，a≠b。
- `segDist(p,a,b)`：點到閉線段距離，支援零長度。
- `area2(p)`：帶號兩倍面積，逆時針為正。
- `inPoly(p,q)`：簡單多邊形包含查詢，內部 1、邊界 0、外部 -1；亦支援空集合、單點、線段。

面積與包含查詢 O(n)，其餘 O(1)。`eps=1e-10L` 是絕對容忍值，長度、叉積和面積使用同一門檻；輸入尺度差異大、極小圖形或近退化情況需要調整，不提供任意實數輸入的精確保證。排序、相等與去重使用原始座標精確比較，避免 eps 比較器破壞嚴格弱序。

## 三角剖分 `triangulation.hpp`

`auto t=Triangulation::build(p)`；耳切法，輸入為至少三點的簡單多邊形，無洞、無重複點且任三頂點不共線，順時針／逆時針皆可。回傳 t[1..n-2]，每個元素為原輸入頂點編號的 `array<int,3>`，三角形皆逆時針。三個欄位是固定 tuple，例外使用 [0..2]，建議 `auto [a,b,c]=t[i]`。

時間 O(n²)、空間 O(n)。此項是簡單多邊形的三角剖分，不是點集的 Delaunay 三角剖分。程式沒有完整檢查前提；違反前提可能觸發 assert 或產生錯誤結果。

## 凸包 `hull.hpp`

`auto h=Hull::build(p)`：Andrew 單調鏈，時間 O(n log n)、空間 O(n)。回傳逆時針凸包 h[1..m]，首點是字典序最小點，不重複結尾；移除重複點與邊上中間共線點。空集合回傳大小 1 的 vector，全共線只留兩端，全重複只留一點。

## 動態凸包 `dynamic_hull.hpp`

```cpp
DynamicHull h;
h.add({x,y});
bool inside=h.contains({qx,qy});
```

獨立的整數點型別 `DynamicHull::P`。所有插入點與查詢點的座標絕對值至多 10^9，叉積使用 signed 128-bit。僅支援插入、含邊界的包含查詢；不提供刪除操作。可重複插入，支援單點、線段、同 x 點與空集合。空集合查詢回傳 false。

上下凸鏈以 map 維護，其中 hi 存放 y 取負的下凸鏈。add 攤銷 O(log n)，單次最壞 O(n)；contains O(log n)，空間 O(n)，n 是累計插入數。被刪除的鏈節點不再需要恢復，因此可攤銷。

## 旋轉卡尺 `calipers.hpp`

`auto d2=Calipers::diameter2(h)`：求凸包最遠點對的平方距離。h 是逆時針凸包，無中間共線點、無重複首點，可直接接 `Hull::build`。時間 O(m)、額外空間 O(1)，空集合或單點回傳 0；實際距離取 sqrtl(d2)。

## 半平面交 `half_plane.hpp`

```cpp
using L=HalfPlane::L;
vector<L> a(1,L({0,0},{1,0})); // dummy
// 保留 p -> q 左側，含邊界；p != q。
a.emplace_back(p,q);
auto poly=HalfPlane::solve(a,B);
```

輸入半平面 a[1..n]，先按方向排序再以雙端佇列處理。時間 O(n log n)、空間 O(n)。內部 deque 依 STL 慣例從 0 起。

此介面計算原半平面交與 **[-B,B]²** 的交集，B>0 必須由呼叫端指定，沒有隱藏的「無限大」常數。要取得完整原有界交集，須確保其位於裁切框內；不會另外回報原交集是否無界。回傳逆時針 poly[1..m]，空集合或退化為點／線段時回傳大小 1 的 vector；微小面積也可能被 eps 視為退化。方向先正規化，近平行、極大座標、極小面積時仍受浮點誤差限制。

## 旋轉掃描線 `rotating_sweep.hpp`

```cpp
vector<RotatingSweep::P> p(n+1);
// 填入 p[1..n]
RotatingSweep s(p);
s.run([&](int l,int r) {
    // ev[l..r] 同角度事件已整批交換，可讀 s.ord、s.pos。
});
```

整數座標絕對值至多 10^9，點互異且任三點不共線；允許不同點對平行。同方向事件整批處理後才回呼，避免對外暴露同角度只交換一部分的排序。run 每個物件僅能呼叫一次；回呼不得修改 ord、pos、ev。

`ord[1..n]` 儲存按法向量 `(-sin θ,cos θ)` 投影升序的原點編號，`pos[id]` 是反向排名。初始在 θ=0 前的順序為 (y,x) 升序。事件方向為連線在 [0,π) 的代表方向，同投影點在回呼時按沿掃描線方向的投影降序，表示角度剛越過事件。`ev[1..M]` 的每項儲存方向 (x,y) 及原點編號 (a,b)，M=n(n-1)/2；回呼參數 [l,r] 是同角度事件的閉區間。

建構 O(n² log n)、掃描 O(n²) 加回呼成本，空間 O(n²)。若回呼每次掃描整個 ord，總時間可能達 O(n³)。三點共線會需要群組反轉，此版本不支援且不完整驗證此前提。

## 驗證

執行 `bash tests/geometry/run.sh`。獨立 oracle、固定種子與 PDF 檢查記錄見 `tests/geometry/VALIDATION.md`。
