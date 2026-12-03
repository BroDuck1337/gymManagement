GYM MANAGEMENT - MODULE HOA DON / THANH TOAN / DOANH THU

Cac tep:
- HoaDon.h: khai bao enum va class HoaDon.
- HoaDon.cpp: cai dat cac phuong thuc cua HoaDon.
- QuanLyHoaDonThanhToanDoanhThu.h: khai bao class quan ly hoa don.
- QuanLyHoaDonThanhToanDoanhThu.cpp: cai dat chuc nang quan ly va thong ke.
- main.cpp: chuong trinh chay thu.

Bien dich bang g++:
g++ -std=c++11 main.cpp HoaDon.cpp QuanLyHoaDonThanhToanDoanhThu.cpp -o GymManagement

Chay:
Windows: GymManagement.exe
Linux/macOS: ./GymManagement

Luu y:
- Hay de tat ca cac tep .h va .cpp trong cung mot thu muc khi bien dich theo lenh tren.
- main.cpp hien tai la main dung de kiem tra module nay. Khi ghep vao du an lon,
  neu du an da co main.cpp thi khong copy main.cpp nay vao; chi them cac tep
  HoaDon va QuanLyHoaDonThanhToanDoanhThu vao project.
