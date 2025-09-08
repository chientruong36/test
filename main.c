#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include <ctype.h>
#include <conio.h>
#define MAX 50
#define MIN 1
#define MAXUSERS 10
typedef struct {
    char username[30];
    char password[30];
} User;

User user[MAXUSERS] = {
    {"adminchien","123"},
    {"adminkhoa","123"}
};

typedef struct {
    char Mahoadon[50];
    char Tenkhachhang[50];
    char CCCD[20];
    char GT[5];
    char Phong[10];
    char dayin[11];
    char dayout[11];
    float Tphong;
} khachhang;

// Hàm đăng nhập
int login(){
    char username[30], password[30];
    int attempts = 5; // Số lần thử tối đa

    while (attempts > 0) {
        printf("\n===== DANG NHAP HE THONG =====\n");
        printf("Ten dang nhap: ");
        scanf("%s", username);
        printf("Mat khau: ");
        scanf("%s", password);
        printf("===================================\n");
        // Kiểm tra thông tin đăng nhập
        for (int i = 0; i < MAXUSERS; i++) {
            if (strcmp(username, user[i].username) == 0 && strcmp(password, user[i].password) == 0) {
                printf("Dang nhap thanh cong!!!\n");
                return 1; // Đăng nhập thành công
            }
        }

        attempts--;
        printf("Ten dang nhap hoac mat khau khong dung! Ban con %d lan thu.\n", attempts);
        if (attempts == 0) {
            printf("Ban da het so lan thu. Chuong trinh se thoat.\n");
            return 0; // Thất bại sau 3 lần thử
        }
    }
    return 0;
}

// Hàm chuẩn hóa tên
void chuanHoaTen(char *ten) {
    int len = strlen(ten), i, j;
    while (ten[0] == ' ') {
        for (i = 0; i < len; i++) ten[i] = ten[i + 1];
        len--;
    }
    while (ten[len - 1] == ' ') {
        ten[len - 1] = '\0';
        len--;
    }
    for (i = 0; i < len; i++) {
        if (ten[i] == ' ' && ten[i + 1] == ' ') {
            for (j = i; j < len; j++) ten[j] = ten[j + 1];
            len--;
            i--;
        }
    }
}

// Hàm chuyển về chữ thường
void chuyenVeChuThuong(char *str) {
    for (int i = 0; str[i] != '\0'; i++) {
        str[i] = tolower(str[i]);
    }
}

// Hàm lấy từ cuối cùng trong chuỗi (đã chuẩn hóa)
void layTuCuoiCung(const char *ten, char *tuCuoi) {
    int len = strlen(ten);
    int i = len - 1;
    // Tìm vị trí khoảng trắng cuối cùng
    while (i >= 0 && ten[i] != ' ') {
        i--;
    }
    // Sao chép từ sau khoảng trắng cuối cùng (hoặc từ đầu nếu không có khoảng trắng)
    strcpy(tuCuoi, ten + i + 1);
}

// Hàm tính số ngày ở
int tinhSoNgayO(const char *dayin, const char *dayout) {
    int day_in, month_in, year_in;
    int day_out, month_out, year_out;

    sscanf(dayin, "%d/%d/%d", &day_in, &month_in, &year_in);
    sscanf(dayout, "%d/%d/%d", &day_out, &month_out, &year_out);

    struct tm in = {0}, out = {0};
    in.tm_mday = day_in;
    in.tm_mon = month_in - 1;
    in.tm_year = year_in - 1900;
    out.tm_mday = day_out;
    out.tm_mon = month_out - 1;
    out.tm_year = year_out - 1900;

    time_t time_in = mktime(&in);
    time_t time_out = mktime(&out);

    int soNgayO = (int)((time_out - time_in) / (24 * 60 * 60));
    return (soNgayO < 0) ? 0 : soNgayO;
}

// Hàm tính tiền phòng
void tinhTienPhong(khachhang *kh) {
    int soNgayO = tinhSoNgayO(kh->dayin, kh->dayout);
    float donGia;
    char Lphong = kh->Phong[0];
    if (Lphong == 'A') donGia = 400.000;
    else if (Lphong == 'B') donGia = 300.000;
    else donGia = 200.000;
    kh->Tphong = donGia * soNgayO;
}

// Hàm kiểm tra mã hóa đơn duy nhất
int kiemTraMaHoaDon(khachhang ds[], int n, const char *ma) {
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].Mahoadon, ma) == 0) {
            return 0; // Mã đã tồn tại
        }
    }
    return 1; // Mã hợp lệ
}

// Hàm kiểm tra CCCD duy nhất
int kiemTraTrungCCCD(khachhang ds[], int n, const char *cccd, int excludeIndex) {
    if (excludeIndex != -1 && (excludeIndex < 0 || excludeIndex >= n)) {
        printf("Loi: excludeIndex khong hop le!\n");
        return 0;
    }
    for (int i = 0; i < n; i++) {
        if (i != excludeIndex && strcmp(ds[i].CCCD, cccd) == 0) {
            return 0; // CCCD đã tồn tại
        }
    }
    return 1; // CCCD hợp lệ
}

