#include "histogram.h"
#include <omp.h>
#include <stdexcept>

using namespace std;

void tinhHistogramAtomic(const vector<int>& duLieuDauVao, int soBin, int soLuong, vector<long long>& ketQuaHistogram) {
    if (duLieuDauVao.empty()) {
        throw invalid_argument("Loi: duLieuDauVao rong.");
    }
    if (soBin <= 0) {
        throw invalid_argument("Loi: soBin phai lon hon 0.");
    }
    if (soLuong <= 0) {
        throw invalid_argument("Loi: soLuong phai lon hon 0.");
    }
    ketQuaHistogram.assign(soBin, 0);
    long long n = duLieuDauVao.size();
    // Mỗi phần tử tăng trực tiếp vào mảng chung bằng atomic.
    #pragma omp parallel for schedule(static) num_threads(soLuong)
    for (long long i = 0; i < n; i++) {
        long long chiSoBin = 1LL * duLieuDauVao[i] * soBin / (GIA_TRI_TOI_DA + 1);
        #pragma omp atomic
        ketQuaHistogram[chiSoBin]++;
    }
}
