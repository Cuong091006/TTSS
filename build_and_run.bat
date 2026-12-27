@echo off
chcp 65001 >nul
setlocal enabledelayedexpansion

set "GOC=%~dp0"
set "DOT_DIR=%GOC%Tích vô hướng"
set "HIST_DIR=%GOC%Histogram"
set "RES_DIR=%GOC%results"
set "CHE_DO=%~1"
if not exist "%RES_DIR%" mkdir "%RES_DIR%"

REM 1. Bien dich 2 chuong trinh
echo [1/4] Bien dich Bai A1...
pushd "%DOT_DIR%"
g++ -std=c++17 -O2 -fopenmp -I.. main_dot_product.cpp dot_product_tuan_tu.cpp dot_product_song_song.cpp ../sinh_du_lieu.cpp -o dot_product.exe
if errorlevel 1 (popd & exit /b 1)
popd

echo [2/4] Bien dich Bai A2...
pushd "%HIST_DIR%"
g++ -std=c++17 -O2 -fopenmp -I.. main_histogram.cpp histogram_tuan_tu.cpp histogram_atomic.cpp histogram_local_reduction.cpp ../sinh_du_lieu.cpp -o histogram.exe
if errorlevel 1 (popd & exit /b 1)
popd

REM Sao luu file input mau
copy /y "%DOT_DIR%\input_dot_product.txt" "%DOT_DIR%\input_dot_product.bak" >nul
copy /y "%HIST_DIR%\input_histogram.txt" "%HIST_DIR%\input_histogram.bak" >nul

REM 2. Chay Bai A1 -> results\dot_product_results.csv
echo [3/4] Chay thuc nghiem Bai A1...
set "DOT_CSV=%RES_DIR%\dot_product_results.csv"
echo kich_thuoc,phien_ban,so_luong,khoi_tao_s,median_s,min_s,max_s,std_s,speedup,efficiency,kiem_tra> "%DOT_CSV%"
pushd "%DOT_DIR%"
for %%N in (1000000 10000000 100000000) do call :chay_dot %%N
popd

REM 3. Chay Bai A2 -> results\histogram_results.csv
echo [4/4] Chay thuc nghiem Bai A2...
set "HIST_CSV=%RES_DIR%\histogram_results.csv"
echo kich_thuoc,phan_phoi,so_bin,so_luong,so_lan_lap,khoi_tao_s,tuan_tu_median_s,tuan_tu_min_s,tuan_tu_max_s,tuan_tu_std_s,atomic_median_s,atomic_min_s,atomic_max_s,atomic_std_s,atomic_speedup,atomic_efficiency,cuc_bo_median_s,cuc_bo_min_s,cuc_bo_max_s,cuc_bo_std_s,cuc_bo_speedup,cuc_bo_efficiency,kiem_tra> "%HIST_CSV%"
pushd "%HIST_DIR%"
for %%N in (10000000 100000000 500000000) do (
    for %%D in (uniform skewed) do (
        for %%B in (16 64 256) do (
            for %%T in (1 2 4 8) do call :chay_hist %%N %%D %%B %%T
        )
    )
)
popd

REM Khoi phuc file input mau
move /y "%DOT_DIR%\input_dot_product.bak" "%DOT_DIR%\input_dot_product.txt" >nul
move /y "%HIST_DIR%\input_histogram.bak" "%HIST_DIR%\input_histogram.txt" >nul
echo Hoan tat! Ket qua duoc luu trong thu muc results\
endlocal
exit /b 0

REM --- Ham chay 1 kich thuoc Bai A1 ---
:chay_dot
echo   Dot product: N=%1
> input_dot_product.txt echo %1 -10 10 1 2
dot_product.exe
set "KT=FAIL"
findstr /c:"kiemTraDungDan=PASS" output.txt >nul && set "KT=PASS"
for /f "tokens=2 delims==" %%a in ('findstr /b "thoiGianKhoiTao=" output.txt') do set "KHOI_TAO=%%a"
set "KHOI_TAO=%KHOI_TAO:s=%"

for /f "tokens=5,7,9,11 delims== " %%a in ('findstr /b "tuanTu " output.txt') do (
    set "A=%%a" & set "B=%%b" & set "C=%%c" & set "D=%%d"
    echo %1,tuan_tu,1,%KHOI_TAO%,!A:s=!,!B:s=!,!C:s=!,!D:s=!,1.000000,1.000000,%KT%>> "%DOT_CSV%"
)
for /f "tokens=2,6,8,10,12,14,16 delims== " %%a in ('findstr /b "soLuong=" output.txt') do (
    set "A=%%b" & set "B=%%c" & set "C=%%d" & set "D=%%e"
    echo %1,song_song,%%a,%KHOI_TAO%,!A:s=!,!B:s=!,!C:s=!,!D:s=!,%%f,%%g,%KT%>> "%DOT_CSV%"
)
exit /b 0

REM --- Ham chay 1 cau hinh Bai A2 ---
:chay_hist
REM Mac dinh rut gon bot cac to hop 500M; dung "build_and_run.bat full" de chay du 72 cau hinh
if /i not "%CHE_DO%"=="full" if "%1"=="500000000" if not "%4"=="8" if not "%3"=="256" exit /b 0

echo   Histogram: N=%1, dist=%2, bin=%3, luong=%4
(echo %1 %3 %4 5 & echo %2) > input_histogram.txt
histogram.exe
set "KT=FAIL"
findstr /c:"kiemTraDungDan=PASS" output.txt >nul && set "KT=PASS"
for /f "tokens=2 delims==" %%a in ('findstr /b "thoiGianKhoiTao_s=" output.txt') do set "KHOI_TAO=%%a"
for /f "tokens=2,4,6,8 delims== " %%a in ('findstr /b "tuanTu_median_s=" output.txt') do set "SEQ=%%a,%%b,%%c,%%d"
for /f "tokens=2,4,6,8,10,12 delims== " %%a in ('findstr /b "atomic_median_s=" output.txt') do set "ATOM=%%a,%%b,%%c,%%d,%%e,%%f"
for /f "tokens=2,4,6,8,10,12 delims== " %%a in ('findstr /b "cucBo_median_s=" output.txt') do set "LOC=%%a,%%b,%%c,%%d,%%e,%%f"
echo %1,%2,%3,%4,5,%KHOI_TAO%,%SEQ%,%ATOM%,%LOC%,%KT%>> "%HIST_CSV%"
exit /b 0