// Hàm kiểm tra ngày hợp lệ và dayout phải sau dayin
int kiemTraNgayHopLe(const char *dayin, const char *dayout) {
    int d_in, m_in, y_in, d_out, m_out, y_out;
    if (sscanf(dayin, "%d/%d/%d", &d_in, &m_in, &y_in) != 3 ||
        sscanf(dayout, "%d/%d/%d", &d_out, &m_out, &y_out) != 3 ||
        d_in < 1 || d_in > 31 || m_in < 1 || m_in > 12 || y_in < 1900 ||
        d_out < 1 || d_out > 31 || m_out < 1 || m_out > 12 || y_out < 1900) {
        return 0; // Định dạng không hợp lệ
    }

    struct tm in = {0}, out = {0};
    in.tm_mday = d_in; in.tm_mon = m_in - 1; in.tm_year = y_in - 1900;
    out.tm_mday = d_out; out.tm_mon = m_out - 1; out.tm_year = y_out - 1900;
    time_t time_in = mktime(&in);
    time_t time_out = mktime(&out);
    return time_out > time_in; // dayout phải sau dayin
}

// Nhập khách hàng từ bàn phím
void nhapKhachHangTuBanPhim(khachhang *kh, khachhang ds[], int n) {
    do {
        printf("Nhap ma hoa don: ");
        scanf("%s", kh->Mahoadon);
        if (!kiemTraMaHoaDon(ds, n, kh->Mahoadon)) {
            printf("Ma hoa don da ton tai! Nhap lai.\n");
        }
    } while (!kiemTraMaHoaDon(ds, n, kh->Mahoadon));

    printf("Nhap ten khach hang: ");
    scanf(" %[^\n]s", kh->Tenkhachhang);
    chuanHoaTen(kh->Tenkhachhang);

    do
    {
    printf("Nhap so CCCD: ");
    scanf("%s", kh->CCCD);
    if (!kiemTraTrungCCCD(ds, n, kh->CCCD, -1)) {
            printf("So CCCD da ton tai! Vui long nhap lai.\n");
        }
    } while (!kiemTraTrungCCCD(ds, n, kh->CCCD, -1));

    printf("Nhap gioi tinh (Nam/Nu): ");
    scanf("%s", kh->GT);
    while (strcmp(kh->GT, "Nam") != 0 && strcmp(kh->GT, "Nu") != 0) {
        printf("Gioi tinh khong hop le! Nhap lai (Nam/Nu): ");
        scanf("%s", kh->GT);
    }

    printf("Nhap phong (chi nhap so, vi du: A101): ");
    scanf("%s", kh->Phong);

    do {
        printf("Nhap ngay den (dd/mm/yyyy): ");
        scanf("%s", kh->dayin);
        printf("Nhap ngay di (dd/mm/yyyy): ");
        scanf("%s", kh->dayout);
        if (!kiemTraNgayHopLe(kh->dayin, kh->dayout)) {
            printf("Ngay khong hop le hoac ngay di truoc ngay den! Nhap lai.\n");
        }
    } while (!kiemTraNgayHopLe(kh->dayin, kh->dayout));

    tinhTienPhong(kh);
}

// Lưu file
void luufile(const char *tenfile, int n, khachhang KH[]) {
    if (tenfile == NULL || strlen(tenfile) == 0) {
        printf("Loi: Ten file khong hop le!\n");
        return;
    }

    FILE *f = fopen(tenfile, "w");
    if (f == NULL) {
        perror("Loi khi mo file de ghi");
        printf("Khong the tao hoac mo file '%s' de ghi du lieu!\n", tenfile);
        printf("Hay kiem tra:\n");
        printf("- File co dang mo boi chuong trinh khac (Excel, Notepad,...)?\n");
        printf("- Quyen truy cap file co bi han che (Read-only, quyen ghi)?\n");
        printf("- File co nam cung thu muc voi chuong trinh?\n");
        return;
    }
    fprintf(f, "STT,Ma_Hoa_Don,Ho_va_Ten,CCCD,GT,Phong,Ngay_den,Ngay_di\n");
    for (int i = 0; i < n; i++) {
        fprintf(f, "%d,%s,%s,%s,%s,%s,%s,%s\n",
                i + 1, KH[i].Mahoadon, KH[i].Tenkhachhang, KH[i].CCCD, KH[i].GT,
                KH[i].Phong, KH[i].dayin, KH[i].dayout);
    }
    fclose(f);
    printf("Da luu thanh cong vao file '%s'!\n", tenfile);
}

// Đọc file
int docfile(const char *tenfile, khachhang KH[], int max_size) {
    FILE *f = fopen(tenfile, "r");
    if (f == NULL) {
        printf("Loi: Khong the mo file '%s' de doc du lieu!\n", tenfile);
        return 0;
    }
    char line[256];
    int n = 0;
    fgets(line, sizeof(line), f); // Bỏ qua dòng tiêu đề
    while (fgets(line, sizeof(line), f) != NULL && n < max_size) {
        sscanf(line, "%*d,%49[^,],%49[^,],%19[^,],%4[^,],%9[^,],%10[^,],%10[^,]",
               KH[n].Mahoadon, KH[n].Tenkhachhang, KH[n].CCCD, KH[n].GT,
               KH[n].Phong, KH[n].dayin, KH[n].dayout);
        chuanHoaTen(KH[n].Tenkhachhang);

        // Kiểm tra dữ liệu hợp lệ
        if (!kiemTraNgayHopLe(KH[n].dayin, KH[n].dayout)) {
            printf("Du lieu khach hang thu %d co ngay khong hop le, bo qua...\n", n + 1);
            continue;
        }
        if (!kiemTraMaHoaDon(KH, n, KH[n].Mahoadon)) {
            printf("Du lieu khach hang thu %d co ma hoa don trung lap, bo qua...\n", n + 1);
            continue;
        }
        if (!kiemTraTrungCCCD(KH, n, KH[n].CCCD, -1)) {
            printf("Du lieu khach hang thu %d co CCCD trung lap, bo qua...\n", n + 1);
            continue;
        }
        tinhTienPhong(&KH[n]);
        n++;
    }
    fclose(f);
    printf("Doc duoc %d mau tin tu file.\n", n);
    return n;
}

