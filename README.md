# Bài Tập Lớn Tính Toán Song Song — Nhóm 20 (C++ / OpenMP)

Kho mã nguồn thực hiện bài tập lớn môn học **Tính toán song song**, bao gồm:
- **Bài thực hiện chung (A1):** Tính tích vô hướng của 2 vector kích thước lớn.
- **Chủ đề riêng (A2 – Chủ đề 4):** Tính Histogram song song cho dữ liệu lớn (so sánh bản Tuần tự, phương án cập nhật `atomic` trực tiếp và phương án `Local Histogram + Reduction` chống False Sharing trên phân phối đều & phân phối lệch).

---

## 1. Thành viên nhóm

| Mã TV | Họ và tên | Tài khoản GitHub | Nhánh phát triển |
| :---: | :--- | :--- | :--- |
| **TV1** | Nguyễn Hùng Cường | `Cuong091006` | `Nguyen_Hung_Cuong---TV1` |
| **TV2** | Chu Đức Chính | `DucChinh` | `Chính---TV2` |
| **TV3** | Hoàng Việt Cường | `zx4406` | `Hoàng-Việt-Cường---TV3` |

---

## 2. Cấu trúc thư mục dự án

Dự án được tách thành **2 thư mục bài toán độc lập** (`Tích vô hướng/` và `Histogram/`) cùng sử dụng chung module sinh dữ liệu cố định hạt giống ở thư mục gốc. Trong mỗi thư mục bài toán:
- Tệp `input_*.txt` đóng vai trò là **tệp nhập liệu trực tiếp theo cấu trúc chuẩn** mà chương trình đọc khi chạy.
- Tệp `testbench_*.txt` chứa **bộ kịch bản kiểm thử & thực nghiệm chuẩn bị sẵn** (đầy đủ 3 mức kích thước dữ liệu, kịch bản đều/lệch, ít bin/nhiều bin, số luồng và các ca kiểm thử bắt lỗi biên).

