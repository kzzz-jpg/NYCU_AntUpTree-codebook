# 數學模板

C++23 編譯環境，程式碼以 C++17 功能為主（GCC／Clang 的 `__int128` 擴充）。各標頭可獨立 include；直接從 PDF 複製時先貼共同前置，PollardRho 另需 MillerRabin，CRT 另需 Exgcd。矩陣、線性方程式、因數列與多項式係數皆採 1-based，多開第 0 格不用；a[i] 表示 x^(i−1) 的係數。NTT／FFT 內部 transform 因位元反轉採 0-based，此例外僅適用轉換陣列。詳細前提、複雜度與例子收錄於 PDF 的數學章節。

| 模板 | 檔案 | 介面與範圍 |
| --- | --- | --- |
| Miller–Rabin | math/miller_rabin.hpp | `MillerRabin::prime(n)`，完整 uint64_t；固定底數，確定性判定 |
| Pollard rho | math/pollard_rho.hpp | `PollardRho s; s.factor(n)`，n≥1，排序、保留重複因數；隨機化 |
| 矩陣快速冪 | math/matrix.hpp | `Matrix a(n,mod); a.power(e)`，元素先正規化；mod 為正 long long，e 為 uint64_t |
| Exgcd | math/exgcd.hpp | `Exgcd::solve(a,b)` 回傳 128-bit g,x,y；`inverse(a,m)` 無解為 nullopt |
| 廣義 CRT | math/crt.hpp | `CRT s; s.add(a,b)`，不要求互質；成功後 s.r、s.m 為解及週期 |
| 高斯消去 | math/gauss.hpp | `Gauss::solve(a,m)`，增廣矩陣，status=-1/0/1：無解／唯一／無限多解 |
| NTT | math/ntt.hpp | `NTT::multiply(a,b)`，mod=998244353，結果長度≤2^23 |
| FFT | math/fft.hpp | `FFT::multiply(a,b)`，整數卷積，double 計算後四捨五入 |
| 數論分塊 | math/quotient_blocks.hpp | `QuotientBlocks::run(n,f)` 或 `run(n,m,f)`；回呼接收閉區間及商 |

CRT 的每次回傳值都必須檢查：`OK` 成功、`NO_SOLUTION` 目前同餘式不相容、`OVERFLOW` 合併 lcm 超過 LLONG_MAX。失敗不修改狀態；整組同餘式遇到失敗後，不能將剩餘狀態當作整組答案。

Gauss 是有容忍誤差的實數解法，並非有理數或有限域解法；絕對 eps 預設 1e-9，病態或尺度差異大的系統須另處理。FFT 並不保證所有 long long 係數都精確；大係數應拆分或改用多模 NTT。本次 FFT 對拍包括長度≤90、係數絕對值≤10000，以及長度 131072、全 100 的卷積，不將這些測試視為普遍誤差保證。

重現驗證：`bash tests/math/run.sh`。獨立 Python oracle 需要 Python 3 與 SymPy；標頭與 C++ 對拍本身不依賴第三方套件。結果及範圍見 `tests/math/VALIDATION.md`。

索引範例：多項式使用 `vector<int> a(n+1), b(m+1)`（FFT 改為 long long）；`multiply(a,b)` 的有效輸出為 `c[1..n+m-1]`，第 0 格為 0。無有效係數時回傳 `{0}`。`factor(n)` 回傳 `f[1..k]`，`k=f.size()-1`；`factor(1)` 回傳 `{0}`。Gauss 增廣矩陣開 `vector<vector<double>> a(n+1, vector<double>(m+2))`，最後一欄為常數。
