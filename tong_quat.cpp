#include <algorithm>
#include <stdexcept>
#include <vector>

// Histogram tuan tu - truong hop tong quat cho so thuc
void histogram_tuan_tu_tong_quat(const std::vector<double>& du_lieu_dau_vao,
                                 double gia_tri_nho_nhat,
                                 double gia_tri_lon_nhat,
                                 std::vector<long long>& ket_qua_histogram,
                                 int so_khoang) {
    if (du_lieu_dau_vao.empty()) {
        throw std::invalid_argument("Loi: du lieu dau vao rong.");
    }
    if (so_khoang <= 0) {
        throw std::invalid_argument("Loi: so khoang phai lon hon 0.");
    }
    if (gia_tri_nho_nhat > gia_tri_lon_nhat) {
        throw std::invalid_argument("Loi: gia_tri_nho_nhat khong duoc lon hon gia_tri_lon_nhat.");
    }

    ket_qua_histogram.assign(static_cast<std::size_t>(so_khoang), 0);

    // Truong hop anh dong nhat (gia_tri_nho_nhat == gia_tri_lon_nhat), tranh chia cho 0
    if (gia_tri_nho_nhat == gia_tri_lon_nhat) {
        for (double diem_anh : du_lieu_dau_vao) {
            if (diem_anh != gia_tri_nho_nhat) {
                throw std::out_of_range("Loi: gia tri diem anh nam ngoai khoang [gia_tri_nho_nhat, gia_tri_lon_nhat].");
            }
        }
        ket_qua_histogram[0] = static_cast<long long>(du_lieu_dau_vao.size());
        return;
    }

    double do_rong_khoang = (gia_tri_lon_nhat - gia_tri_nho_nhat) / static_cast<double>(so_khoang);

    for (double diem_anh : du_lieu_dau_vao) {
        if (diem_anh < gia_tri_nho_nhat || diem_anh > gia_tri_lon_nhat) {
            throw std::out_of_range("Loi: gia tri diem anh nam ngoai khoang [gia_tri_nho_nhat, gia_tri_lon_nhat].");
        }
        int chi_so_khoang = static_cast<int>((diem_anh - gia_tri_nho_nhat) / do_rong_khoang);
        // Dua gia tri bang dung gia_tri_lon_nhat (hoac lam tron bien tren) ve khoang cuoi
        chi_so_khoang = std::clamp(chi_so_khoang, 0, so_khoang - 1);
        ket_qua_histogram[static_cast<std::size_t>(chi_so_khoang)]++;
    }
}
