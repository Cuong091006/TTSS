# BÁO CÁO CÔNG KHAI SỬ DỤNG AI

**BÀI TẬP LỚN MÔN TÍNH TOÁN SONG SONG — NHÓM 20**

\- **Môn học:** Tính toán Song song — Mã lớp: `174399`  
\- **Giảng viên hướng dẫn:** TS. Vũ Thành Nam  
\- **Kho mã nguồn GitHub:** [https://github.com/Cuong091006/TTSS](https://github.com/Cuong091006/TTSS)

---

## Lịch sử

### 1. Tra cứu cơ chế lập trình phòng ngừa trong C++
\- **Thời gian:** 21/11/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Gemini  
\- **Mục đích:** Tra cứu khái niệm, cách sử dụng cơ chế ném và bắt ngoại lệ (`try-catch`, `throw`) trong C++ để áp dụng lập trình phòng ngừa kiểm tra tham số đầu vào và sai số tính toán.  
\- **Prompt hoặc tóm tắt prompt:** `"Hãy nêu cơ chế lập trình phòng ngừa trong c++ về try-catch: Khái niệm, cách sử dụng và ví dụ"`  
\- **Kết quả:** AI giải thích nguyên tắc lập trình phòng ngừa, vai trò của các lớp ngoại lệ chuẩn trong `<stdexcept>` (`std::invalid_argument`, `std::runtime_error`), cách dùng khối `try-catch` theo tham chiếu hằng (`const std::exception&`) cùng ví dụ minh họa.  
\- **Phần đã sử dụng:** Cơ chế kiểm tra điều kiện biên bằng `throw invalid_argument` / `runtime_error` trong các hàm tính toán và bắt ngoại lệ tập trung bằng `try-catch` trong `main_dot_product.cpp` và `main_histogram.cpp`.  
\- **Chỉnh sửa của nhóm:** Tự xây dựng các điều kiện kiểm tra riêng cho từng bài toán như kích thước vector không khớp, `N <= 0`, cận dưới > cận trên, `soBin <= 0`, `soLuong <= 0`, kiểm tra sai số dấu phẩy động > `1e-6` và đối chiếu từng bin Histogram.  
\- **Kiểm chứng:** Chạy bộ ca kiểm thử lỗi biên trong `testbench_dot_product.txt` và `testbench_histogram.txt` (`N = 0`, cận sai, số bin âm, tràn `Inf`); chương trình bắt lỗi đúng và ghi thông báo rõ ràng mà không bị dừng đột ngột.  
\- **Commit/issue liên quan:** `56a89ea`, `2d94064`, `01ae687`, `62b71c9`

### 2. Tra cứu hiện tượng False Sharing và cách khắc phục trong C++ / OpenMP
\- **Thời gian:** 23/11/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Gemini  
\- **Mục đích:** Tìm hiểu bản chất hiện tượng False Sharing trên bộ nhớ đệm CPU nhiều lõi và cách khắc phục khi thiết kế phương án Local Histogram + Reduction trong OpenMP.  
\- **Prompt hoặc tóm tắt prompt:** `"False sharing là gì? Cơ chế như thế nào? Lấy ví dụ trong c++"`  
\- **Kết quả:** AI giải thích cơ chế dòng cache (cache line 64 byte) và giao thức đồng nhất cache (MESI) gây vô hiệu hóa cache liên tục khi nhiều luồng ghi vào các biến khác nhau nằm chung một cache line; kèm ví dụ C++ minh họa cách khắc phục bằng đệm (padding) hoặc căn chỉnh bộ nhớ.  
\- **Phần đã sử dụng:** Áp dụng kỹ thuật đệm kích thước mỗi mảng histogram cục bộ lên bội số 64 byte trong `histogram_local_reduction.cpp` và bổ sung phân tích vào tài liệu PCAM.  
\- **Chỉnh sửa của nhóm:** Tự cài đặt lại toàn bộ hàm `tinhHistogramCucBo` theo cấu trúc `vector<vector<long long>>` phù hợp với tham số `soBin` thay đổi linh hoạt (16, 64, 256) và tách bước gộp (`reduction`) sau vòng lặp song song.  
\- **Kiểm chứng:** Biên dịch bằng `g++ -std=c++17 -O2 -fopenmp`, chạy đối chiếu kết quả từng bin với bản tuần tự và đo hiệu năng thực tế cho thấy Local Reduction nhanh hơn Atomic từ 30x đến 60x.  
\- **Commit/issue liên quan:** `50179dc`, `2d94064`, `01ae687`, `62b71c9`

### 3. Tham khảo cách sinh dữ liệu ngẫu nhiên cố định seed và phân phối lệch
- **Thời gian:** 23/11/2026
- **Người sử dụng:** Chu Đức Chính
- **Công cụ/mô hình:** Gemini
- **Mục đích:** Tra cứu cách sinh dữ liệu kích thước lớn trong C++, dữ liệu có tính tái lập áp dụng sinh dữ liệu cho phân phối đều (`uniform`) và phân phối lệch (`skewed`).
- **Prompt hoặc tóm tắt prompt:** `"Trong C++ nên dùng cách nào để sinh mảng số kích thước lớn trong đoạn [0..255] có thể chạy lại nhiều lần vẫn ra đúng dữ liệu cũ; Làm sao sinh được dữ liệu phân phối lệch sao cho 80% phần tử tập trung trong [0..31] để khảo sát tranh chấp atomic"`
- **Kết quả:** AI đề xuất sử dụng bộ sinh số ngẫu nhiên `std::mt19937_64` (có thể truyền `seed/id` cố định) kết hợp `uniform_real_distribution` để rẽ nhánh xác suất 80%/20% và hai phân phối `uniform_int_distribution` cho khoảng `[0, 31]` và `[0, 255]`.
- **Phần đã sử dụng:** Cấu trúc khởi tạo `mt19937_64` theo seed cố định và logic phân phối `uniform`/`skewed` trong `sinh_du_lieu.cpp`.
- **Chỉnh sửa của nhóm:** Tổ chức thành module dùng chung `sinh_du_lieu.h`/`sinh_du_lieu.cpp` cho cả Bài A1 sinh vector số thực và Bài A2 sinh mảng nguyên, bổ sung kiểm tra lỗi biên kích thước và cận giá trị.
- **Kiểm chứng:** Chạy lặp nhiều lần với cùng seed để xác nhận dữ liệu sinh ra giống hệt nhau; kiểm tra tỷ lệ phần tử thuộc `[0..31]` đạt xấp xỉ 80% ở chế độ `skewed`.
- **Commit/issue liên quan:** `a82e98a`, `b0da869`, `8404a17`

### 4. Tối ưu chiến lược lập lịch OpenMP và truy cập bộ nhớ cho Tích vô hướng & Histogram
\- **Thời gian:** 28/11/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Gemini  
\- **Mục đích:** Đề xuất hướng tối ưu chiến lược chia tải `schedule` trong OpenMP và giảm chi phí truy cập bộ nhớ đệm/đồng bộ khi chạy đa luồng trên mảng lớn.  
\- **Prompt hoặc tóm tắt prompt:** `"Trong OpenMP C++, nên chọn lập lịch static hay dynamic cho vòng lặp tính tích vô hướng và histogram mảng 100M–500M phần tử? Làm sao giảm chi phí truy cập mảng cục bộ trong vòng lặp song song?"`  
\- **Kết quả:** AI phân tích khối lượng xử lý trên mỗi phần tử là đồng đều nên `schedule(static)` cho chi phí điều phối nhỏ nhất và tận dụng tối đa tính cục bộ bộ nhớ đệm; đồng thời gợi ý giữ tham chiếu trực tiếp tới hàng `histRieng[maLuong]` bên ngoài vòng lặp `for` để giảm phép tính chỉ số 2 chiều lặp lại.  
\- **Phần đã sử dụng:** Áp dụng `#pragma omp parallel for reduction(+:tongTich) schedule(static)` trong `dot_product_song_song.cpp` và `#pragma omp for schedule(static)` kết hợp tham chiếu `vector<long long>& hist = histRieng[maLuong]` trong `histogram_local_reduction.cpp`.  
\- **Chỉnh sửa của nhóm:** Kết hợp thêm biến `n = duLieuDauVao.size()` lưu ngoài vòng lặp, cài đặt song song cùng phương án `atomic` làm đối chứng thực nghiệm trên cùng bộ test.  
\- **Kiểm chứng:** Đo thực nghiệm 5 lần lặp trên 1, 2, 4, 8 luồng; kết quả ổn định với độ lệch chuẩn nhỏ, `dot_product` đạt Speedup ~2.47x bão hòa băng thông RAM tại 4–8 luồng và local reduction nhanh hơn atomic từ 30x đến 60x.  
\- **Commit/issue liên quan:** `01ae687`, `3f0f574`, `62b71c9`, `9197d3c`

### 5. Rà soát lỗi tràn số nguyên trên dữ liệu 500M và gợi ý kịch bản kiểm thử biên
\- **Thời gian:** 6/12/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Antigravity  
\- **Mục đích:** Kiểm tra nguy cơ tràn kiểu `int` khi tính chỉ số bin hoặc lặp trên mảng 500 triệu phần tử; gợi ý bộ kịch bản kiểm thử biên và kiểm thử độ chính xác.  
\- **Prompt hoặc tóm tắt prompt:** `"Rà soát khả năng tràn số nguyên và race condition trong các file code histogram_tuan_tu, histogram_atomic, histogram_local_reduction khi N = 500,000,000; đề xuất các test biên cho bài tích vô hướng và histogram."`  
\- **Kết quả:** AI chỉ ra cần ép kiểu 64-bit khi tính chỉ số bin, dùng biến đếm `long long` và gợi ý nhóm test kích thước nhỏ/vừa/lớn, test số phần tử lẻ nguyên tố, test phân phối lệch và test bắt ngoại lệ đầu vào.  
\- **Phần đã sử dụng:** Bổ sung ép kiểu `1LL`, kiểu `long long` cho chỉ số vòng lặp và xây dựng các nhóm kịch bản trong `testbench_dot_product.txt`, `testbench_histogram.txt`.  
\- **Chỉnh sửa của nhóm:** Điều chỉnh điều kiện kiểm tra tham số `soLuong`, tự biên soạn lại danh sách test phù hợp với phần cứng 8 nhân / 12 GB RAM.  
\- **Kiểm chứng:** Biên dịch và chạy thử trên các kích thước 10M, 100M, 500M cùng các ca lỗi biên; toàn bộ ca hợp lệ đạt và ca biên bắt ngoại lệ chính xác.  
\- **Commit/issue liên quan:** `62b71c9`, `9197d3c`, `3534658`

### 6. Tối ưu hiệu năng vòng lặp Histogram tuần tự trong C++
\- **Thời gian:** 07/12/2026  
\- **Người sử dụng:** Nguyễn Hùng Cường  
\- **Công cụ/mô hình:** ChatGPT  
\- **Mục đích:** Đề xuất hướng tối ưu hóa phiên bản Histogram tuần tự để làm mốc chuẩn công bằng khi tính Speedup trên dữ liệu lớn 100M–500M phần tử.  
\- **Prompt hoặc tóm tắt prompt:** `"Làm thế nào để tối ưu vòng lặp tính Histogram tuần tự trong C++ khi xử lý hàng trăm triệu phần tử giảm overhead gọi hàm, tránh cấp phát lại vector và tận dụng cờ tối ưu biên dịch?"`  
\- **Kết quả:** AI đề xuất truyền mảng đầu vào bằng tham chiếu hằng (`const vector<int>&`) để tránh sao chép bộ nhớ, dùng `assign()` thay vì cấp phát mới, tối ưu biểu thức tính chỉ số bin bằng phép nhân số nguyên 64-bit và biên dịch với cờ `-O2`.  
\- **Phần đã sử dụng:** Truyền tham chiếu hằng cho `duLieuDauVao`, khởi tạo mảng tần suất bằng `assign()`, tối ưu biểu thức tính bin `1LL * giaTri * soBin / (GIA_TRI_TOI_DA + 1)` và biên dịch với cờ `-O2` trong `histogram_tuan_tu.cpp`.  
\- **Chỉnh sửa của nhóm:** Gộp hai kịch bản rời rạc/tổng quát thành một hàm `tinhHistogramTuanTu` gọn gàng, đồng bộ hoàn toàn chữ ký hàm với các phiên bản song song.  
\- **Kiểm chứng:** So sánh thời gian chạy và kết quả từng bin trước/sau tối ưu trên các mức 10M, 100M, 500M phần tử; tổng tần suất và mọi bin đều khớp 100%.  
\- **Commit/issue liên quan:** `94e6283`, `62b71c9`

### 7. Hỗ trợ định dạng tài liệu, rà soát README và tổ chức cấu trúc kho Git
\- **Thời gian:** 12/12/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Antigravity  
\- **Mục đích:** Hỗ trợ định dạng bố cục báo cáo LaTeX, rà soát tính đầy đủ của `README.md` theo yêu cầu đề bài và tổ chức lại cấu trúc thư mục kho GitHub sau khi gộp nhánh.  
\- **Prompt hoặc tóm tắt prompt:** `"Đối chiếu kho GitHub hiện tại với yêu cầu bài tập lớn, kiểm tra tệp README.md còn thiếu mục nào và hướng dẫn tổ chức cấu trúc các file thư mục"`  
\- **Kết quả:** AI chỉ ra các phần còn thiếu của `README.md` và gợi ý chỉnh sửa, đưa ra cấu trúc file thư mục gợi ý.  
\- **Phần đã sử dụng:** Sắp xếp cấu trúc các thư mục hợp lý, bổ sung file `README.md`.  
\- **Chỉnh sửa của nhóm:** Nhóm tự rà soát lại toàn bộ nội dung kỹ thuật, chỉnh sửa bảng đánh giá đóng góp thực tế và kiểm tra hiển thị trực tiếp trên GitHub.  
\- **Kiểm chứng:** Đối chiếu hash toàn bộ tệp sau khi merge, kiểm tra chạy lại lệnh biên dịch theo đúng hướng dẫn trong `README.md`.  
\- **Commit/issue liên quan:** `705ddd2`, `7e41638`, `bf1dddb`, `c18284b`

### 8. Rà soát file báo cáo, check lỗi chính tả, lỗi logic hiện tại, lỗi trình bày và hướng xử lí
\- **Thời gian:** 27/12/2026  
\- **Người sử dụng:** Hoàng Việt Cường  
\- **Công cụ/mô hình:** Antigravity  
\- **Mục đích:** Rà soát toàn diện file báo cáo LaTeX về lỗi chính tả tiếng Việt, quy tắc viết hoa, tính nhất quán ký hiệu toán học, độ khớp số liệu thực nghiệm với các tệp CSV, lỗi tràn lề bảng/mã giả và định dạng trình bày trước khi xuất PDF nộp bài.  
\- **Prompt hoặc tóm tắt prompt:** `"Rà soát lỗi logic, lỗi trình bày toàn file báo cáo; kiểm tra lỗi chính tả tiếng Việt, đồng bộ ký hiệu các bảng và số luồng P, đảm bảo công thức và bảng biểu liền mạch không bị cắt giữa các dòng/trang."`  
\- **Kết quả:** AI phát hiện và đề xuất hướng xử lý cho các vấn đề: lỗi viết hoa thừa giữa câu, không đồng bộ ký hiệu , thiếu công thức độ lệch chuẩn mẫu và giải thích chi tiết cơ chế False Sharing ở mục 3.2.3, khoảng trắng kéo giãn ở cột bảng biến môi trường, lặp từ ở tiêu đề Bảng 3.5 và cách khóa ngắt dòng công thức toán.  
\- **Phần đã sử dụng:** Tiếp nhận các gợi ý chỉnh sửa, đồng bộ hóa ký hiệu, bổ sung giải thích False Sharing.  
\- **Chỉnh sửa của nhóm:** Nhóm tự đối chiếu lại từng số liệu trong 7 bảng thực nghiệm với 2 tệp CSV gốc, tự rà soát văn phong trực tiếp trên Overleaf và quyết định giữ lại các phần phù hợp với cấu trúc báo cáo của nhóm.  
\- **Kiểm chứng:** Biên dịch trực tiếp báo cáo trên Overleaf đạt 33 trang với `0 Errors`, `0 Warnings`, `0 Overfull \hbox`; kiểm tra trực quan từng trang bìa, mục lục, bảng số liệu, biểu đồ, mã giả và tài liệu tham khảo trên PDF đầu ra.  
\- **Commit/issue liên quan:** Đồng bộ cập nhật bản báo cáo cuối cùng trên nhánh `main` (tệp `BaoCao_LaTeX/main.tex` và `BaoCao_TTSS_Nhom20.pdf`).

---

## Tuyên bố

Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.


## Tuyên bố

Nhóm chịu trách nhiệm về tính đúng đắn, bản quyền, số liệu thực nghiệm và mọi nội dung đã nộp.
