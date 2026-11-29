#include <string.h>

void sequential_histogram_discrete(const int *data, int n, int *hist, int num_bins) {
    memset(hist, 0, num_bins * sizeof(int));

    for (int i = 0; i < n; i++) {
        hist[data[i]]++;
    }
}
