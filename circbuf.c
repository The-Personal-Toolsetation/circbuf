/** ANCHOR - Cài đặt vòng đệm vòng (circular buffer) cho hệ thống UEDP
 * @file circbuf.c
 * @author Shang Huang
 * @version 0.1
 * @date 2026-05-15
 * @copyright MIT License
 */
#include "circbuf.h"

void circbuf_init(struct circbuf_t *circbuf, void *buffer,
                  uint32_t buffer_size, uint32_t element_size) {
	if (circbuf == NULL)
		return;

	circbuf->tail_index = 0;
	circbuf->head_index = 0;
	circbuf->fill_size = 0;
	circbuf->buffer_size = 0;
	circbuf->element_size = 0;
	circbuf->buffer = NULL;

	if (buffer == NULL || buffer_size == 0 || element_size == 0 ||
	    buffer_size > UINT32_MAX / element_size)
		return;

	circbuf->buffer_size = buffer_size;
	circbuf->element_size = element_size;
	circbuf->buffer = buffer;
	memset(buffer, 0, buffer_size * element_size);
}

bool circbuf_isinit(struct circbuf_t *circbuf) {
	return circbuf != NULL && circbuf->buffer != NULL;
}

uint32_t circbuf_available(struct circbuf_t *circbuf) {
	if (!circbuf_isinit(circbuf))
		return 0;

	return circbuf->buffer_size - circbuf->fill_size;
}

bool circbuf_is_empty(struct circbuf_t *circbuf) {
	return circbuf == NULL || circbuf->fill_size == 0;
}

bool circbuf_is_full(struct circbuf_t *circbuf) {
	return circbuf_isinit(circbuf) && circbuf->fill_size == circbuf->buffer_size;
}

bool circbuf_put(struct circbuf_t *circbuf, void *data) {
	uint8_t *dest;

	if (!circbuf_isinit(circbuf) || data == NULL)
		return false;

	dest = (uint8_t *)circbuf->buffer +
	       (circbuf->tail_index * circbuf->element_size);
	memcpy(dest, data, circbuf->element_size);
	circbuf->tail_index = (circbuf->tail_index + 1) % circbuf->buffer_size;

	if (circbuf->fill_size == circbuf->buffer_size)
		circbuf->head_index = (circbuf->head_index + 1) % circbuf->buffer_size;
	else
		circbuf->fill_size++;

	return true;
}

bool circbuf_get(struct circbuf_t *circbuf, void *data) {
	uint8_t *src;

	if (!circbuf_isinit(circbuf) || data == NULL || circbuf_is_empty(circbuf))
		return false;

	src = (uint8_t *)circbuf->buffer +
	      (circbuf->head_index * circbuf->element_size);
	memcpy(data, src, circbuf->element_size);
	circbuf->head_index = (circbuf->head_index + 1) % circbuf->buffer_size;
	circbuf->fill_size--;

	return true;
}

uint32_t circbuf_get_count(struct circbuf_t *circbuf) {
	return circbuf_isinit(circbuf) ? circbuf->fill_size : 0;
}
