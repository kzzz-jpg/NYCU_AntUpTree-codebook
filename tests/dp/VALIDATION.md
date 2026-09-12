# 動態規劃驗證

日期：2026-09-12。執行 `bash tests/dp/run.sh` 可重現。

|模式|種子|結果|
|---|---:|---|
|GCC C++23、O2、Wall/Wextra|20260912|results.txt：全部通過|
|GCC C++17、O2、Wall/Wextra|817236|cpp17-results.txt：全部通過|
|GCC C++23、ASan + UBSan|31415926|sanitizer-results.txt：全部通過|

兩個標頭均通過 C++17 獨立 include 語法檢查。未修改既有演算法。

數位 DP 已改為一般 go／ok／dfs 成員函數，對外介面為 count(x)、range(l,r)。測試先直接驗證正式標頭的預設數字和取模規則；隨機狀態機部分由 make_model.py 在暫存目錄產生測試用規則替身，僅替換 go／ok 並加入測試介面，DFS、快取、count 與 range 均使用正式標頭原文。測試替身的回呼不收錄於模板或 PDF。

每輪驗證內容：

- 正式數位 DP：900 組閉區間暴力對拍、重複查詢與完整 64 位元上界計數。

- 數位 DP：2,000 組隨機有限狀態機，隨機初態、禁止轉移、接受終態及是否接受 0；直接枚舉整數的十進位表示作 oracle，核對前綴、閉區間、單點與重複查詢。
- 數位 DP：1,000 組數字和取模、數值取模、相鄰數字不得相同且不得包含 4 的題型，對拍直接枚舉。
- 數位 DP：負上界、0 的接受／排除、所有轉移禁止、10 的冪次附近、LLONG_MAX 單點與完整 [0,LLONG_MAX] 計數；k=1..40 的大上界模數整除計數另以解析式驗證。完整域答案 2^63 未發生 signed overflow。
- SOS DP：1,500 組 b=0..9 的隨機有正負值陣列；每組四種轉換皆以枚舉所有集合及包含關係直接計算，反轉換 oracle 使用集合大小差的正負號，另檢查往返還原。
- SOS DP：b=18 的全 1 陣列核對子集合數 2^popcount(mask) 及超集合數 2^(b−popcount(mask))；另確認第 0 格不變與 128 位元數值型別。

## PDF

XeLaTeX 連續編譯三次後，執行 `python tests/validate_pdf.py`（需要 PyMuPDF、Pillow），完整結果見 `pdf-validation.txt`。

- 25 頁 A4、繁體中文、雙欄，字體及字級維持原設定。
- 數位 DP 位於第 22–23 頁，SOS DP 位於第 23 頁；最後第 24–25 頁為 1×1 公分方格紙。
- 全 25 頁完成渲染與視覺檢查，新模板另以較高解析度檢查；SOS DP 的使用說明與程式碼保持在同一欄。
- 每頁頁首、頁碼與文字邊界通過檢查；62 個目錄連結有效，新增標題與書籤目的頁相符。
- 方格線實際間距通過 1 公分檢查；無 Overfull、缺字或 LaTeX 警告。

先前 `tests/geometry/VALIDATION.md` 的頁碼與方格頁數是新增 DP 前的歷史結果；目前整本 PDF 請使用 `tests/validate_pdf.py` 檢查。