```text
TTSS/
├── .gitignore                                            # Cấu hình loại trừ tệp biên dịch & tệp tạm
├── README.md                                             # Hướng dẫn biên dịch, chạy và tái lập thực nghiệm
├── CONTRIBUTIONS.md                                      # Bảng tổng hợp phân công và đánh giá thành viên
├── AI_USAGE.md                                           # Báo cáo công khai quá trình sử dụng AI
├── BaoCao_TTSS_Nhom20.pdf                                # Báo cáo môn học hoàn chỉnh (xuất từ LaTeX/Overleaf)
├── Slide_TTSS_Nhom20.pptx                                # Slide thuyết trình bài tập lớn Nhóm 20
├── build_and_run.bat                                     # Script tự động biên dịch, chạy thực nghiệm & xuất CSV
├── plot_charts.py                                        # Script Python (matplotlib) vẽ biểu đồ từ kết quả CSV
├── sinh_du_lieu.h                                        # Khai báo bộ sinh dữ liệu ngẫu nhiên cố định seed (mt19937_64)
├── sinh_du_lieu.cpp                                      # Cài đặt sinh vector thực (A1) & mảng nguyên uniform/skewed (A2)
│
├── BaoCao_LaTeX/                                         # Mã nguồn LaTeX báo cáo cùng logo & biểu đồ
│   ├── main.tex                                          # Tệp nguồn LaTeX chính biên dịch báo cáo PDF
│   ├── logo_hust.png                                     # Logo Đại học Bách khoa Hà Nội
│   ├── logo_fami.png                                     # Logo Khoa Toán - Tin (FaMI 1956)
│   └── 1..4_*.png                                        # 4 biểu đồ thực nghiệm nhúng trong báo cáo
│
├── Tích vô hướng/                                        # Bài thực hiện chung (A1)
│   ├── dot_product.h                                     # Khai báo hàm tính tích vô hướng tuần tự & song song
│   ├── dot_product_tuan_tu.cpp                           # Phiên bản tuần tự bài A1
│   ├── dot_product_song_song.cpp                         # Phiên bản song song OpenMP reduction bài A1
│   ├── main_dot_product.cpp                              # Hàm main đo thời gian, kiểm thử sai số & tính Speedup bài A1
│   ├── input_dot_product.txt                             # Tệp mẫu cấu trúc nhập liệu trực tiếp cho bài A1
│   ├── testbench_dot_product.txt                         # Bộ kịch bản test chuẩn bị sẵn cho bài A1
│   └── PCAM - Bài toán tính tích vô hướng song song.docx # Tài liệu thiết kế quy trình PCAM cho bài A1
│
├── Histogram/                                            # Chủ đề riêng (A2 – Chủ đề 4)
│   ├── histogram.h                                       # Khai báo hằng số cache-line & hàm bài A2
│   ├── histogram_tuan_tu.cpp                             # Phiên bản tuần tự chuẩn cho Histogram
│   ├── histogram_atomic.cpp                              # Phương án song song 1: cập nhật trực tiếp bằng #pragma omp atomic
│   ├── histogram_local_reduction.cpp                     # Phương án song song 2: Histogram cục bộ (padding 64B) + Reduction
│   ├── main_histogram.cpp                                # Hàm main đo thời gian, đối chiếu kết quả & tính Speedup bài A2
│   ├── input_histogram.txt                               # Tệp mẫu cấu trúc nhập liệu trực tiếp cho bài A2
│   ├── testbench_histogram.txt                           # Bộ kịch bản test chuẩn bị sẵn cho bài A2
│   └── PCAM - Bài toán Histogram song song.docx          # Tài liệu thiết kế quy trình PCAM cho bài A2
│
└── results/                                              # Dữ liệu kết quả thực nghiệm & biểu đồ trực quan
    ├── dot_product_results.csv                           # Bảng kết quả đo Bài A1 (median, min, max, std, speedup, efficiency)
    ├── histogram_results.csv                             # Bảng kết quả đo Bài A2 (tuần tự, atomic, local reduction)
    └── charts/                                           # 4 biểu đồ PNG xuất từ plot_charts.py
        ├── 1_dot_product_scaling.png
        ├── 2_histogram_scaling_threads.png
        ├── 3_histogram_uniform_vs_skewed.png
        └── 4_histogram_bins_comparison.png
```

---

## 3. Môi trường thực nghiệm & Yêu cầu công cụ

- **Phần cứng tham chiếu:** CPU 12th Gen Intel(R) Core(TM) i5-12450HX (8 nhân vật lý / 12 luồng xử lý), RAM 12 GB.
- **Hệ điều hành:** Windows 11 (64-bit).
- **Trình biên dịch hỗ trợ OpenMP:**
  - **MinGW-W64 GCC (`g++`)** phiên bản **`14.2.0`** (chuẩn `C++17`, cờ tối ưu `-O2 -fopenmp`, hỗ trợ **OpenMP 4.5**).
  - Hoặc **Microsoft Visual Studio 2022 (MSVC)** chế độ `Release (x64)` bật hỗ trợ OpenMP (`/O2 /openmp` hoặc `/openmp:llvm`).
- **Thư viện & nguồn bên ngoài:**
  - Mã nguồn C++ chỉ sử dụng thư viện chuẩn C++17 STL và OpenMP chuẩn (không dùng thư viện C++ bên thứ ba).
  - Phần vẽ biểu đồ (`plot_charts.py`) sử dụng **Python `3.13.7`** cùng thư viện **`matplotlib 3.11.2`** (giấy phép PSF / BSD-compatible; cài đặt qua `pip install matplotlib`).

---

## 4. Quy trình chuẩn bị, biên dịch và chạy Bài A1 (`Tích vô hướng/`)

