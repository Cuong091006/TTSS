import csv
import os
import matplotlib.pyplot as plt

GOC = os.path.dirname(os.path.abspath(__file__))
RES_DIR = os.path.join(GOC, "results")
CHART_DIR = os.path.join(RES_DIR, "charts")
os.makedirs(CHART_DIR, exist_ok=True)


def doc_csv(ten_file):
    with open(os.path.join(RES_DIR, ten_file), "r", encoding="utf-8-sig") as f:
        return list(csv.DictReader(f))


def tim_dong(ds, **dieu_kien):
    for dong in ds:
        if all(dong[k] == str(v) for k, v in dieu_kien.items()):
            return dong
    return None


def dinh_dang_3_bieu_do(axes, ds_luong):
    tieu_de = ["Thời gian chạy (median, s)", "Speedup", "Efficiency"]
    nhan_y = ["Thời gian (s)", "Speedup", "Efficiency"]
    for i in range(3):
        axes[i].set_title(tieu_de[i])
        axes[i].set_xlabel("Số luồng")
        axes[i].set_ylabel(nhan_y[i])
        axes[i].set_xticks(ds_luong)
        axes[i].grid(True, linestyle=":", alpha=0.6)
        axes[i].legend(fontsize=8)


# 1. Bai A1: Tich vo huong theo so luong
def ve_tich_vo_huong(ds):
    ds_luong = [1, 2, 4, 8]
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    fig.suptitle("Bài A1 - Tích vô hướng 2 vector theo số luồng", fontsize=13, fontweight="bold")

    for n in [1000000, 10000000, 100000000]:
        tg, sp, ef = [], [], []
        for t in ds_luong:
            d = tim_dong(ds, kich_thuoc=n, phien_ban="song_song", so_luong=t)
            tg.append(float(d["median_s"]))
            sp.append(float(d["speedup"]))
            ef.append(float(d["efficiency"]))
        nhan = f"N = {n // 1000000}M"
        axes[0].plot(ds_luong, tg, marker="o", label=nhan)
        axes[1].plot(ds_luong, sp, marker="o", label=nhan)
        axes[2].plot(ds_luong, ef, marker="o", label=nhan)

    axes[1].plot(ds_luong, ds_luong, "--", color="gray", label="Lý tưởng")
    axes[2].axhline(1.0, linestyle="--", color="gray", label="Lý tưởng")
    dinh_dang_3_bieu_do(axes, ds_luong)
    plt.tight_layout()
    plt.savefig(os.path.join(CHART_DIR, "1_dot_product_scaling.png"), dpi=150)
    plt.close()


# 2. Bai A2: Histogram theo so luong (N = 100M, 256 bins)
def ve_histogram_theo_luong(ds):
    ds_luong = [1, 2, 4, 8]
    fig, axes = plt.subplots(1, 3, figsize=(15, 4.5))
    fig.suptitle("Bài A2 - Histogram theo số luồng (N = 100M, 256 bins)", fontsize=13, fontweight="bold")

    cac_duong = [
        ("uniform", "atomic", "Atomic (uniform)", "--", "s"),
        ("skewed", "atomic", "Atomic (skewed)", "--", "^"),
        ("uniform", "cuc_bo", "Local + Reduction (uniform)", "-", "o"),
        ("skewed", "cuc_bo", "Local + Reduction (skewed)", "-", "D"),
    ]
    for dist, kieu, nhan, net, diem in cac_duong:
        tg, sp, ef = [], [], []
        for t in ds_luong:
            d = tim_dong(ds, kich_thuoc=100000000, phan_phoi=dist, so_bin=256, so_luong=t)
            tg.append(float(d[kieu + "_median_s"]))
            sp.append(float(d[kieu + "_speedup"]))
            ef.append(float(d[kieu + "_efficiency"]))
        axes[0].plot(ds_luong, tg, linestyle=net, marker=diem, label=nhan)
        axes[1].plot(ds_luong, sp, linestyle=net, marker=diem, label=nhan)
        axes[2].plot(ds_luong, ef, linestyle=net, marker=diem, label=nhan)

    axes[1].plot(ds_luong, ds_luong, ":", color="gray", label="Lý tưởng")
    axes[2].axhline(1.0, linestyle=":", color="gray", label="Lý tưởng")
    dinh_dang_3_bieu_do(axes, ds_luong)
    plt.tight_layout()
    plt.savefig(os.path.join(CHART_DIR, "2_histogram_scaling_threads.png"), dpi=150)
    plt.close()


# Ham dung chung ve bieu do cot so sanh 3 phuong an (Uniform vs Skewed)
def ve_bieu_do_cot(ds, tieu_de, ten_truc_x, nhan_x, ds_tham_so, ten_anh):
    vi_tri = [0, 1, 2]
    w = 0.25
    fig, axes = plt.subplots(1, 2, figsize=(13, 4.8))
    fig.suptitle(tieu_de, fontsize=12, fontweight="bold")

    for i, dist in enumerate(["uniform", "skewed"]):
        tuan_tu, atomic, cuc_bo = [], [], []
        for n, b in ds_tham_so:
            d = tim_dong(ds, kich_thuoc=n, phan_phoi=dist, so_bin=b, so_luong=8)
            tuan_tu.append(float(d["tuan_tu_median_s"]))
            atomic.append(float(d["atomic_median_s"]))
            cuc_bo.append(float(d["cuc_bo_median_s"]))

        ax = axes[i]
        ax.bar([x - w for x in vi_tri], tuan_tu, w, label="Tuần tự")
        ax.bar(vi_tri, atomic, w, label="Atomic")
        ax.bar([x + w for x in vi_tri], cuc_bo, w, label="Local + Reduction")
        ax.set_title("Phân phối " + dist)
        ax.set_xlabel(ten_truc_x)
        ax.set_ylabel("Thời gian median (s)")
        ax.set_xticks(vi_tri)
        ax.set_xticklabels(nhan_x)
        ax.grid(True, axis="y", linestyle=":", alpha=0.6)
        ax.legend()

    plt.tight_layout()
    plt.savefig(os.path.join(CHART_DIR, ten_anh), dpi=150)
    plt.close()


if __name__ == "__main__":
    ve_tich_vo_huong(doc_csv("dot_product_results.csv"))
    ds_hist = doc_csv("histogram_results.csv")
    ve_histogram_theo_luong(ds_hist)

    # 3. So sanh Uniform vs Skewed qua 3 kich thuoc (8 luong, 256 bins)
    ve_bieu_do_cot(
        ds_hist,
        "So sánh Atomic vs Local+Reduction: Uniform và Skewed (8 luồng, 256 bins)",
        "Kích thước dữ liệu (N)",
        ["10M", "100M", "500M"],
        [(10000000, 256), (100000000, 256), (500000000, 256)],
        "3_histogram_uniform_vs_skewed.png",
    )

    # 4. So sanh it bin (16) vs nhieu bin (256) (N = 100M, 8 luong)
    ve_bieu_do_cot(
        ds_hist,
        "So sánh ít bin (16) vs nhiều bin (256) - N = 100M, 8 luồng",
        "Số bin",
        ["16", "64", "256"],
        [(100000000, 16), (100000000, 64), (100000000, 256)],
        "4_histogram_bins_comparison.png",
    )
    print("Da ve xong 4 bieu do tai:", CHART_DIR)
