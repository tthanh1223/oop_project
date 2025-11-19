
/**
 * Chiến lược "Cycle Following" (Theo dõi vòng lặp)
 * 
 * Ý tưởng:
 * - Tù nhân số i bắt đầu mở hộp số i
 * - Nếu tìm thấy áo số j trong hộp, tiếp tục mở hộp số j
 * - Lặp lại cho đến khi tìm thấy áo số i (áo của mình)
 * 
 * Tại sao hiệu quả:
 * - Các áo tạo thành các vòng lặp (permutation cycles)
 * - Mỗi tù nhân sẽ đi theo vòng lặp chứa áo của mình
 * - Thất bại chỉ khi có vòng lặp dài > 64
 * - P(không có vòng lặp > 64) ≈ 31.18%
 * - P(thành công trong 30 ngày) ≈ 99.9999%
 */
#include "prisonlib.h"

int play(int i) {
    int current_box = i; 
    int shirt_number;
    int steps = 0;
    
    while (steps < 64) {
        shirt_number = watch(current_box);
        
        if (shirt_number == i) {
            return current_box;
        }
        
        current_box = shirt_number;
        steps++;
    }
    return current_box;
}