// Hiển thị tiêu đề
void hienThiTieuDe() {
        printf("\n%-5s %-8s %-25s %-12s %-5s %-7s %-12s %-12s %-10s\n",
           "STT", "MHD", "Ho va Ten", "CCCD", "GT", "Phong","Ngay Den", "Ngay Di", "Tien Phong(Nghin VND)");
    printf("-------------------------------------------------------------------------------------------------------------------\n");
}

// Prototype for outonly
void outonly(khachhang KH, int stt);

// Hiển thị tất cả khách hàng
void outall(int n, khachhang KH[]) {
    printf("\nDanh sach khach hang hien tai :\n");
    hienThiTieuDe();
    for (int i = 0; i < n; i++) {
        outonly(KH[i], i + 1);
    }
}

// Hiển thị 1 khách hàng với số thứ tự
void outonly(khachhang KH, int stt) {
    printf("%-5d %-8s %-25s %-12s %-5s %-7s %-12s %-12s %-10.3f\n",
           stt, KH.Mahoadon, KH.Tenkhachhang, KH.CCCD, KH.GT, KH.Phong,
           KH.dayin, KH.dayout, KH.Tphong);
}

// Thêm khách hàng
void themKhachHang(khachhang ds[], int *n, khachhang kh, int viTri) {
    if (*n >= MAX) {
        printf("Danh sach day, khong the them!\n");
        return;
    }
    if (viTri < 0 || viTri > *n) {
        printf("Vi tri khong hop le!\n");
        return;
    }
    for (int i = *n; i > viTri; i--) {
        ds[i] = ds[i - 1];
    }
    ds[viTri] = kh;
    (*n)++;
}

// Thêm khách hàng giữ thứ tự
void themKhachHangGiuThuTu(khachhang ds[], int *n, khachhang kh, int tieuChi, int thuTu) {
    if (*n >= MAX) {
        printf("Danh sach day, khong the chen!\n");
        return;
    }

    // Nếu chưa sắp xếp (tieuChi = 0), chèn vào cuối
    if (tieuChi == 0) {
        ds[*n] = kh;
        (*n)++;
        return;
    }

    int viTri = *n;
    // Tìm vị trí chèn dựa trên tiêu chí sắp xếp hiện tại
    for (int i = 0; i < *n; i++) {
        int shouldInsert = 0;
        switch (tieuChi) {
            case 1: // Theo Tphong
                if (thuTu == 1 && kh.Tphong < ds[i].Tphong) shouldInsert = 1;
                if (thuTu == 2 && kh.Tphong > ds[i].Tphong) shouldInsert = 1;
                break;
            case 2: // Theo Tenkhachhang
                if (thuTu == 1 && strcmp(kh.Tenkhachhang, ds[i].Tenkhachhang) < 0) shouldInsert = 1;
                if (thuTu == 2 && strcmp(kh.Tenkhachhang, ds[i].Tenkhachhang) > 0) shouldInsert = 1;
                break;
            case 3: // Theo soNgayO
                {
                    int soNgayO_kh = tinhSoNgayO(kh.dayin, kh.dayout);
                    int soNgayO_i = tinhSoNgayO(ds[i].dayin, ds[i].dayout);
                    if (thuTu == 1 && soNgayO_kh < soNgayO_i) shouldInsert = 1;
                    if (thuTu == 2 && soNgayO_kh > soNgayO_i) shouldInsert = 1;
                }
                break;
            case 4: // Theo Mahoadon
                if (thuTu == 1 && strcmp(kh.Mahoadon, ds[i].Mahoadon) < 0) shouldInsert = 1;
                if (thuTu == 2 && strcmp(kh.Mahoadon, ds[i].Mahoadon) > 0) shouldInsert = 1;
                break;
        }
        if (shouldInsert) {
            viTri = i;
            break;
        }
    }

    // Dịch chuyển các phần tử để chèn khách hàng mới
    for (int i = *n; i > viTri; i--) {
        ds[i] = ds[i - 1];
    }
    ds[viTri] = kh;
    (*n)++;
    printf("Da them khach hang va giu nguyen thu tu sap xep!\n");
}

