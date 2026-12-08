# BMW C134 Aging 韌體版本紀錄

- 版本字串 = CKAV 指令的回傳值，定義在 `I2C_TEST.X/src/Uart.c` 的 `Handle_CKAV()`。
- 每次改版的流程（同 C169）：
  1. 先把目前版本備份成 `AgingTestCODE/C134_backup_<版本>_<日期>`（不含 .git）。
  2. 再改程式。
  3. 改 CKAV 版本字串。
  4. 在本檔最上面新增一筆紀錄。
- 燒錄檔：`I2C_TEST.X/dist/default/production/I2C_TEST.X.production.hex`

---

## Y1.3.0（2026-12-08）
**同步 C169 Y1.5.2：I2C timeout、LED 心跳、PG3/PG1 重啟判斷、每個白畫面檢查、RREC、DP 細項過濾**

### 1. I2C 不會再卡死，加上程式活著的指示（對應 C169 Y1.4.9）
- `I2C_relate.c / .h`：
  - 所有 I2C 等待最多 50 ms。逾時就重新初始化 SERCOM5（`I2C_BusReset`），並把 `i2c_timeout_count` 加 1。
  - 開啟 SERCOM5 硬體逾時（INACTOUT、LOWTOUTEN）。
  - DP / TCON 的寫入函式改成回傳 bool。C134 才有的 `Generic_Read_TCON()` 也改成有逾時。
- `ProcessControl.c`：
  - `Display_Init()` 上電後執行 `I2C_BusReset()`。
  - RTQ6749 讀取逾時就直接返回。
  - `Flash_Wait_Ready()` 最多等 500 ms。
  - 長時間的迴圈和延遲都加上 `HEARTBEAT()` / `Delay_Ms_Alive()`（`PowerOn_Seq` 的 500 ms 也改了）。
- `main.c`：模式 LED 閃 = 程式活著，恆亮 = 卡死（TC4 檢查 `main_heartbeat` 有沒有在變）。
- 沒有 RI2C 讀取指令（C169 Y1.5.2 已移除，只保留計數）。

### 2. 重啟判斷加入 PG3、PG1（對應 C169 Y1.4.8 / Y1.5.0）
- 依電路圖 `BMW C134/bmw_c134_aging_bd_v02_20260130.pdf` 第 2 頁：
  - PG3 = TPS259804_PG（VLED eFuse U20）→ MCU pin 21 **PC05**
  - PG1 = TPS259474_PG（3.3V eFuse U9）→ MCU pin 17 **PA04**
  - 跟 C169 同一支腳。
- 重啟條件：IBL ≥ 1.0A **且** PG3 = H **且** PG1 = H 才通過，任一個不符合就重啟（最多 3 次，流程不變）。
- `global.h`：新增 `PG1_InputInit()/PG1_Get()`、`BL_OCP_InputInit()/BL_OCP_Get()`。
  - C134 的 MCC 沒有設定 PA04、PC05，這兩支腳是在程式裡自己設成輸入、開輸入緩衝，沒有改 MCC 產生的檔案。
- `main.c`：開機時呼叫 `PG1_InputInit()`、`BL_OCP_InputInit()`。

### 3. 每個白畫面都做重啟檢查，紀錄整合成 RREC（對應 C169 Y1.5.2）
- 檢查點：
  - 原本：只有每個 cycle **最後一輪**的白畫面檢查一次（約 28 秒一次）；STANDBY 是每輪開頭檢查。
  - 現在：**每一輪的白畫面**都檢查（約 9.5 秒一次。階段 A：R1、R2；階段 B：R1～R3；STANDBY 也改在白畫面）。
  - IBL / IDD 寫 flash 一樣只在最後一輪做。
  - `PatternCounter == 180` 改成 `>= 180` 加 `checked` 旗標，每個白畫面只檢查一次。
  - 移除沒用到的 `Flash_Read_MultiBytes(0x003000, flash_data, 720)`。
