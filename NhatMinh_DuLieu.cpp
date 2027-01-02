// Khúc Nhật Minh · Dữ liệu, nghịch thế, kiểm thử và phát lại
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

struct KetQua {
    vector<string> duongdi;
    string huong;
    int moRong = 0;
    int soBangLuu = 0;   // số bàn nhiều nhất trong cấu trúc kiểm tra lặp
    int soLanDFS = 0;    // số lượt thử ngưỡng của DFS
    double thoiGian = 0;
};// tách kết quả khỏi phần in để đo thời gian chính xác hơn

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

const string tieuDe = "Khúc Nhật Minh · Dữ liệu, nghịch thế, kiểm thử và phát lại";
// Chuỗi mẫu từ kết quả C++ đã kiểm tra, không dùng để tìm kiếm.
const map<string, string> loiGiai = {
    {"123456078", "RR"},
    {"123450786", "D"},
    {"120453786", "DD"},
    {"152403786", "URDD"},
    {"152483076", "RUURDD"},
    {"052183476", "DDRUURDD"},
    {"582103476", "ULDDRUURDD"},
    {"582173046", "RUULDDRUURDD"},
    {"082573146", "DDRUULDDRUURDD"},
    {"872503146", "ULDDRUULDDRUURDD"},
    {"872543016", "UURDDLUURDDLUURRDD"},
    {"870542163", "DDLUULDDRUULDDRUURDD"},
    {"847502163", "URDDLUULDDRUULDDRUURDD"},
    {"847562013", "RUURDDLUULDDRUULDDRUURDD"},
    {"123408765", "DRULDR"},
    {"102853476", "DLDRUURDD"},
    {"213456870", "UULDDLUURRDDLULURDLDRR"},
    {"867254301", "UULDDRRUULDLDRRUULDLDRRUULLDDRR"},
};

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

    auto mau = loiGiai.find(batdau);
    if (!hienThi) {
        if (mau == loiGiai.end()) return -3;
        return (int)kiemTraLai(batdau, mau->second).size()-1;
    }
    if (mau != loiGiai.end()) cout << "Chuoi mau: " << mau->second << " (Enter de dung)\n";
    else cout << "Ban moi. Dung main.cpp neu can tim loi giai.\n";
    while (true) {
        cout << "Nhap chuoi UDLR de phat lai hoac 0 de ve menu > ";
        KetQua kq;
        if (!getline(cin, kq.huong) || kq.huong == "0") break;
        if (kq.huong.empty() && mau != loiGiai.end()) kq.huong = mau->second;
        for (char& c : kq.huong) c = (char)toupper((unsigned char)c);
        try {
            kq.duongdi = kiemTraLai(batdau, kq.huong);
            cout << "Hop le, den dich sau " << kq.huong.size() << " buoc.\n";
            if (mau != loiGiai.end())
                cout << (kq.huong.size() == mau->second.size() ? "Toi uu.\n" : "Chua toi uu.\n");
            inDuongDi(kq, true);
        }
        catch (const invalid_argument& e) { cout << e.what() << "\n"; }
    }
    return k;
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
