
#define CRC32_STORED_ADDRESS 0xfffc;    // CRC保存　アドレス

extern uint8_t  rom_crc_err;

void rom_crc_check(void);
void init_crc_32(void);
uint32_t  cal_crc_32(void);
