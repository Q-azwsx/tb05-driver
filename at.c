#include "at.h"
#include <stdarg.h>
#include <stdint.h>
#include <string.h>

#include AT_USER_INC

uint8_t at_receive_buf[AT_BUFFER_LEN*2];

int at_sendseq(int dev_id, ...) {
    va_list seqs;
    const char *seq;
    int ret;
    va_start(seqs, dev_id);
    do {
        seq = va_arg(seqs, const char *);
        ret = at_send(dev_id, (const uint8_t*)seq, strlen(seq));
        if (ret != AT_OK) {
            break;
        }
    }
    while (strcmp(seq, "\r\n") != 0);
    va_end(seqs);
    return ret;
}

uint8_t *at_wait_for(const uint8_t *data, uint32_t len, uint32_t timeout) {
	uint32_t begin = at_tick();
	while (1) {
		if (at_readable_len() >= len) {
			uint8_t * readptr = at_readptr();
			if (memcmp(readptr, data, len) == 0) {
				return readptr;
			}
			else {
				at_pop(1);
			}
		}
		if (at_tick() - begin > timeout) {
			return NULL;
		}
	}
}

AT_Return at_wait_ok() {
		uint8_t *p;
		if ((p = at_wait_for((uint8_t*)"OK\r\n", 4, AT_TIMEOUT_TIME)) != NULL) {
			at_pop(4);
			return AT_OK;
		}
		else
			return AT_TIMEOUT;
}

AT_Return at_rst(int dev_id) {
		at_pop(at_readable_len());
		at_send(0, (const uint8_t*)"AT+RST\r\n", 8);
		uint8_t *p;
		return at_wait_ok();
}

