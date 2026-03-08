# ESP32-S3-WROOM-2 模組腳位定義

| 模組腳位 | GPIO | 電路標籤 | 連接主動元件 | 功能說明與韌體開發建議 |
|---|---|---|---|---|
| 3 | EN | EN | TPS3421 (U10) / 按鍵 | 晶片致能。受電源管理晶片與實體按鍵控制。 |
| 4 | GPIO4 | SD_D1 | SD 卡座 | 存儲：SDIO 介面，用於高速 SD 卡讀寫。 |
| 5 | GPIO5 | V_BAT_ADC | OPA348 (U13) | 電壓偵測：經運放緩衝後的電池電壓，需開發 ADC 換算公式。 |
| 6 | GPIO6 | PUMP_CURRENT | INA138 (U4) | 電流監測：讀取馬達工作電流，用於堵轉保護。 |
| 7 | GPIO7 | Battery_LED | WS2816C-1313-4P | 電池狀態指示燈 |
| 8 | GPIO15 | XTAL_32K_P | 32.768K Crystal | |
| 9 | GPIO16 | XTAL_32K_N | 32.768K Crystal | |
| 10 | GPIO17 | 5G_UART1_TXD | 5G 模組 (Header) | 通訊：UART1 TX，與外部通訊模組對接。 |
| 11 | GPIO18 | 5G_UART1_RXD | 5G 模組 (Header) | 通訊：UART1 RX，與外部通訊模組對接。 |
| 12 | GPIO8 | I2C0_SDA | YMP280, HY3116 | 時鐘：I2C 數據線。 |
| 13 | GPIO19 | USB_D- | USB Type-C | 原生 USB：支援 USB OTG/Serial/JTAG。 |
| 14 | GPIO20 | USB_D+ | USB Type-C | 原生 USB：支援 USB OTG/Serial/JTAG。 |
| 15 | GPIO3 | Alarm_LED | WS2816C-1313-4P | 警報指示燈 (紅色) |
| 16 | GPIO46 | PRESS_LED | | |
| 17 | GPIO9 | I2C0_SCL | YMP280, HY3116 | 時鐘：I2C 時鐘線，已配置 2.1K 上拉電阻。 |
| 18 | GPIO10 | Power_Switch | 按鍵 | 開關監測：偵測外部電源按鍵狀態。 |
| 19 | GPIO11 | SD_CMD | SD 卡座 | 存儲：SDIO 介面，用於高速 SD 卡讀寫。 |
| 20 | GPIO12 | SD_D2 | SD 卡座 | |
| 21 | GPIO13 | SD_D3 | SD 卡座 | |
| 22 | GPIO14 | SD_CLK | SD 卡座 | |
| 23 | GPIO21 | Detect Switch | | |
| 24 | GPIO47 | AC_IN | 電阻分壓網絡 | 輸入偵測：監測外部電源是否接入。 |
| 25 | GPIO48 | AC_CHG | BQ25616 (Pin 5) | 充電狀態：連至 STAT 腳，低電平表示正在充電。 |
| 26 | GPIO45 | 5G_STATE | 5G 模組 | 狀態監測：監測模組工作狀態。 |
| 27 | GPIO0 | PUMP_EN | Q1 (P-MOSFET) | 馬達致能：控制 Pump 電路的總電源開關。 |
| 28 | GPIO35 | X | | |
| 29 | GPIO36 | X | | |
| 30 | GPIO37 | X | | |
| 31 | GPIO38 | 5G_PWR_ON/OFF | 5G 模組 | 電源切換：控制模組開關機。 |
| 32 | GPIO39 | IO39_MTCK | JTAG 排針 | 調試：標準 JTAG 介面（MTCK, MTDO, MTDI, MTMS）。 |
| 33 | GPIO40 | IO40_MTDO | JTAG 排針 | |
| 34 | GPIO41 | IO41_MTDI | JTAG 排針 | |
| 35 | GPIO42 | IO42_MTMS | JTAG 排針 | |
| 36 | RXD0 | RXD0 | Debug Header | 系統日誌：預設編譯與調試輸出。 |
| 37 | TXD0 | TXD0 | Debug Header | 系統日誌：預設編譯與調試輸出。 |
| 38 | GPIO2 | SD_D0 | SD 卡座 | 存儲：SDIO 介面，用於高速 SD 卡讀寫。 |
| 39 | GPIO1 | PUMP_PWM | Q2 (N-MOSFET) | 馬達控制：建議配置為 LEDC (PWM)，調整馬達轉速。 |
