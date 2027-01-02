// Nguyễn Hải Đăng · BFS và DFS cải tiến (IDA*)
// Chạy riêng tệp này với C++17. Không cần tệp dữ liệu đi kèm.
#include<iostream>
#include<vector>
#include<queue>
#include<cmath>
#include<algorithm>
#include<string>
#include<fstream>
#include<sstream>
#include<iomanip>
#include<chrono>
#include<unordered_map>
#include<map>
#include<filesystem>
#include<stdexcept>
#include<cctype>
#include<climits>
#ifdef _WIN32
#ifndef NOMINMAX
#define NOMINMAX
#endif
#include<windows.h>
#endif
using namespace std;

const string DICH = "123456780";
const string HUONG = "UDLR";

int timkhong(const string& bang) {
    for (int i = 0; i < 9; i++) {
        if (bang[i] == '0')
            return i;
    }
    return -1;
}// tìm vị trí của số 0

int manhattan(const string& bang) {
    int tong = 0;

    for (int i = 0; i < 9; i++) {

        if (bang[i] == '0')
            continue;

        int giatri = bang[i] - '1';
        tong += abs(i/3 - giatri/3)
              + abs(i%3 - giatri%3);
    }

    return tong;
}// tổng độ lệch hàng và cột của 8 quân so với đích, bỏ qua số 0

int timBang(const vector<string>& danhsachbang, const string& bang) {

    for (int i = 0; i < (int)danhsachbang.size(); i++) {

        if (danhsachbang[i] == bang)
            return i;
    }

    return -1;
}// tìm chỉ số để tra danhsachG, còn hangdoi.top() mới chọn bảng có f nhỏ nhất

struct KetQua {
    vector<string> duongdi;
    string huong;
    int moRong = 0;
    int soBangLuu = 0;   // số bàn nhiều nhất trong cấu trúc kiểm tra lặp
    int soLanDFS = 0;    // số lượt thử ngưỡng của DFS
    double thoiGian = 0;
};// tách kết quả khỏi phần in để đo thời gian chính xác hơn

// Dùng chung cho BFS, A* và DFS. i = 0, 1, 2, 3 ứng với lên, xuống, trái, phải.
int timViTriMoi(int pos, int i) {

    int buoc[] = {-3, 3, -1, 1};
    int hang = pos / 3;
    int cot = pos % 3;

    if (i == 0 && hang == 0)
        return -1;
    if (i == 1 && hang == 2)
        return -1;
    if (i == 2 && cot == 0)
        return -1;
    if (i == 3 && cot == 2)
        return -1;

    return pos + buoc[i];
}

// BFS xét lần lượt từng lớp. Mỗi bước tốn 1 nên lần đầu gặp là đường ngắn nhất.
// cha[bangMoi] vừa đánh dấu đã gặp vừa giúp lần ngược từ đích về ban đầu.
KetQua BFS(string batdau) {

    queue<string> hangdoi;
    unordered_map<string, string> cha;
    KetQua ketqua;

    hangdoi.push(batdau);
    cha[batdau] = "";

    while (!hangdoi.empty()) {

        string hienTai = hangdoi.front();
        hangdoi.pop();

        if (hienTai == DICH) {

            while (hienTai != "") {
                ketqua.duongdi.push_back(hienTai);
                hienTai = cha.at(hienTai);
            }

            ketqua.soBangLuu = (int)cha.size();
            reverse(ketqua.duongdi.begin(), ketqua.duongdi.end());
            return ketqua;
        }

        ketqua.moRong++;
        int pos = timkhong(hienTai);

        for (int i = 0; i < 4; i++) {

            int vitriMoi = timViTriMoi(pos, i);

            if (vitriMoi == -1)
                continue;

            string bangMoi = hienTai;
            swap(bangMoi[pos], bangMoi[vitriMoi]);

            if (cha.count(bangMoi) == 0) {
                cha[bangMoi] = hienTai;
                hangdoi.push(bangMoi);
            }
        }
    }

    return ketqua;
}

