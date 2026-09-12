# NYCU_AntUpTree ICPC Codebook

合併圖論、資料結構、數學、計算幾何與動態規劃模板，以 graph 版型統一排版。A4、雙欄、中線、繁體中文、1-based、閉區間；含超連結目錄，補 1×1 公分方格紙至 25 頁。

編譯：在本目錄執行三次 `xelatex -interaction=nonstopmode -halt-on-error codebook.tex`。需 XeLaTeX、JetBrains Mono NL（JetBrains Mono 無連字版）；中文字體已附授權。

Git 保留完整 `codebook.pdf`、附帶字型與授權、測試程式及驗證紀錄；LaTeX 暫存檔、編譯產物與本機快取由 `.gitignore` 排除。

`graph/` 與 `data_structure/` 保留原始模板；另有 `math/`、`geometry/` 與 `dp/`。個別使用前提見 GRAPH.md、DATA_STRUCTURE.md、MATH.md、GEOMETRY.md 與 DP.md。vBCC 僅計算分量與割點；圓方樹改用獨立的 `BlockCutTree(n, blk)`，原本的 `v.tr` 改為建構後的 `t.tr`。

原始驗證紀錄附於 tests/；新增數學模板的對拍與原模板回歸測試見 tests/math/VALIDATION.md。PDF 維持 25 頁、超連結目錄及方格紙。

雙懶標採 LazySeg：set / add / qry，無取模。重剖 LCA 使用獨立 graph/09_hld_lca.hpp。

一般 Treap 採無旋 FHQ（split / merge），保留重複值計數與原查詢介面。

新增：Miller–Rabin、Pollard rho、矩陣快速冪、Exgcd、廣義 CRT、高斯消去、NTT、FFT、數論分塊。完整 PDF：`codebook.pdf`。

專案規則見 AGENTS.md。編譯環境為 C++23，實作以 C++17 功能為主。新增數學模板的對外陣列一律 1-based；NTT／FFT 內部 transform 的 0-based 例外另有標注。

新增幾何：基礎計算幾何、三角剖分、凸包、動態凸包、旋轉卡尺、半平面交、旋轉掃描線。使用前提與介面見 GEOMETRY.md，對拍紀錄見 tests/geometry/VALIDATION.md。

新增動態規劃：數位 DP（一般成員函數，直接修改轉移與終態判定）、SOS DP（子集合／超集合加總及反轉換）。介面與範例見 DP.md，對拍紀錄見 tests/dp/VALIDATION.md。
