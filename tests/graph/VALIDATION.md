C++17 隨機對拍全部通過，固定種子 817236。

AddressSanitizer 與 UndefinedBehaviorSanitizer 無錯誤；環境不支援 LeakSanitizer，執行時設 ASAN_OPTIONS=detect_leaks=0。
C++23 all.hpp 語法檢查通過。未執行線上評測或極限规模效能測試。

connectivity: 1000 graphs and SAT instances passed
MCMF: 200 capacitated cyclic graphs passed
flows: 400 min-cut, matching and MCMF instances passed
trees: 300 trees passed
dynamic: 200000 operations passed
ALL PASSED
