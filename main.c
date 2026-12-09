#include "misratypes.h"
#include "simple_R7FA0E107.h"
#include "crc.h"

void alarm_port_ini();

int main(void)
{
	alarm_port_ini();	// ALM LED 出力ポート(P013)設定

	rom_crc_check();	// ROM CRCのチェック

	if ( rom_crc_err == 1 ) {
		R_PORT0->PODR_b.PODR13 = 1;       // P013 = High アラームLED点灯
	}
	else{
		R_PORT0->PODR_b.PODR13 = 0;       // P013 = Low　アラームLED消灯
	}

    while(1)
    {
    }
}

//
// Alarm LED出力ポートの初期化
//
void alarm_port_ini()
{
	R_PMISC->PWPR_b.B0WI = 0; // PFSWEビットへの書き込み許可
	R_PMISC->PWPR_b.PFSWE = 1; // PmnPFSレジスタへの書き込み許可

										   // P013: Alarm LED 出力
	R_PFS->PORT[0].PIN[13].PmnPFS_b.PODR = 0; // 出力データ: Low
	R_PFS->PORT[0].PIN[13].PmnPFS_b.PDR = 1;  // 方向: 出力
	R_PFS->PORT[0].PIN[13].PmnPFS_b.PSEL = 0; //

	R_PMISC->PWPR_b.PFSWE = 0; // PmnPFSレジスタへの書き込み禁止
	R_PMISC->PWPR_b.B0WI = 1;  // PFSWEビットへの書き込み禁止
}