### Bước 1: Chuẩn bị dữ liệu đầu vào từ Testbench
1. Mở tệp `Tích vô hướng/testbench_dot_product.txt`, chọn 1 kịch bản muốn khảo sát (Nhóm kích thước nhỏ/vừa/lớn, kiểm thử sai số hoặc kiểm thử bắt ngoại lệ).
2. Copy **đúng 1 dòng tham số** của kịch bản đó (không copy dòng tiêu đề `[Test ...]`) dán đè vào tệp `Tích vô hướng/input_dot_product.txt` và lưu lại theo đúng cấu trúc chuẩn:
   ```text
   kichThuoc giaTriNhoNhat giaTriLonNhat idA idB
   ```
   Ví dụ mẫu mặc định đang có sẵn trong `input_dot_product.txt`:
   ```text
   1000000 -10 10 1 2
   ```
   - `kichThuoc`: Số phần tử của mỗi vector (`1000000`, `10000000`, `100000000`).
   - `giaTriNhoNhat`, `giaTriLonNhat`: Khoảng giá trị số thực sinh ngẫu nhiên (ví dụ: `-10` đến `10`).
   - `idA`, `idB`: Hạt giống (`seed`) cố định cho `vectorA` và `vectorB` giúp tái lập chính xác dữ liệu.

### Bước 2: Biên dịch chương trình bằng `g++`
Mở Terminal / PowerShell tại thư mục gốc dự án, chuyển vào thư mục `Tích vô hướng` và biên dịch (chỉ cần biên dịch 1 lần, các lần đổi test sau chỉ cần chạy lại tệp `.exe`):
```powershell
cd "Tích vô hướng"
g++ -std=c++17 -O2 -fopenmp -I.. main_dot_product.cpp dot_product_tuan_tu.cpp dot_product_song_song.cpp ../sinh_du_lieu.cpp -o dot_product.exe
```

### Bước 3: Chạy chương trình và kiểm tra kết quả tại `Tích vô hướng/output.txt`
```powershell
.\dot_product.exe
```
Chương trình tự động:
1. Tách riêng thời gian khởi tạo/sinh dữ liệu (`thoiGianKhoiTao`) khỏi thời gian tính toán.
2. Chạy phiên bản tuần tự và phiên bản song song (mỗi cấu hình lặp **5 lần**) qua danh sách số luồng `{1, 2, 4, 8}`.
3. Kiểm tra sai số tương đối dấu phẩy động $\le 10^{-6}$, xuất `median`, `min`, `max`, `doLechChuan`, `speedup`, `efficiency` và dòng xác nhận `kiemTraDungDan=PASS` vào tệp `output.txt`.

---

## 5. Quy trình chuẩn bị, biên dịch và chạy Bài A2 – Chủ đề 4 (`Histogram/`)

### Bước 1: Chuẩn bị dữ liệu đầu vào từ Testbench
1. Mở tệp `Histogram/testbench_histogram.txt`, chọn 1 kịch bản muốn khảo sát (3 mức dữ liệu `10M / 100M / 500M`, phân phối `uniform` vs `skewed`, ít bin `16` vs nhiều bin `256`, thay đổi số luồng hoặc kiểm thử biên).
2. Copy **đúng 2 dòng tham số** của kịch bản đó (không copy dòng tiêu đề `[Test ...]`) dán đè vào tệp `Histogram/input_histogram.txt` và lưu lại theo đúng cấu trúc chuẩn:
   ```text
   kichThuocDuLieu soBin soLuong soLanLap
   loaiPhanPhoi
   ```
   Ví dụ mẫu mặc định đang có sẵn trong `input_histogram.txt`:
   ```text
   10000000 256 4 5
   uniform
   ```
   - `kichThuocDuLieu`: Số lượng phần tử mảng đầu vào miền `[0..255]` (`10000000`, `100000000`, `500000000`).
   - `soBin`: Số lượng bin của Histogram (`16`, `64`, `256`).
   - `soLuong`: Số luồng OpenMP thực thi (`1`, `2`, `4`, `8`, ...).
   - `soLanLap`: Số lần lặp lại phép đo cho mỗi thuật toán (tối thiểu `5`).
   - `loaiPhanPhoi`: Điền **một trong hai** từ khóa `uniform` (phân phối đều trên `[0..255]`) hoặc `skewed` (phân phối lệch: 80% phần tử dồn vào `[0..31]` làm rõ tranh chấp `atomic`).