// Tìm kiếm theo tiêu chí
void timKiemTheoTieuChi(khachhang ds[], int n, int tieuChi, const char *giaTri) {
    int found = 0;
    printf("\nKet qua tim kiem:\n");
    for (int i = 0; i < n; i++) {
        int match = 0;
        switch (tieuChi) {
            case 1:
                if (strcmp(ds[i].Mahoadon, giaTri) == 0) match = 1;
                break;
            case 2:
                {
                    char tuCuoi[50];
                    layTuCuoiCung(ds[i].Tenkhachhang, tuCuoi);
                    char giaTriLower[50], tuCuoiLower[50];
                    strcpy(giaTriLower, giaTri);
                    strcpy(tuCuoiLower, tuCuoi);
                    chuyenVeChuThuong(giaTriLower);
                    chuyenVeChuThuong(tuCuoiLower);
                    if (strcmp(tuCuoiLower, giaTriLower) == 0) match = 1;
                }
                break;
            case 3:
                if (strcmp(ds[i].CCCD, giaTri) == 0) match = 1;
                break;
            case 4:
                if (ds[i].Phong[0] == giaTri[0]) match = 1;
                break;
        }
        if (match) {
            if ( found == 0 ) hienThiTieuDe();
            outonly(ds[i], i + 1);
            found++;
        }
    }
    if (!found) printf("Khong tim thay khach hang thoa man tieu chi!\n");
}

// Xóa theo tiêu chí
void xoaTheoTieuChi(khachhang ds[], int *n, int tieuChi, const char *giaTri) {
    int count = 0;
    char tempGiaTri[50];
    strcpy(tempGiaTri, giaTri);
    for (int i = 0; tempGiaTri[i]; i++) {
        tempGiaTri[i] = tolower(tempGiaTri[i]);
    }

    for (int i = 0; i < *n; i++) {
        int match = 0;
        switch (tieuChi) {
            case 1:
                if (strcmp(ds[i].Mahoadon, giaTri) == 0) match = 1;
                break;
            case 2:
                if (ds[i].Phong[0] == giaTri[0]) match = 1;
                break;
            case 3:
                if (strcmp(ds[i].GT, giaTri) == 0) match = 1;
                break;
            case 4:
                {
                    char tuCuoi[50];
                    layTuCuoiCung(ds[i].Tenkhachhang, tuCuoi);
                    char giaTriLower[50], tuCuoiLower[50];
                    strcpy(giaTriLower, giaTri);
                    strcpy(tuCuoiLower, tuCuoi);
                    chuyenVeChuThuong(giaTriLower);
                    chuyenVeChuThuong(tuCuoiLower);
                    if (strcmp(tuCuoiLower, giaTriLower) == 0) match = 1;
                }
                break;
        }
        if (match) {
            for (int j = i; j < *n - 1; j++) {
                ds[j] = ds[j + 1];
            }
            (*n)--;
            count++;
            i--;
        }
    }
    if (count > 0) {
        printf("Da xoa %d khach hang thoa man tieu chi.\n", count);
    } else {
        printf("Khong tim thay khach hang thoa man tieu chi de xoa!\n");
    }
}

// Sắp xếp theo tiêu chí
void sapXepTheoTieuChi(khachhang ds[], int n, int tieuChi, int thuTu) {
    for (int i = 0; i < n - 1; i++) {
        for (int j = i + 1; j < n; j++) {
            int swap = 0;
            switch (tieuChi) {
                case 1:
                    if (thuTu == 1 && ds[i].Tphong > ds[j].Tphong) swap = 1;
                    if (thuTu == 2 && ds[i].Tphong < ds[j].Tphong) swap = 1;
                    break;
                case 2:
                    if (thuTu == 1 && strcmp(ds[i].Tenkhachhang, ds[j].Tenkhachhang) > 0) swap = 1;
                    if (thuTu == 2 && strcmp(ds[i].Tenkhachhang, ds[j].Tenkhachhang) < 0) swap = 1;
                    break;
                case 3:
                    {
                        int soNgayO_i = tinhSoNgayO(ds[i].dayin, ds[i].dayout);
                        int soNgayO_j = tinhSoNgayO(ds[j].dayin, ds[j].dayout);
                        if (thuTu == 1 && soNgayO_i > soNgayO_j) swap = 1;
                        if (thuTu == 2 && soNgayO_i < soNgayO_j) swap = 1;
                    }
                    break;
                case 4:
                    {
                    if (thuTu == 1 && strcmp(ds[i].Mahoadon, ds[j].Mahoadon) > 0) swap = 1;
                    if (thuTu == 2 && strcmp(ds[i].Mahoadon, ds[j].Mahoadon) < 0) swap = 1;
                    }
                    break;
            }
            if (swap) {
                khachhang temp = ds[i];
                ds[i] = ds[j];
                ds[j] = temp;
            }
        }
    }
    printf("Da sap xep danh sach!\n");
}

