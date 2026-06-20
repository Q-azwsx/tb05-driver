#include "at_ble.h"
#include "at.h"
#include <stdint.h>
#include <string.h>

int at_blename_set(int dev_id, const char *name, bool save_flash) {
	at_pop(at_readable_len());
    int ret = at_sendseq(dev_id, "AT+BLENAME=", name, "\r\n");
		if (ret == AT_OK) {
			ret = at_wait_ok();
		}
		return ret;
}

int at_blename_get(int dev_id, char *name_buf) {
    int ret;
		at_pop(at_readable_len());
    ret = at_send(dev_id, (const uint8_t *)"AT+BLENAME?\r\n", strlen("AT+BLENAME?\r\n"));
		if (ret == AT_OK){
			uint8_t *p = at_wait_for((uint8_t*)"=", 1, AT_TIMEOUT_TIME);
			
			if (p == NULL) {
				return AT_TIMEOUT;
			}
			
			at_pop(1);
			while (*p != '\r') {
				if (at_readable_len() > 0) {
					p = at_readptr();
					*name_buf++ = *p;
					at_pop(1);
				}
			}
			*name_buf = '\0';
		}
		return ret;
}

int at_blemode_set(int dev_id, int mode) {
    const char args[] = {mode + '0', '\0'};
    int ret = at_sendseq(dev_id, "AT+BLEMODE=", args, "\r\n");
		if (ret == AT_OK) {
			ret = at_wait_ok();
		}
		return ret;
}

int at_bleauth_set(int dev_id, const char *code) {
    int ret = at_sendseq(dev_id, "AT+BLEAUTH=", code, "\r\n");
		if (ret == AT_OK) {
			ret = at_wait_ok();
		}
		return ret;
}

int at_bleadven_set(int dev_id, bool en) {
    char status[] = {en + '0', '\0'};
    int ret = at_sendseq(dev_id, "AT+BLEADVEN=", status, "\r\n");
		if (ret == AT_OK) {
			ret = at_wait_ok();
		}
		return ret;
}

int at_blescan(int dev_id, const char *target_name, char mac[12]) {
	int len = strlen(target_name);
	at_pop(at_readable_len());
    int ret = at_send(dev_id, (const uint8_t *) "AT+BLESCAN\r\n", strlen("AT+BLESCAN\r\n"));
    if (ret != AT_OK) {
        return ret;
    }
		ret = at_wait_ok();
		if (ret != AT_OK) {
				return ret;
		}
		
		uint8_t *p = at_wait_for((uint8_t*)target_name, len, AT_SCAN_TIME);
		if (p == NULL) {
			return AT_TIMEOUT;
		}
		
		p = at_wait_for((uint8_t*)"MAC:", 4, AT_TIMEOUT_TIME);
		if (p == NULL) {
			return AT_TIMEOUT;
		}
		
		at_pop(4);
		
		uint32_t begin = at_tick();
		for (int i = 0; i < 12;) {
			if (at_readable_len() > 0) {
				p = at_readptr();
				mac[i++] = *p;
				at_pop(1);
			}
			if (at_tick() - begin > AT_TIMEOUT_TIME) {
				return AT_ERR;
			}
		}
		
    return AT_OK;
}

int at_bleconnect(int dev_id, const char mac[12]) {
	char _mac[13];
	memcpy(_mac, mac, 12);
	_mac[12] = 0;
    int ret = at_sendseq(dev_id, "AT+BLECONNECT=", _mac, "\r\n");
		if (ret == AT_OK) {
			ret = at_wait_ok();
		}

		if (ret == AT_OK) {
			uint8_t *p = at_wait_for((const uint8_t *)">", 1, AT_TIMEOUT_TIME);
			if (p == NULL) {
				ret = AT_TIMEOUT;
			}
		}
		return ret;
}


int at_exit_tranfer(int dev_id) {
    const uint8_t cmd [] = "+++";
    int ret = at_send(dev_id, (const uint8_t *)cmd, strlen((const char *)cmd));
	if (ret == AT_OK) {
		ret = at_wait_ok();
	}
	return ret;
}

int at_enter_tranfer(int dev_id) {
	const uint8_t cmd [] = "AT+TRANSENTER\r\n";
	int ret = at_send(dev_id, cmd, strlen((const char*)cmd));
	if (ret == AT_OK) {
		if (at_wait_for((const uint8_t*)">", 1, AT_TIMEOUT_TIME) != NULL) {
			at_pop(1);
			return AT_OK;
		}
		else {
			return AT_TIMEOUT;
		}
	}
	return ret;
}

int at_blediscon(int dev_id) {
    const uint8_t cmd [] = "AT+BLEDISCON\r\n";
    int ret = at_send(dev_id, cmd, strlen((const char*)cmd));
	if (ret == AT_OK) {
		ret = at_wait_ok();
	}
	return ret;
}

int at_blestate(int dev_id, int *state) {
    const uint8_t cmd [] = "AT+BLESTATE?\r\n";
	*state = 0;
	int ret = at_send(dev_id, cmd, strlen((const char*)cmd));
	if (ret == AT_OK) {
		const uint8_t resp[] = "+BLESTATE:";
		uint8_t *p = at_wait_for(resp, strlen((const char*)resp), AT_TIMEOUT_TIME);
		if (p != NULL) {
			at_pop(strlen((const char*)resp));
			while (at_readable_len() < 1) {}
			*state = (*at_readptr()) - '0';
			at_pop(1);
			ret = AT_OK;
		}
		else {
			ret = AT_TIMEOUT;
		}
	}
	return ret;
}