### Bước 2: Biên dịch chương trình bằng `g++`
Mở Terminal / PowerShell tại thư mục gốc dự án, chuyển vào thư mục `Histogram` và biên dịch:
```powershell
cd Histogram
g++ -std=c++17 -O2 -fopenmp -I.. main_histogram.cpp histogram_tuan_tu.cpp histogram_atomic.cpp histogram_local_reduction.cpp ../sinh_du_lieu.cpp -o histogram.exe
```

### Bước 3: Chạy chương trình và kiểm tra kết quả tại `Histogram/output.txt`
```powershell
.\histogram.exe
```
Chương trình chạy lần lượt cả **3 phiên bản** trên cùng tập dữ liệu:
1. **Tuần tự (`tuanTu`)**: Làm chuẩn đối chiếu kết quả và cơ sở tính Speedup.
2. **Song song phương án 1 (`atomic`)**: Dùng `#pragma omp atomic` tăng trực tiếp vào mảng Histogram chung.
3. **Song song phương án 2 (`cucBo`)**: Mỗi luồng tích lũy trên Histogram cục bộ có đệm (`padding` theo bội số dòng cache 64 bytes = 8 phần tử `long long`) rồi gộp (`reduction`) ở bước cuối.

Sau khi đối chiếu chính xác từng bin và tổng số phần tử (`kiemTraKetQua`), chương trình ghi thời gian khởi tạo, `median`, `min`, `max`, `doLechChuan`, `speedup`, `efficiency` của từng phương án cùng trạng thái `kiemTraDungDan=PASS` ra tệp `output.txt`.

---

## 6. Hướng dẫn biên dịch trên Microsoft Visual Studio (Tùy chọn)

Nếu chạy bằng Visual Studio IDE thay vì dòng lệnh `g++`:
1. Tạo Project C++ rỗng tương ứng với `Tích vô hướng` hoặc `Histogram`, thêm các tệp `.h`/`.cpp` trong thư mục bài toán cùng `sinh_du_lieu.h` và `sinh_du_lieu.cpp` ở thư mục gốc vào Project (tại *Properties → C/C++ → General → Additional Include Directories*, thêm `..`).
2. Chuyển chế độ cấu hình từ `Debug` sang **`Release` (`x64`)** để bật tối ưu hóa `/O2`.
3. Bật OpenMP: Chuột phải vào tên Project → **Properties → C/C++ → Language → OpenMP Support → Yes (`/openmp`)** (hoặc thêm `/openmp:llvm` tại *Command Line → Additional Options*).
4. Copy kịch bản cần chạy từ `testbench_*.txt` vào `input_*.txt` (đặt tại thư mục làm việc của Project) rồi nhấn `Ctrl + F5` để thực thi.

---

## 7. Chạy thực nghiệm tự động, xuất CSV và vẽ biểu đồ

Tại thư mục gốc dự án, chạy script `build_and_run.bat` (nháy đúp hoặc chạy trong Command Prompt; nếu chạy bằng PowerShell hãy dùng `.\build_and_run.bat`) để tự động biên dịch cả 2 bài, chạy bộ thực nghiệm và xuất kết quả ra thư mục `results/`:
```bat
build_and_run.bat
REM (Tùy chọn) Thêm tham số full để chạy đủ toàn bộ 72 cấu hình kể cả mọi tổ hợp của mức 500M:
build_and_run.bat full
```

Sau khi có 2 tệp `results/dot_product_results.csv` và `results/histogram_results.csv`, vẽ biểu đồ phân tích bằng Python (`matplotlib`):
```powershell
python plot_charts.py
```
Các biểu đồ PNG sẽ được lưu tại `results/charts/`.
