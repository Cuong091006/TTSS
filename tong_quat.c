#include <string.h>

void sequential_histogram(const double *data, int n, double min_val, double max_val, int *hist, int num_bins) {
    memset(hist, 0, num_bins * sizeof(int));
    double bin_width = (max_val - min_val) / num_bins;

    for (int i = 0; i < n; i++) {
        int bin = (int)((data[i] - min_val) / bin_width);
        // Đưa giá trị bằng đúng max_val về bin cuối để tránh vượt chỉ số mảng
        if (bin == num_bins) {
            bin--;
        }
        hist[bin]++;
    }
}
