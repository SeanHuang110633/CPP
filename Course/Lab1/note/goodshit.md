這張圖是在介紹 **C++ 快速輸入輸出（Fast I/O）優化技巧**，尤其在競賽或需要高效讀寫的場景中非常實用。下面逐行解釋圖中內容：

---

### 🔧 第一部分：加速 I/O 的三個方法

```cpp
ios::sync_with_stdio(0);
cin.tie(0);
cout.tie(0);
```

#### 1. `ios::sync_with_stdio(0);`

- 預設情況下，`cin` 和 `cout` 會與 C 的 `stdio`（像 `scanf`、`printf`）做同步，以保證兩者可以混用。
- 但這會增加開銷。如果你**只用 C++ 的 I/O（`cin` / `cout`）**，可以將同步關掉，來加速輸出入。

#### 2. `cin.tie(0);`

- 預設情況下，`cin` 會綁定（tie）`cout`，這樣每次 `cin` 都會自動刷新 `cout`，確保輸出的資料被印出。
- 關掉 tie 可以減少 flush 的次數，提升速度。

#### 3. `cout.tie(0);`

- 理論上 `cout` 不需要 tie，這一行實際上影響不大，但為了完整，有些人會加上。

---

### ✨ 第二部分：使用 `\n` 而非 `endl`

```cpp
cout << "Hello" << '\n';  // Good
cout << "Hello" << endl;  // Slower (flushes buffer)
```

- `endl` 會 **換行 + 強制 flush 緩衝區**，比較慢。
- `\n` 只是換行，不會自動 flush，速度更快，推薦使用。

---

### ✅ 總結：寫法建議

若你要寫競程、刷題或大量輸入輸出場景，可以這樣開頭：

```cpp
#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(0);
    cin.tie(0);
    cout.tie(0);

    // your code...
}
```

---

這張圖的主題是 C++ 中「**避免整數溢位（overflow）問題**」的技巧與其限制，適合在競程時使用。以下是逐行解釋：

---

### 📌 程式碼部分說明：

```cpp
#include <bits/stdc++.h>
```

- 這是一個 **GCC 特有的標頭檔**，包含所有 C++ 標準函式庫。
- 很方便，但**不建議在正式開發使用**（跨平台不保證相容，只適合競賽）。

---

```cpp
using namespace std;
```

- 為了省略每次都寫 `std::`，這樣你可以直接寫 `cout`, `vector`, `string` 等。

---

```cpp
#define int long long
```

- 這行是最關鍵的技巧。
- 它把所有的 `int` **替換成** `long long`（通常是 64-bit 整數），避免在大數運算時發生 overflow。
- 注意：

  - **優點**：防止整數溢位（像 `2^31-1` 被爆掉的問題）。
  - **缺點**：運算速度變慢（比 `int` 慢 1.5\~2 倍左右）。
  - ✅ **只適合用在競程、刷 LeetCode、CSES 等小型計時平台**。
  - ❌ **正式專案禁止這種寫法，會影響可讀性和效能**。

---

```cpp
// 2x slower
// please only use in C++ coding problems
```

這是對上面的 `#define int long long` 的警告，提醒你不要在正式環境這樣寫。

---

```cpp
signed main() {
    // ...
}
```

這個有點技巧性的寫法，主要是因為你已經 `#define int long long` 了，如果你寫：

```cpp
int main() {}
```

實際會變成：

```cpp
long long main() {}
```

這是不合法的（因為 `main()` 的回傳型別只能是 `int`），所以你要用：

```cpp
signed main()
```

其中 `signed` 是 `signed int` 的簡寫，不會被替換成 `long long`，這樣才能合法。

---

### ✅ 結論：什麼情況該用這種技巧？

| 使用情境       | 適合使用 `#define int long long`？  |
| -------------- | ----------------------------------- |
| 程式競賽、刷題 | ✅ 可以，簡潔又不易 overflow        |
| 正式專案       | ❌ 禁用，會造成效能與可讀性問題     |
| 教學或練習     | ⚠️ 建議明確寫 `long long`，幫助理解 |

---

如果你想更安全但又不偷懶，也可以只針對容易爆掉的變數寫成：

```cpp
long long sum = 0;
```

---

這張圖是在介紹 **C++ 的迴圈風格進化**，尤其是 C++11 之後引入的 **範圍式 for 迴圈（range-based for loop）**。逐段說明如下：

---

### 🔸 初始化部分

```cpp
vector<int> v = {1, 2, 3, 4, 5};
```

建立一個整數向量 `v`，內容為 `{1, 2, 3, 4, 5}`。

---

### 🧓 傳統寫法（Old style）

```cpp
for(int i = 0; i < v.size(); i++) {
    cout << v[i] << " ";
}
```

- 這是傳統的 index-based 寫法。
- 明確、靈活，可以取得索引值。
- 缺點是：

  - 程式碼冗長。
  - 如果用錯型別或條件容易出錯（例如：忘了 `i++` 或寫成 `<=`）。

---

### ✅ 現代寫法（Modern C++11 起）

```cpp
for(auto x : v) {
    cout << x << " ";
}
```

- **範圍式 for 迴圈**：讓你直接對容器的每個元素操作。
- `auto` 自動判斷 `x` 是什麼型別，這裡是 `int`。
- 這是 **"by value"**，也就是複製元素，不會改變原始容器內容。

---

### 🔧 使用參考（By Reference）可修改原始資料

```cpp
for(auto& x : v) {
    x *= 2;
}
```

- `auto& x` 是 **"by reference"（引用）**，會直接修改 `v` 裡的值。
- 將 `v` 中每個元素乘以 2，結果會變成 `{2, 4, 6, 8, 10}`。

---

### ✅ 使用時機建議

| 需求                       | 寫法                           |
| -------------------------- | ------------------------------ |
| 只要讀取，不修改元素       | `for(auto x : container)`      |
| 要修改原本的元素（原地改） | `for(auto& x : container)`     |
| 需要索引（位置）           | `for(int i = 0; i < ...; i++)` |

---

如果你用的是 C++11 之後，**範圍式 for loop** 幾乎都是推薦寫法，除非你需要用到索引。

需要我幫你補充 `const auto&` 的寫法嗎？對讀取大型資料結構更有效率。

---

### 快速冪的資源

還得是老鐵
https://www.bilibili.com/video/BV12r4y1w7tx/?spm_id_from=333.337.search-card.all.click&vd_source=b126e97fab9c3800aa9814894a2c483c
