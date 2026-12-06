#include <stdexcept>
#include <vector>

// Histogram tuan tu - truong hop roi rac
void histogram_tuan_tu_roi_rac(const std::vector<int>& du_lieu_dau_vao,
                               std::vector<long long>& ket_qua_histogram,
                               int so_khoang = 256) {
    if (du_lieu_dau_vao.empty()) {
        throw std::invalid_argument("Loi: du lieu dau vao rong.");
    }
    if (so_khoang <= 0) {
        throw std::invalid_argument("Loi: so khoang phai lon hon 0.");
    }

    ket_qua_histogram.assign(static_cast<std::size_t>(so_khoang), 0);

    for (int diem_anh : du_lieu_dau_vao) {
        if (diem_anh < 0 || diem_anh >= so_khoang) {
            throw std::out_of_range("Loi: gia tri diem anh nam ngoai khoang [0, so_khoang - 1].");
        }
        ket_qua_histogram[static_cast<std::size_t>(diem_anh)]++;
    }
}
