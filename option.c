#include "misratypes.h"

//  オプション設定メモリ
// OFS0
// adrs: 0x0000_0400
// data: 0xFFFFFFFF
// IWDT 独立ウオッチドックタイマ停止
__attribute__((section(".option_setting_ofs0"), used))
static const uint32_t option_setting_ofs0 = 0xffffffffUL;

// OFS1
// adrs: 0x0000_0404
//  電圧監視0 リセット: 無効
//  HOCO 周波数: 32MHz
//  P206/RES 端子: RES端子
// フラッシュ読み出し保護機能: 無効

__attribute__((section(".option_setting_ofs1"), used))
static const uint32_t option_setting_ofs1 = 0xffc1afd6UL;
