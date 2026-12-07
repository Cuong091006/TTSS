#include "histogram.h"
#include <stdexcept>
#include <string>

using namespace std;

namespace {

// Tach nhanh bao loi ra ngoai vong lap nong de trinh bien dich toi uu duong chay chinh
[[noreturn]] void baoLoiGiaTriNgoaiMien() {
    throw invalid_argument("Loi: giaTri nam ngoai khoang 0->" + to_string(GIA_TRI_TOI_DA) + ".");
}

} // namespace

long long tinhBin(int giaTri, int soBin) {
    if (soBin <= 0) {
        throw invalid_argument("Loi: soBin phai lon hon 0.");
    }
    if (giaTri < 0 || giaTri > GIA_TRI_TOI_DA) {
        baoLoiGiaTriNgoaiMien();
    }
    return static_cast<long long>(giaTri) * soBin / (GIA_TRI_TOI_DA + 1);
}

void tinhHistogramTuanTu(const vector<int>& duLieuDauVao, int soBin, vector<long long>& ketQuaHistogram) {
    if (duLieuDauVao.empty()) {
        throw invalid_argument("Loi: duLieuDauVao rong.");
    }
    if (soBin <= 0) {
        throw invalid_argument("Loi: soBin phai lon hon 0.");
    }

    ketQuaHistogram.assign(static_cast<size_t>(soBin), 0);
    constexpr long long SO_MUC_GIA_TRI = GIA_TRI_TOI_DA + 1;

    // Nhanh toi uu cho truong hop roi rac 1-1 (soBin == 256): bo phep nhan/chia trong vong lap
    if (soBin == SO_MUC_GIA_TRI) {
        for (int giaTri : duLieuDauVao) {
            if (giaTri < 0 || giaTri > GIA_TRI_TOI_DA) {
                baoLoiGiaTriNgoaiMien();
            }
            ketQuaHistogram[static_cast<size_t>(giaTri)]++;
        }
        return;
    }

    // Truong hop tong quat cho soBin thay doi (16, 64, ...): tinh truc tiep, khong kiem tra lap soBin <= 0
    for (int giaTri : duLieuDauVao) {
        if (giaTri < 0 || giaTri > GIA_TRI_TOI_DA) {
            baoLoiGiaTriNgoaiMien();
        }
        size_t chiSoBin = static_cast<size_t>(
            static_cast<long long>(giaTri) * soBin / SO_MUC_GIA_TRI
        );
        ketQuaHistogram[chiSoBin]++;
    }
}
