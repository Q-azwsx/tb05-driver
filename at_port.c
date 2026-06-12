#include "at.h"

#include <stdbool.h>
#include <stdint.h>

#include "main.h"

#include "rtthread.h"
#include "rtdef.h"
#include "stm32f103xb.h"

extern UART_HandleTypeDef huart2;

static uint32_t at_rp, at_wp;
static bool at_full;

void at_resume() {
		at_full = false;
		HAL_UART_Receive_IT(&huart2, (uint8_t*)at_receive_buf, 1);
}

void at_init() {
		at_rp = 0;
		at_wp = 0;
		at_resume();
}

uint32_t at_tick() {
	return HAL_GetTick();
}

int at_send(int dev_id, const uint8_t *data, uint32_t size) {
    int ret;
    UART_HandleTypeDef *huart;

    switch (dev_id) {
        case 0: 
            huart = &huart2;
            break;
        default:
            return AT_ERR;
    }

    ret = HAL_UART_Transmit(huart, (const uint8_t *)data, size, AT_TIMEOUT_TIME);

    if (ret == HAL_OK) {
        return AT_OK;
    }
    else if (ret == HAL_TIMEOUT)
        return AT_TIMEOUT;
    else
        return AT_ERR;
}

uint8_t *at_readptr() {
	return (uint8_t *) at_receive_buf + (at_rp % AT_BUFFER_LEN);
}

uint32_t at_readable_len() {
	return at_wp - at_rp;
}

void at_pop(uint32_t len) {
	uint32_t readable = at_readable_len();
	
	if (len >= readable) {
		at_rp += readable;
	}
	else at_rp += len;
	
	if (at_full) {
		at_resume();
	}
}

void HAL_UART_RxCpltCallback(UART_HandleTypeDef *huart) {
    if (huart->Instance == USART2) {
		at_receive_buf[AT_BUFFER_LEN + at_wp % AT_BUFFER_LEN] = at_receive_buf[at_wp % AT_BUFFER_LEN];
        at_wp = (at_wp + 1);
        if (at_wp - at_rp < (AT_BUFFER_LEN))
            HAL_UART_Receive_IT(&huart2, (uint8_t*) at_receive_buf + at_wp % AT_BUFFER_LEN, 1);
        else
            at_full = true;
    }
}