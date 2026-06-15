#include "tb05.h"
#include "at.h"
#include "BLE/at_ble.h"

#include <stdbool.h>

#include "main.h"
#include "protocol.h"

volatile uint32_t tb05_rp, tb05_wp;
volatile bool tb05_full;

extern UART_HandleTypeDef huart2;

void tb05_init(int dev_id, const char *name, AT_BLE_Mode mode) {
		int ret = 1;
		at_init();
    while (ret != 0) {
        TB05_HW_RST();
        while (at_wait_ok() != AT_TIMEOUT) {}
        tb05_disconnect(0);
        if (ret != AT_ERR && ret != AT_OK) {
            continue;
        }

        ret = at_rst(dev_id);
        if (ret != AT_OK) {
            continue;
        }

        while (at_wait_ok() != AT_TIMEOUT) {}
        ret = at_blename_set(dev_id, name, 0);
        HAL_Delay(10);
        if (ret != AT_OK) {
            continue;
        }

        while (at_wait_ok() != AT_TIMEOUT) {}
        ret = at_blemode_set(dev_id, mode);
    }
}

int tb05_read(int dev_id, uint8_t *data, int size) {
    int cur_size = 0;
    return cur_size;
}

int tb05_read_blocking(int dev_id, uint8_t *data, int size) {
    int ret = size;
    while (size > 0) {
        size -= tb05_read(dev_id, data, size);
    }
    return ret;
}

int tb05_write(int dev_id, const uint8_t *data, int size) {
    int ret = at_send(dev_id, data, size);
    if (ret == AT_OK) {
        return size;
    }
    else {
        return -1;
    }
}

int tb05_listen(int dev_id) {

	return 0;
}