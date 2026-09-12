# 動態規劃模板

`dp/` 的標頭可獨立 include；比賽抄寫時使用共同前置。C++23 編譯環境，實作只需 C++17。所有對外陣列從 1 起、區間為閉區間。

## 數位 DP `digit_dp.hpp`

十進位非負整數計數，使用一般成員函數 `go`、`ok`、`dfs`，題目資訊直接放在 struct 成員中。內附的預設題型是「數字和為 k 的倍數」，包含數字 0。

```cpp
DigitDP dp(7); // 狀態 s 表示數字和 mod 7 = s-1
unsigned long long ans=dp.range(0,1000);
```

換題時直接修改兩個普通成員函數：

```cpp
int go(int s,int v) const {
    return (s-1+v)%n+1;
}
bool ok(int s,bool /*started*/) const {
    return s==1;
}
```

- `DigitDP(n,st)`：n 為狀態數，至少 1，初態 st 預設 1，位於 [1,n]；n≤INT_MAX/2，實際受記憶體限制。
- `go(s,v)`：接上數字 v∈[0,9] 後的新狀態 [1,n]；回傳 0 表示禁止此轉移。改為數值餘數時，可寫 `((s-1)*10+v)%n+1`；複合資訊自行編成狀態並調整 n、st。
- `ok(s,started)`：判定終態是否接受。前導零不呼叫 go，狀態保持 st；首個非零數字之後，零也會照常轉移。
- **數字 0** 不經過任何 go，最後呼叫 `ok(st,false)`；其他整數最後呼叫 `ok(s,true)`。若要排除 0，將參數命名為 started 並要求 started 為 true；若規則需要檢查數字 0 的表示，須在 false 分支處理。
- `count(x)` 計算 [0,x]；x<0 回傳 0。
- `range(l,r)` 計算 [l,r]，要求 0≤l≤r≤2^63−1。
- `dfs` 與 d、f、vis 是內部工作資料，不需在外部呼叫或填入。

回傳 `unsigned long long`，完整 [0,LLONG_MAX] 共 2^63 個整數，仍可精確表示。模板只做每個整數一次的接受／拒絕計數，沒有取模或加權。

go 與 ok 只依狀態、數字及固定題目參數決定結果，查詢期間不得改變規則。每次 count 都重新配置 memo；只有 tight=false 的子問題會快取。需要與位置或長度相關的規則時，將必要資訊編入狀態；前導零不列入實際長度。

D 為十進位位數，至多 19；假設轉移與判定 O(1)，時間 O(10Dn)、空間 O(Dn)，遞迴深度 O(D)。數字陣列 d[1..D]，字串轉換採下標 [0..D−1]。記憶表將狀態與 started 編成 k=2s−(started?0:1)，範圍 [1..2n]，所有 vector 第 0 格不用。

## SOS DP `sos_dp.hpp`

```cpp
int b=3;
vector<long long> f((1<<b)+1);
f[0b101+1]=7; // 集合 {0,2} 的值
SOSDP::run(f,b);            // 子集合加總
SOSDP::run(f,b,false,true); // 子集合反轉換，還原原始 f
SOSDP::run(f,b,true);       // 超集合加總
SOSDP::run(f,b,true,true);  // 超集合反轉換
```

f 的大小必須恰為 2^b+1；f[mask+1] 對應 mask，f[0] 不讀寫。空集合 mask=0 存在 f[1]。mask 是集合表示值，範圍 [0,2^b−1]，位元編號 [0,b−1]，不是 0-based 陣列。

`SOSDP::run(f,b,sup=false,inv=false)` 原地修改：

|sup|inv|結果|
|---|---|---|
|false|false|F[M] = Σ A[S]，S⊆M，包含空集合與 M 本身|
|true|false|F[M] = Σ A[S]，S⊇M，包含 M 本身|
|false|true|子集合 Möbius 反轉換，Σ (−1)^\|M−S\| F[S]，S⊆M|
|true|true|超集合 Möbius 反轉換，Σ (−1)^\|S−M\| F[S]，S⊇M|

反轉換須與原轉換同方向；也可以直接把任意陣列視為 F 求 Möbius 轉換。b=0 只有空集合，四種操作皆不改變陣列。支援 0≤b≤30，但大 b 的陣列可能超出記憶體。

T 需支援 `+=`、`-=`，加法為可交換且可逆的群運算；常用 long long、`__int128` 或自訂模數型別。使用有號整數時所有中間值都必須在型別範圍內；要計算模數答案，請使用會自動正規化加減的型別。時間 O(b·2^b)、額外空間 O(1)，輸入空間 O(2^b)。

## 驗證

`bash tests/dp/run.sh` 執行對拍、C++17 相容性及 ASan/UBSan 檢查。規模與結果見 `tests/dp/VALIDATION.md`。
