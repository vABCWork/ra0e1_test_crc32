#include "misratypes.h"
#include "simple_R7FA0E107.h"

#include "crc.h"

uint8_t  rom_crc_err;			// 0: 一致, 1: 不一致
uint32_t cal_crc_32_val;		// マイコンのCRC演算器で計算した、ROM CRC計算値
uint32_t ref_crc_32_val;		// Link後計算した、　ROM書き込み済みCRC値（参照CRC)

//
//  ROM CRCのチェック
//   0x00000000 ～ 0x0000fffb　の範囲のCRC-32を計算して
//   期待値(アドレス 0xfffc～0xffff)と比較する。
//
void rom_crc_check(void)
{

	init_crc_32();			//  CRC演算器の初期化

	cal_crc_32_val = cal_crc_32();	// CRC-32の計算

	ref_crc_32_val = *(uint32_t *)CRC32_STORED_ADDRESS;  //　 ROM書き込み済みCRC値(参照CRC)

    if ( cal_crc_32_val == ref_crc_32_val ){  // 計算値と比較
    	rom_crc_err = 0;
    }
    else{
    	rom_crc_err = 1;				// 不一致の場合、エラー
    }

}

//
//  CRC32 の計算
//
uint32_t  cal_crc_32(void)
{
	 uint32_t i;
	 uint32_t start_adrs;
	 uint32_t end_adrs;
	 uint32_t crc;

	 uint32_t *pt;

	  R_CRC->CRCCR0_b.DORCLR = 1;	// CRCDOR/CRCDOR_HA レジスタをクリア

	  R_CRC->CRCDOR = (uint32_t)0xFFFFFFFF;  // 初期値

	  start_adrs = 0x0;		// 開始アドレス
	  end_adrs = 0xfffb;    // 終了アドレス

	  pt = (uint32_t *)start_adrs;

	  for (i = start_adrs; i < end_adrs; i = i + 4)   //32bit単位でCRC作成
	  {
	          R_CRC->CRCDIR = *pt;
	          pt++;
	  }

	  crc = (uint32_t) (~R_CRC->CRCDOR);		// 計算結果をビット反転させたデータ

	  return  crc;

}



//  CRC演算器の初期化
// 　1) モジュールストップの解除
//  2)  生成多項式の設定
//       CRC-32, LSB first  (*Note : RA0E2 is fixed LSB First )
//      (X32 + X26 + X23 + X22 + X16 + X12 + X11 + X10 + X8 + X7 + X5 + X4 + X2 + X + 1)
//
void init_crc_32(void)
{
	R_SYSTEM->PRCR = 0xA502;  // レジスタプロテクト解除(低消費電力モード関連レジスタへの書き込み許可)

	R_MSTP->MSTPCRC_b.MSTPC1 = 0; // CRCモジュールの動作許可

	R_SYSTEM->PRCR = 0xA500;	// レジスタプロテクト設定

	R_CRC->CRCCR0 = 0x84;		// CRCDOR/CRCDOR_HA レジスタクリア, CRC-32使用
}