// Hàm chỉnh sửa thông tin khách hàng
void chinhSuaKhachHang(khachhang ds[], int n) {
    char maHoaDon[50];
    printf("\nNhap ma hoa don cua khach hang can chinh sua: ");
    scanf("%s", maHoaDon);

    int foundIndex = -1;
    for (int i = 0; i < n; i++) {
        if (strcmp(ds[i].Mahoadon, maHoaDon) == 0) {
            foundIndex = i;
            break;
        }
    }

    if (foundIndex == -1) {
        printf("Khong tim thay khach hang voi ma hoa don '%s'!\n", maHoaDon);
        return;
    }

    printf("Da tim thay khach hang:\n");
    hienThiTieuDe();
    outonly(ds[foundIndex], foundIndex + 1);

    int luaChon;
    do {
        menuChinhSua();
        printf("Nhap lua chon: ");
        scanf("%d", &luaChon);

        switch (luaChon) {
            case 1: // Chỉnh sửa tên khách hàng
                printf("Nhap ten khach hang moi: ");
                scanf(" %[^\n]s", ds[foundIndex].Tenkhachhang);
                chuanHoaTen(ds[foundIndex].Tenkhachhang);
                printf("Da cap nhat ten khach hang!\n");
                break;
            case 2: // Chỉnh sửa CCCD
                do
                {
                printf("Nhap so CCCD moi: ");
                scanf("%s", ds[foundIndex].CCCD);
                if (!kiemTraTrungCCCD(ds, n, ds[foundIndex].CCCD, foundIndex)) {
                printf("So CCCD da ton tai! Vui long nhap lai.\n");
                    }
                } while (!kiemTraTrungCCCD(ds, n, ds[foundIndex].CCCD, foundIndex));
                printf("Da cap nhat so CCCD!\n");
                break;
            case 3: // Chỉnh sửa giới tính
                printf("Nhap gioi tinh moi (Nam/Nu): ");
                scanf("%s", ds[foundIndex].GT);
                while (strcmp(ds[foundIndex].GT, "Nam") != 0 && strcmp(ds[foundIndex].GT, "Nu") != 0) {
                    printf("Gioi tinh khong hop le! Nhap lai (Nam/Nu): ");
                    scanf("%s", ds[foundIndex].GT);
                }
                printf("Da cap nhat gioi tinh!\n");
                break;
            case 4: // Chỉnh sửa số phòng
                printf("Nhap so phong moi (chi nhap so, vi du: A101): ");
                scanf("%s", ds[foundIndex].Phong);
                printf("Da cap nhat so phong!\n");
                break;
            case 5: // Chỉnh sửa ngày đến
                printf("Nhap ngay den moi (dd/mm/yyyy): ");
                scanf("%s", ds[foundIndex].dayin);
                if (!kiemTraNgayHopLe(ds[foundIndex].dayin, ds[foundIndex].dayout)) {
                    printf("Ngay den khong hop le hoac ngay di truoc ngay den! Nhap lai.\n");
                    printf("Nhap ngay den (dd/mm/yyyy): ");
                    scanf("%s", ds[foundIndex].dayin);
                }
                tinhTienPhong(&ds[foundIndex]); // Cập nhật tiền phòng sau khi thay đổi ngày
                printf("Da cap nhat ngay den va tien phong!\n");
                break;
            case 6: // Chỉnh sửa ngày đi
                printf("Nhap ngay di moi (dd/mm/yyyy): ");
                scanf("%s", ds[foundIndex].dayout);
                if (!kiemTraNgayHopLe(ds[foundIndex].dayin, ds[foundIndex].dayout)) {
                    printf("Ngay di khong hop le hoac ngay di truoc ngay den! Nhap lai.\n");
                    printf("Nhap ngay di (dd/mm/yyyy): ");
                    scanf("%s", ds[foundIndex].dayout);
                }
                tinhTienPhong(&ds[foundIndex]); // Cập nhật tiền phòng sau khi thay đổi ngày
                printf("Da cap nhat ngay di va tien phong!\n");
                break;
            case 7: // Chỉnh sửa toàn bộ thông tin
                {
                    khachhang khMoi;
                    strcpy(khMoi.Mahoadon, ds[foundIndex].Mahoadon); // Giữ nguyên mã hóa đơn
                    printf("Nhap ten khach hang: ");
                    scanf(" %[^\n]s", khMoi.Tenkhachhang);
                    chuanHoaTen(khMoi.Tenkhachhang);

                    do
                    {
                    printf("Nhap so CCCD: ");
                    scanf("%s", khMoi.CCCD);
                    if (!kiemTraTrungCCCD(ds, n, khMoi.CCCD, foundIndex)) {
                        printf("So CCCD da ton tai! Vui long nhap lai.\n");
                        }
                    } while (!kiemTraTrungCCCD(ds, n, khMoi.CCCD, foundIndex));

                    printf("Nhap gioi tinh (Nam/Nu): ");
                    scanf("%s", khMoi.GT);
                    while (strcmp(khMoi.GT, "Nam") != 0 && strcmp(khMoi.GT, "Nu") != 0) {
                        printf("Gioi tinh khong hop le! Nhap lai (Nam/Nu): ");
                        scanf("%s", khMoi.GT);
                    }

                    printf("Nhap phong (chi nhap so, vi du: A101): ");
                    scanf("%s", khMoi.Phong);

                    do {
                        printf("Nhap ngay den (dd/mm/yyyy): ");
                        scanf("%s", khMoi.dayin);
                        printf("Nhap ngay di (dd/mm/yyyy): ");
                        scanf("%s", khMoi.dayout);
                        if (!kiemTraNgayHopLe(khMoi.dayin, khMoi.dayout)) {
                            printf("Ngay khong hop le hoac ngay di truoc ngay den! Nhap lai.\n");
                        }
                    } while (!kiemTraNgayHopLe(khMoi.dayin, khMoi.dayout));

                    tinhTienPhong(&khMoi);
                    ds[foundIndex] = khMoi;
                    printf("Da cap nhat toan bo thong tin khach hang!\n");
                }
                break;
            case 8:
                printf("Hoan tat chinh sua!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
        }

        // Hiển thị thông tin khách hàng sau mỗi lần chỉnh sửa
        if (luaChon != 9) {
            printf("\nThong tin khach hang sau khi cap nhat:\n");
            hienThiTieuDe();
            outonly(ds[foundIndex], foundIndex + 1);
        }
    } while (luaChon != 8);
}

// Thống kê
void thongKe(khachhang ds[], int n) {
    if (n == 0) {
        printf("\nKhong co du lieu de thong ke!\n");
        return;
    }

    // Mảng để lưu các loại phòng duy nhất (giả sử tối đa 10 loại phòng)
    char loaiPhongDuyNhat[10];
    int soLoaiPhong = 0;
    float tongTien[10] = {0}; // Mảng lưu tổng tiền tương ứng với từng loại

    // Tìm các loại phòng duy nhất và tính tổng tiền
    for (int i = 0; i < n; i++) {
        int daTonTai = 0;
        // Kiểm tra xem loại phòng đã tồn tại trong mảng chưa
        for (int j = 0; j < soLoaiPhong; j++) {
            if (loaiPhongDuyNhat[j] == ds[i].Phong[0]) {
                daTonTai = 1;
                tongTien[j] += ds[i].Tphong;
                break;
            }
        }
        // Nếu chưa tồn tại, thêm vào mảng
        if (!daTonTai && soLoaiPhong < 10) {
            loaiPhongDuyNhat[soLoaiPhong] = ds[i].Phong[0];
            tongTien[soLoaiPhong] = ds[i].Tphong;
            soLoaiPhong++;
        }
    }

    // Hiển thị kết quả
    printf("\n=== THONG KE THEO LOAI PHONG ===\n");
    printf("%-13s %-15s\n", "Loai phong", "Tong tien(Nghin VND)");
    printf("----------------------------\n");
    for (int i = 0; i < soLoaiPhong; i++) {
        printf("%-13c %-15.3f\n", loaiPhongDuyNhat[i], tongTien[i]);
    }
    printf("----------------------------\n");

    // Tính và hiển thị tổng tất cả
    float tongTatCa = 0;
    for (int i = 0; i < soLoaiPhong; i++) {
        tongTatCa += tongTien[i];
    }
    printf("Tong cong tat ca: %.3f Nghin VND\n", tongTatCa);
}

// Hàm in hóa đơn khách hàng
void inHoaDonKhachHang(khachhang ds[], int n) {
    int tieuChiIn = menuInHoaDon();

    if (tieuChiIn < 1 || tieuChiIn > 3) {
        printf("Tieu chi khong hop le!\n");
        choNguoiDungTiepTuc();
        return;
    }

    char giaTri[50];
    printf("Nhap gia tri tim kiem: ");
    scanf("%s", giaTri);

    int found = 0;
    int indices[MAX]; // Mảng lưu chỉ số của các khách hàng tìm thấy
    for (int i = 0; i < n; i++) {
        int match = 0;
        switch (tieuChiIn) {
            case 1: // Theo mã hóa đơn
                if (strcmp(ds[i].Mahoadon, giaTri) == 0) match = 1;
                break;
            case 2: // Theo tên khách hàng
            {
                char tuCuoi[50];
                layTuCuoiCung(ds[i].Tenkhachhang, tuCuoi);
                char giaTriLower[50], tuCuoiLower[50];
                strcpy(giaTriLower, giaTri);
                strcpy(tuCuoiLower, tuCuoi);
                chuyenVeChuThuong(giaTriLower);
                chuyenVeChuThuong(tuCuoiLower);
                if (strcmp(tuCuoiLower, giaTriLower) == 0) match = 1;
                break;
            }
            case 3: // Theo số CCCD
                if (strcmp(ds[i].CCCD, giaTri) == 0) match = 1;
                break;
        }
        if (match) {
            indices[found] = i;
            found++;
        }
    }

    if (found == 0) {
        printf("Khong tim thay khach hang voi gia tri '%s'!\n", giaTri);
    } else if (tieuChiIn == 2 && found > 1) {
        // Nếu tìm theo tên và có nhiều khách hàng trùng tên
        printf("\nDanh sach khach hang trung ten:\n");
        hienThiTieuDe();
        for (int j = 0; j < found; j++) {
            int i = indices[j];
            outonly(ds[i], j + 1); // Sử dụng hàm outonly để hiển thị
        }
        printf("Nhap STT cua khach hang de in hoa don (1-%d): ", found);
        int stt;
        scanf("%d", &stt);
        if (stt < 1 || stt > found) {
            printf("STT khong hop le!\n");
        } else {
            taoHoaDon(ds[indices[stt - 1]]);
        }
    } else {
        // Nếu tìm theo mã hóa đơn, CCCD, hoặc chỉ có 1 khách hàng trùng tên
        taoHoaDon(ds[indices[0]]);
        if (tieuChiIn != 2 && found > 1) {
            printf("Canh bao: Co %d khach hang thoa man tieu chi, chi in hoa don cua khach hang dau tien!\n", found);
        }
    }
    choNguoiDungTiepTuc();
}

// Menu thêm khách hàng
void menu_themKhachHang() {
    printf("===================================\n\n");
    printf("1. Them khach hang vao vi tri dau.\n");
    printf("2. Them khach hang vao vi tri cuoi.\n");
    printf("3. Them khach hang vao vi tri ban muon.\n");
    printf("4. Them khach hang giu nguyen thu tu.\n");
    printf("===================================\n\n");
}

// Hiển thị bảng giá
void hienThiBangGia() {
    printf("\n===== BANG GIA PHONG KHACH SAN =====\n");
    printf("Loai phong A: 400 Nghin VND/ngay\n");
    printf("Loai phong B: 300 Nghin VND/ngay\n");
    printf("Loai phong khac: 200 Nghin VND/ngay\n");
    printf("====================================\n\n");
}

//Tạo hóa đơn
void taoHoaDon(khachhang kh) {
    printf("\n===== HOA DON THANH TOAN =====\n");
    printf("Ma hoa don: %s\n", kh.Mahoadon);
    printf("Ten khach hang: %s\n", kh.Tenkhachhang);
    printf("Phong: %s\n", kh.Phong);
    printf("Ngay den: %s\n", kh.dayin);
    printf("Ngay di: %s\n", kh.dayout);
    printf("So ngay o: %d\n", tinhSoNgayO(kh.dayin, kh.dayout));
    printf("Tong tien phong: %.3f Nghin VND\n", kh.Tphong);
    printf("=============================\n");
}

// Menu in hóa đơn
int menuInHoaDon() {
    printf("\n===== IN HOA DON KHACH HANG =====\n");
    printf("1. Theo ma hoa don\n");
    printf("2. Theo ten khach hang\n");
    printf("3. Theo so CCCD\n");
    printf("=================================\n");
    printf("Nhap tieu chi tim kiem: ");
    int tieuChiIn;
    scanf("%d", &tieuChiIn);
    return tieuChiIn;
}

// Menu chính
void hienThiMenu() {
    system("cls");
    tennhom();
    printf("\n===== MENU QUAN LY KHACH SAN =====\n");
    printf("1. Hien thi bang gia\n");
    printf("2. Nhap du lieu tu file\n");
    printf("3. Hien thi danh sach khach hang\n");
    printf("4. Them khach hang (tu ban phim)\n");
    printf("5. Tim kiem khach hang\n");
    printf("6. Xoa khach hang\n");
    printf("7. Sap xep danh sach\n");
    printf("8. Thong ke\n");
    printf("9. Chinh sua thong tin khach hang\n");
    printf("10. In hoa don khach hang\n");
    printf("0. Thoat\n");
    printf("=================================\n");
}

// Menu chỉnh sửa khách hàng
void menuChinhSua() {
    printf("\n===== CHON TIEU CHI CHINH SUA =====\n");
    printf("1. Ten khach hang\n");
    printf("2. So CCCD\n");
    printf("3. Gioi tinh\n");
    printf("4. Phong\n");
    printf("5. Ngay den\n");
    printf("6. Ngay di\n");
    printf("7. Toan bo thong tin\n");
    printf("8. Hoan tat chinh sua\n");
    printf("=================================\n");
}

// Menu tìm kiếm
void menuTimKiem() {
    printf("\n===== TIM KIEM KHACH HANG =====\n");
    printf("1. Theo ma hoa don\n");
    printf("2. Theo ten khach hang\n");
    printf("3. Theo so CCCD\n");
    printf("4. Theo loai phong\n");
    printf("=================================\n");
}

// Menu xóa
void menuXoa() {
    printf("\n===== XOA KHACH HANG =====\n");
    printf("1. Theo ma hoa don\n");
    printf("2. Theo loai phong\n");
    printf("3. Theo gioi tinh\n");
    printf("4. Theo ten khach hang\n");
    printf("=================================\n");
}

// Menu sắp xếp
void menuSapXep() {
    printf("\n===== SAP XEP DANH SACH =====\n");
    printf("1. Theo tien phong\n");
    printf("2. Theo ten khach hang\n");
    printf("3. Theo so ngay o\n");
    printf("4. Theo ma hoa don\n");
    printf("=================================\n");
    printf("Chon thu tu sap xep:\n");
    printf("1. Tang dan\n");
    printf("2. Giam dan\n");
    printf("=================================\n");
}

//Tên Nhóm
void tennhom(){
    printf("======CHU DE : QUAN LI KHACH HANG O KHACH SAN======\n");
    printf("                    NHOM: 8.\n");
    printf("Thanh Vien: NGUYEN PHUOC ANH KHOA.  MSSV:102240034.\n");
    printf("Thanh Vien: TRUONG DINH CHIEN.      MSSV:102240017.\n");
    printf("===================================================\n");
}

// Chờ người dùng
void choNguoiDungTiepTuc() {
    printf("\nNhan phim bat ky de tiep tuc...\n");
    getch();
}

int main() {
     tennhom();
     if (!login()) {
        return 1; // Thoát chương trình nếu đăng nhập thất bại
    }
    choNguoiDungTiepTuc();
    khachhang ds[MAX], kh;
    int n = 0, luaChon, viTri, tieuChi, thuTu;
    char giaTri[50], luachonYN;
    char filename[100] = "khachhang.csv"; // Tên file mặc định
    // Biến lưu tiêu chí và thứ tự sắp xếp hiện tại
    int tieuChiHienTai = 0; // 0: chưa sắp xếp, 1: Tphong, 2: Tenkhachhang, 3: soNgayO, 4: Mahoadon
    int thuTuHienTai = 1;   // 1: tăng dần, 2: giảm dần
    do {
        hienThiMenu();
        printf("Nhap lua chon: ");
        scanf("%d", &luaChon);
        switch (luaChon) {
            case 1:
                hienThiBangGia();
                choNguoiDungTiepTuc();
                break;
            case 2:
                printf("Nhap ten file (vi du: khachhang.csv, nhap Enter de su dung mac dinh): ");
                getchar(); // Xóa bộ đệm
                fgets(filename, sizeof(filename), stdin);
                filename[strcspn(filename, "\n")] = '\0'; // Xóa ký tự newline
                if (strlen(filename) == 0) {
                    strcpy(filename, "khachhang.csv"); // Sử dụng tên mặc định nếu người dùng không nhập
                }
                n = docfile(filename, ds, MAX);
                if (n < MIN || n > MAX) {
                    printf("So luong mau tin phai tu %d den %d\n", MIN, MAX);
                    n = 0;
                } else {
                    printf("Da doc %d khach hang tu file %s.\n", n, filename);
                }
                choNguoiDungTiepTuc();
                break;
            case 3:
                if (n == 0 ) printf("\nHien tai chua co khach hang nao!!!\n");
                else outall(n, ds);
                choNguoiDungTiepTuc();
                break;
            case 4:
                printf("\nNhap thong tin khach hang moi:\n");
                nhapKhachHangTuBanPhim(&kh, ds, n);
                menu_themKhachHang();
                printf("Nhap lua chon: ");
                int luaChonThem;
                scanf("%d", &luaChonThem);
                switch (luaChonThem) {
                    case 1:
                        themKhachHang(ds, &n, kh, 0);
                        break;
                    case 2:
                        themKhachHang(ds, &n, kh, n);
                        break;
                    case 3:
                        printf("Moi nhap vi tri can them: ");
                        scanf("%d", &viTri);
                        themKhachHang(ds, &n, kh, viTri - 1);
                        break;
                    case 4:
                        themKhachHangGiuThuTu(ds, &n, kh, tieuChiHienTai, thuTuHienTai);
                        break;
                    default:
                        printf("Lua chon khong hop le!\n");
                        choNguoiDungTiepTuc();
                        continue; // Quay lại menu chính nếu lựa chọn không hợp lệ
                }
                outall(n, ds);
                // Ghi trực tiếp vào file sau khi sắp xếp
                printf("\nCo muon luu vao file hay khong(y/n) : ");
                scanf(" %c", &luachonYN);
                if(luachonYN == 'y' || luachonYN == 'Y')  luufile(filename, n, ds);
                choNguoiDungTiepTuc();
                break;
            case 5:
                outall(n, ds);
                menuTimKiem();
                printf("Nhap tieu chi tim kiem: ");
                scanf("%d", &tieuChi);
                printf("Nhap gia tri tim kiem: ");
                scanf("%s", giaTri);
                timKiemTheoTieuChi(ds, n, tieuChi, giaTri);
                choNguoiDungTiepTuc();
                break;
            case 6:
                outall(n, ds);
                menuXoa();
                printf("Nhap tieu chi xoa: ");
                scanf("%d", &tieuChi);
                printf("Nhap gia tri xoa: ");
                scanf("%s", giaTri);
                xoaTheoTieuChi(ds, &n, tieuChi, giaTri);
                outall(n, ds);
                // Ghi trực tiếp vào file sau khi xóa
                printf("\nCo muon luu vao file hay khong(y/n) : ");
                scanf(" %c", &luachonYN);
                if(luachonYN == 'y' || luachonYN == 'Y')  luufile(filename, n, ds);
                choNguoiDungTiepTuc();
                break;
            case 7:
                menuSapXep();
                printf("Nhap tieu chi sap xep: ");
                scanf("%d", &tieuChi);
                printf("Nhap thu tu sap xep: ");
                scanf("%d", &thuTu);
                sapXepTheoTieuChi(ds, n, tieuChi, thuTu);
                // Cập nhật tiêu chí và thứ tự hiện tại
                tieuChiHienTai = tieuChi;
                thuTuHienTai = thuTu;
                outall(n, ds);
                // Ghi trực tiếp vào file sau khi sắp xếp
                printf("\nCo muon luu vao file hay khong(y/n) : ");
                scanf(" %c", &luachonYN);
                if(luachonYN == 'y' || luachonYN == 'Y')  luufile(filename, n, ds);
                choNguoiDungTiepTuc();
                break;
            case 8:
                outall(n, ds);
                thongKe(ds, n);
                choNguoiDungTiepTuc();
                break;
            case 9:
                outall(n, ds);
                chinhSuaKhachHang(ds, n);
                break;
            case 10:
                outall(n, ds);
                inHoaDonKhachHang(ds, n);
                break;
            case 0:
                printf("Thoat chuong trinh!\n");
                break;
            default:
                printf("Lua chon khong hop le!\n");
                choNguoiDungTiepTuc();
        }
    } while (luaChon != 0);

    return 0;
}
