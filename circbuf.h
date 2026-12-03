/** ANCHOR - Vòng đệm vòng (circular buffer) cho hệ thống UEDP
 * @file circbuf.h
 * @author Shang Huang
 * @version 0.1
 * @date 2026-05-15
 * @copyright MIT License
 * @attention Thư viện không có cơ chế khóa. Không dùng chung một vòng đệm giữa
 *            ISR và task, hoặc giữa hai task, khi chưa có bảo vệ bên ngoài
 */
#ifndef CIRCBUF_H
#define CIRCBUF_H

#include <stdbool.h>
#include <stdint.h>
#include <string.h>

// ANCHOR - Tương đương true, giữ để mã so sánh với RET_CIRCBUF_OK vẫn đúng
#define RET_CIRCBUF_OK (0x01u)
// ANCHOR - Tương đương false, giữ để mã so sánh với RET_CIRCBUF_NG vẫn đúng
#define RET_CIRCBUF_NG (0x00u)

/** ANCHOR - Cấu trúc quản lý một vòng đệm
 * @attention Các trường là nội bộ thư viện, chỉ truy cập qua các hàm circbuf_*
 */
struct circbuf_t {
	// ANCHOR - Vị trí ghi tiếp theo
	uint32_t tail_index;
	// ANCHOR - Vị trí của phần tử cũ nhất, sẽ được lấy ra tiếp theo
	uint32_t head_index;
	// ANCHOR - Số phần tử đang được lưu trong vòng đệm
	uint32_t fill_size;
	// ANCHOR - Số phần tử tối đa vòng đệm có thể chứa
	uint32_t buffer_size;
	// ANCHOR - Kích thước mỗi phần tử, tính bằng byte
	uint32_t element_size;
	// ANCHOR - Vùng nhớ do người gọi cấp phát, NULL nếu chưa khởi tạo
	void *buffer;
};

/** ANCHOR - Khởi tạo vòng đệm và xóa toàn bộ vùng nhớ buffer về 0
 * @attention Gọi lại trên vòng đệm đang dùng sẽ làm mất toàn bộ dữ liệu
 * @note Nếu circbuf là NULL thì không làm gì. Nếu buffer là NULL, buffer_size
 *       hoặc element_size bằng 0, hoặc buffer_size * element_size vượt quá
 *       UINT32_MAX, vòng đệm ở trạng thái chưa khởi tạo
 * @param circbuf: Con trỏ đến cấu trúc vòng đệm cần khởi tạo
 * @param buffer: Con trỏ đến vùng nhớ, phải có ít nhất
 *                buffer_size * element_size byte
 * @param buffer_size: Số phần tử tối đa của vòng đệm
 * @param element_size: Kích thước mỗi phần tử, tính bằng byte
 */
void circbuf_init(struct circbuf_t *circbuf, void *buffer,
                  uint32_t buffer_size, uint32_t element_size);

// ANCHOR - Trả về true nếu vòng đệm đã được khởi tạo, ngược lại false
bool circbuf_isinit(struct circbuf_t *circbuf);

// ANCHOR - Trả về số slot còn trống, 0 nếu chưa khởi tạo
uint32_t circbuf_available(struct circbuf_t *circbuf);

// ANCHOR - Trả về true nếu vòng đệm rỗng hoặc circbuf là NULL
bool circbuf_is_empty(struct circbuf_t *circbuf);

// ANCHOR - Trả về true nếu vòng đệm đã khởi tạo và đã đầy
bool circbuf_is_full(struct circbuf_t *circbuf);

/** ANCHOR - Thêm một phần tử vào cuối vòng đệm
 * @note Khi vòng đệm đầy, phần tử cũ nhất bị ghi đè và vẫn trả về true
 * @param circbuf: Con trỏ đến cấu trúc vòng đệm
 * @param data: Con trỏ đến dữ liệu cần thêm, phải có element_size byte
 * @return true nếu thành công, false nếu chưa khởi tạo hoặc data là NULL
 */
bool circbuf_put(struct circbuf_t *circbuf, void *data);

/** ANCHOR - Lấy phần tử cũ nhất ra khỏi vòng đệm
 * @param circbuf: Con trỏ đến cấu trúc vòng đệm
 * @param data: Con trỏ đến vùng nhớ nhận dữ liệu, phải có element_size byte
 * @return true nếu thành công, false nếu chưa khởi tạo, rỗng hoặc data là NULL
 */
bool circbuf_get(struct circbuf_t *circbuf, void *data);

// ANCHOR - Trả về số phần tử đang lưu trong vòng đệm, 0 nếu chưa khởi tạo
uint32_t circbuf_get_count(struct circbuf_t *circbuf);

#endif // CIRCBUF_H