// DFS cải tiến (IDA*) duyệt sâu dần theo ngưỡng f = g + h.
// DFS đi hết một nhánh trong ngưỡng rồi quay lui để thử nhánh khác.
// Trả về -1 nếu đã đến đích, còn lại trả về f nhỏ nhất vượt ngưỡng.
int DFS(vector<string>& duongdi, int gioiHan, KetQua& ketqua) {

    string hienTai = duongdi.back();
    int g = (int)duongdi.size() - 1;
    int h = manhattan(hienTai);
    int f = g + h;

    ketqua.soBangLuu = max(ketqua.soBangLuu, (int)duongdi.size());

    if (f > gioiHan)
        return f;

    if (hienTai == DICH)
        return -1;

    ketqua.moRong++;
    int pos = timkhong(hienTai);
    int gioiHanMoi = INT_MAX;

    for (int i = 0; i < 4; i++) {

        int vitriMoi = timViTriMoi(pos, i);

        if (vitriMoi == -1)
            continue;

        string bangMoi = hienTai;
        swap(bangMoi[pos], bangMoi[vitriMoi]);

        // Chỉ tránh lặp trong nhánh đang đi, không lưu mọi bảng từng xét.
        if (timBang(duongdi, bangMoi) != -1)
            continue;

        duongdi.push_back(bangMoi);
        int k = DFS(duongdi, gioiHan, ketqua);

        if (k == -1)
            return -1;  // giữ nguyên duongdi khi đã tìm thấy đích

        duongdi.pop_back();  // quay lui
        gioiHanMoi = min(gioiHanMoi, k);
    }

    return gioiHanMoi;
}

KetQua DFS_CaiTien(string batdau) {

    KetQua ketqua;
    vector<string> duongdi;
    duongdi.push_back(batdau);

    int gioiHan = manhattan(batdau);

    while (gioiHan != INT_MAX) {

        ketqua.soLanDFS++;
        int gioiHanMoi = DFS(duongdi, gioiHan, ketqua);

        if (gioiHanMoi == -1) {
            ketqua.duongdi = duongdi;
            return ketqua;
        }

        gioiHan = gioiHanMoi;
    }

    return ketqua;
}

// Suy ra chuỗi hướng từ vị trí số 0 ở hai bảng liên tiếp.
string layHuong(const vector<string>& duongdi) {

    string huong;

    for (int i = 1; i < (int)duongdi.size(); i++) {

        int buoc = timkhong(duongdi[i]) - timkhong(duongdi[i-1]);

        if (buoc == -3) huong += 'U';
        else if (buoc == 3) huong += 'D';
        else if (buoc == -1) huong += 'L';
        else if (buoc == 1) huong += 'R';
        else throw logic_error("Vi tri so 0 khong hop le.");
    }

    return huong;
}

// Đọc được 123456078, 9 số cách nhau bằng dấu cách hoặc 3 hàng.
// Không ghép '10 2 3 4 5 6 7 8' thành một bảng hợp lệ.
string docBang(string dulieu) {

    if (dulieu.substr(0, 3) == "\xEF\xBB\xBF")
        dulieu.erase(0, 3); // bỏ BOM nếu tệp lưu dưới dạng UTF-8 BOM

    istringstream nhap(dulieu);
    vector<string> ds;
    string x, batdau;

    while (nhap >> x)
        ds.push_back(x);

    for (int i = 0; i < (int)ds.size(); i++) {

        if (ds.size() == 3 && ds[i].size() != 3)
            return "";

        if (ds.size() != 1 && ds.size() != 3 && ds[i].size() != 1)
            return "";

        batdau += ds[i];
    }

    return batdau;
}

string docFile(const filesystem::path& tenFile) {

    ifstream file(tenFile);

    if (!file)
        throw runtime_error("Khong mo duoc tep " + tenFile.string());

    ostringstream dulieu;
    dulieu << file.rdbuf();

    return docBang(dulieu.str());
}

int demNghichThe(const string& batdau) {

    int nghichThe = 0;

    for (int i = 0; i < 9; i++) {

        for (int j = i + 1; j < 9; j++) {

            if (batdau[i] != '0' &&
                batdau[j] != '0' &&
                batdau[i] > batdau[j]) {

                nghichThe++;
            }
        }
    }

    return nghichThe;
}

// -2 là sai dữ liệu, -1 là vô nghiệm, 0 là đã ở đích, 1 là cần chạy thuật toán.
int kiemTraBang(const string& batdau, string& loi) {

    loi = "";

    if (batdau.length() != 9) {
        loi = "Can dung 9 so tu 0 den 8.";
        return -2;
    }

    vector<int> kiemtra(9, 0);

    for (int i = 0; i < 9; i++) {

        if (batdau[i] < '0' || batdau[i] > '8') {
            loi = "O thu " + to_string(i+1) + " khong phai so tu 0 den 8.";
            return -2;
        }

        int so = batdau[i] - '0';
        kiemtra[so]++;

        if (kiemtra[so] > 1) {
            loi = "Trung so " + to_string(so) + ".";
            return -2;
        }
    }

    if (batdau == DICH)
        return 0;

    int nghichThe = demNghichThe(batdau);

    if (nghichThe % 2 != 0)
        return -1;

    return 1;
}

