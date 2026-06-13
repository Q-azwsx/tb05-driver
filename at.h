#ifndef AT_H
#define AT_H

#include <stdint.h>

typedef enum AT_Return { AT_OK, AT_ERR, AT_TIMEOUT} AT_Return;

#define AT_TIMEOUT_TIME 450
#define AT_SCAN_TIME 2500
#define AT_LINE_SIZE 32
#define AT_LINE_NUM_MAX 16
#define AT_BUFFER_LEN (AT_LINE_SIZE * AT_LINE_NUM_MAX)

extern uint8_t at_receive_buf[AT_BUFFER_LEN*2];

/* port functions */
#define AT_USER_INC "rtthread.h"
#define AT_Log(FMT, ...) rt_kprintf("[AT]: " FMT "\n", ##__VA_ARGS__)

void at_resume();
void at_init();
uint32_t at_tick();
int at_send(int dev_id, const uint8_t *data, uint32_t size);
uint8_t *at_readptr();
uint32_t at_readable_len();
void at_pop(uint32_t len);

/* end of port functions*/

/* internal functions */
int at_sendseq(int dev_id, ...);
uint8_t *at_wait_for(const uint8_t *data, uint32_t len, uint32_t timeout);
AT_Return at_wait_ok();

/* common function */
AT_Return at_rst(int dev_id);

#endif
