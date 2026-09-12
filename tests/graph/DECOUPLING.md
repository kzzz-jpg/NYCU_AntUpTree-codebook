# vBCC 與圓方樹解耦驗證

- VBCC 僅求 blk 與 cut；BlockCutTree 僅接收 n 與 1-based blk。
- C++17 編譯既有 test.cpp，全部測試通過，含 1000 組連通性與 SAT 測試。
- 單獨引入圓方樹標頭，以手動分量列表驗證割點共享、孤立點與空圖，通過。
- PDF：25 頁、40 個目錄連結，無 overfull 或缺字警告；已檢視更新章節。