// Tự đi lại từ đầu bằng tọa độ, không gọi timViTriMoi.
// So lại cả từng bảng trung gian với đường do thuật toán trả về.
vector<string> kiemTraLai(string batdau, const string& huong) {

    vector<string> duongdi;
    duongdi.push_back(batdau);

    for (int i = 0; i < (int)huong.size(); i++) {

        int pos = timkhong(batdau);
        int hang = pos / 3;
        int cot = pos % 3;

        if (huong[i] == 'U') hang--;
        else if (huong[i] == 'D') hang++;
        else if (huong[i] == 'L') cot--;
        else if (huong[i] == 'R') cot++;
        else throw invalid_argument("Sai ky hieu o buoc " + to_string(i+1));

        if (hang < 0 || hang > 2 || cot < 0 || cot > 2)
            throw invalid_argument("Vuot bien o buoc " + to_string(i+1));

        swap(batdau[pos], batdau[hang*3 + cot]);
        duongdi.push_back(batdau);
    }

    if (batdau != DICH)
        throw invalid_argument("Da het chuoi nhung chua den dich.");

    return duongdi;
}

void inBang(const string& bang) {

    for (int j = 0; j < 9; j++) {

        cout << bang[j] << " ";

        if (j % 3 == 2)
            cout << endl;
    }
}

void inDuongDi(const KetQua& hienTai, bool tungBuoc) {

    int i = 0;
    int soBuoc = (int)hienTai.duongdi.size() - 1;

    while (i <= soBuoc) {

        cout << "\nBuoc " << i << "/" << soBuoc;

        if (i > 0)
            cout << "   " << hienTai.huong[i-1];

        if (i == soBuoc)
            cout << "   DICH";

        cout << endl;
        inBang(hienTai.duongdi[i]);

        if (!tungBuoc) {
            i++;
            continue;
        }

        cout << "Enter: tiep | b: lui | r: tu dau | q: thoat xem > ";

        string x;
        if (!getline(cin, x) || x == "q")
            break;

        if (x == "b") i = max(0, i-1);
        else if (x == "r") i = 0;
        else if (x == "") i++;
    }
}

// Đáp án chỉ dùng để đối chiếu SAU khi giải, không truyền cho thuật toán.
struct BangMau {
    string ma;
    string bang;
    int mongDoi;
};

const vector<BangMau> boDe = {
    {"sample",      "123456078", 2},
    {"p00",         "123456780", 0},
    {"p01",         "123450786", 1},
    {"p02",         "120453786", 2},
    {"p04",         "152403786", 4},
    {"p06",         "152483076", 6},
    {"p08",         "052183476", 8},
    {"p10",         "582103476", 10},
    {"p12",         "582173046", 12},
    {"p14",         "082573146", 14},
    {"p16",         "872503146", 16},
    {"p18",         "872543016", 18},
    {"p20",         "870542163", 20},
    {"p22",         "847502163", 22},
    {"p24",         "847562013", 24},
    {"unsolvable",  "123456870", -1},
    {"invalid",     "123456770", -2}
};

const vector<BangMau> boTuTao = {
    {"hai_loi",     "123408765", 6},
    {"khac_loi",    "102853476", 9},
    {"xung_dot",    "213456870", 22},
    {"sau31",       "867254301", 31},
    {"le",          "213456780", -1},
    {"lap0",        "123456700", -2},
    {"thieu",       "12345678", -2},
    {"thua",        "1234567801", -2},
    {"chu",         "12345x780", -2},
    {"ngoai",       "123456790", -2}
};

void inDanhSach(const vector<BangMau>& danhsach, int batdau) {

    for (int i = 0; i < (int)danhsach.size(); i++) {

        cout << right << setw(2) << batdau + i << ". "
             << left << setw(12) << danhsach[i].ma
             << setw(14) << danhsach[i].bang;

        if (i % 2 == 1 || i == (int)danhsach.size() - 1)
            cout << endl;
    }
}