- RAM 紀錄：`reset_count / reset_ibl` 改成 `RestartRec restart_rec[840]`（每格 IBL×10、PG3、PG1、RST）和 `stby_rec`（STANDBY 只留最新一次）。
- UART 指令：
  - **移除 RRST、RIBL**，新增 **RREC,n**（n = 1～8，每頁 45 個 cycle），格式跟 C169 相同：
    ```
    RREC,OK00,PAGE=6/8,IDX=243
    226   3.3 H H 0   3.3 H H 0
    241   3.3 H H 0   0.2 L H 1   3.3 H H 0
    244     - - - -     - - - -     - - - -
    STBY     - - - -
    ```
  - ERDC 改成呼叫 `Restart_Rec_Clear()`。
- `ProcessControl.c` 改成 include `ProcessControl.h`，刪掉重複的 `ColorState` 定義。

### 4. DP_Error 以細項為準（對應 C169 Y1.5.1 第 1、2 項）
- `Tcon_SPI.c`：LVDS LOCK 改讀 **0x5000225C Bit[29]**（原本 0x5000215C 是位址打錯）。存檔格式不變。
- `ProcessControl.c`：新增 `Read_DP_Error_Filter_DTC()`。DD_ERROPB（DTC bit3）報錯但 DP_Error[0]～[6] 全部是 0 時，DTC 改記正常。
  - **First_Cycle**：讀完 DTC 腳位馬上讀 DP 細項（在 FAULT retry 之前），記錄的 DTC 改用 retry 之前的腳位（區域變數 `dtc`）。
  - **Second_Cycle**：同樣讀完 DTC 腳位馬上讀 DP 細項並修正 DTC（兩個 cycle 判斷標準一致，同 C169）。
  - **Second_Cycle 也加上 DTC retry**（`Retry_Display_Init_Process()`，同 C169）：FAULT = 0 時等 3 秒、`Display_Init()`、`STBYB_Set()`，最多 3 次。記錄的 DTC 是 retry 之前的值。TCON BIST 在下一個 cycle 開頭由 main.c 的 `SET_TCON_BIST()` 重新進入。
  - `Write_DP_Error_To_Flash()` 改成只寫入、不讀取。
- GDTC 讀的是當下原始腳位，沒有套用這個判斷。
- 注意：舊版 flash 裡 DP_Error 第 3 個 byte 是讀錯位址的結果，換版前先用 ERDC 清除。

### 5. Aging 改成剛好 360 個 cycle（對應 C169 Y1.5.1 第 5 項）
- index 0～239 → 階段 A（240 個）；240～359 → 階段 B（120 個）；≥ 360 → STANDBY。
- `main.c` 與 `Retry_Display_Init_Process()` 的分界同步修改。

### 跟 C169 不同、保留 C134 原本做法的地方
- 背光電流維持 FC3(0x03, 0xA3) 4.8mA，亮度表 `TI69601_CURRENT_U_C134`。
- TCON BIST 照 C134 自己的方式（`SET_TCON_BIST` / `LEAVE_TCON_BIST` 在流程中呼叫，`show_xxx_TCON` 不自己進 BIST）。
- `Display_Init()` 是 C134 `main.c` 的上電流程（10/22 加入），不是 C169 的版本。
- 沒有 LoRa CTCH。

- 備份（改之前的 Y1.2.1）：`C134_backup_Y1.2.1_20261208`
- 狀態：已 build（RAM 10,403 / 16,384 bytes），尚未燒錄驗證。

## Y1.2.1（2026-10-22）
- 加入背光電流過低重啟（`Check_Current_And_Reset_Display`，照 C169 時序）。
- 新增 C134 版 `Display_Init()`（照 `main.c` 上電流程，開頭先把 TCON_GRB / RESX / STBYB / TP_GRB 拉低）。
- First_Cycle 加入 DTC retry（`Retry_Display_Init_Process`）。
- RAM 紀錄 RRST、RIBL。
- 備份：`C134_backup_20261022`