// Chọn theo số thứ tự. Chuỗi 9 số, kể cả có số 0 đầu, vẫn là một bàn mới.
const BangMau* chonMau(int i) {

    if (i <= 0 || i > (int)(boDe.size() + boTuTao.size()))
        return nullptr;

    if (i <= (int)boDe.size())
        return &boDe[i-1];

    return &boTuTao[i-1-boDe.size()];
}

// Có thể nhập liền 9 số hoặc gõ 3 hàng như tệp mẫu.
string nhapBang(string dong) {

    istringstream nhap(dong);
    string x, tiep;
    int dem = 0;

    while (nhap >> x)
        dem++;

    if ((dem == 3 && docBang(dong).size() != 9) || (dem == 1 && x.size() == 3)) {
        for (int i = 0; i < 2; i++) {
            if (!getline(cin, tiep))
                break;
            dong += " " + tiep;
        }
    }

    return docBang(dong);
}

const string ten[] = {"BFS", "DFS cải tiến (IDA*)"};
KetQua (*const giai[])(string) = {BFS, DFS_CaiTien};
const int soThuatToan = sizeof(giai) / sizeof(giai[0]);
const string tieuDe = "Nguyễn Hải Đăng · BFS và DFS cải tiến (IDA*)";

int xuLy(string batdau, bool hienThi) {
    string loi;
    int k = kiemTraBang(batdau, loi);
    if (hienThi) {
        if (k == -2) cout << "Du lieu sai: " << loi << "\n";
        else {
            inBang(batdau);
            cout << "So nghich the: " << demNghichThe(batdau) << "\n";
            if (k == -1) cout << "Vo nghiem.\n";
            if (k == 0) cout << "Da o dich, 0 buoc.\n";
        }
    }
    if (k <= 0) return k;

    int buoc = -1;
    for (int i = 0; i < soThuatToan; i++) {
        auto dau = chrono::steady_clock::now();
        KetQua kq = giai[i](batdau);
        auto cuoi = chrono::steady_clock::now();
        kq.thoiGian = chrono::duration<double, milli>(cuoi - dau).count();
        kq.huong = layHuong(kq.duongdi);
        if (kiemTraLai(batdau, kq.huong) != kq.duongdi)
            throw logic_error("Duong di khong hop le.");
        if (buoc >= 0 && buoc != (int)kq.huong.size())
            throw logic_error("So buoc khac BFS.");
        buoc = (int)kq.huong.size();
        if (hienThi) {
            cout << "\n" << ten[i] << ": " << buoc << " buoc | " << kq.huong
                 << "\nMo rong: " << kq.moRong << " | Bang luu: " << kq.soBangLuu
                 << " | " << fixed << setprecision(6) << kq.thoiGian << " ms\n";
            if (kq.soLanDFS) cout << "So luot thu nguong: " << kq.soLanDFS << "\n";
            inDuongDi(kq, false);
        }
    }
    return buoc;
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif


    cout << "\n" << tieuDe << "\n";
    inDanhSach(boDe, 1);
    inDanhSach(boTuTao, 18);
    string dong;
    while (true) {
        cout << "\nNhap so mau 1-27, ban 9 so, f doc tep, t thu 27 mau, q thoat > ";
        if (!getline(cin, dong) || dong == "q" || dong == "Q") break;
        if (dong.empty()) continue;
        try {
            if (dong == "t") {
                int dung = 0;
                for (int i = 1; i <= 27; i++) {
                    const BangMau& mau = *chonMau(i);
                    int buoc = xuLy(mau.bang, false);
                    bool dat = buoc == mau.mongDoi;
                    cout << mau.ma << "  " << (dat ? "PASS" : "FAIL") << "\n";
                    dung += dat;
                }
                cout << "Tong dat: " << dung << "/27\n";
                continue;
            }
            string batdau;
            if (dong == "f") {
                cout << "Duong dan tep: ";
                if (!getline(cin, dong)) break;
                batdau = docFile(dong);
            }
            else if (dong.size() <= 2 && dong.find_first_not_of("0123456789") == string::npos) {
                const BangMau* mau = chonMau(stoi(dong));
                if (!mau) throw invalid_argument("Chon tu 1 den 27.");
                batdau = mau->bang;
            }
            else batdau = nhapBang(dong);
            xuLy(batdau, true);
        }
        catch (const exception& loi) {
            cout << "Loi: " << loi.what() << "\n";
        }
    }
    return 0;
}
