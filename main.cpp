// Bản tổng hợp độc lập, C++17. Mỗi tệp trong gói là một chương trình riêng.
// Hướng di chuyển luôn là hướng của ô trống (số 0).
// A* chọn bảng có f = g + h nhỏ nhất trong TOÀN BỘ hàng đợi.
// g là số bước đã đi. h là ước lượng số bước còn lại.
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
const string ten[] = {"BFS", "A* Manhattan", "DFS cải tiến (IDA*)"};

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

struct Node {

    string bang;
    int g;
    int h;
    int f;
    int thuTu;

    vector<string> duongdi;
};// lưu trạng thái hiện tại và các bảng đã đi qua

struct SoSanh {

    bool operator()(const Node& a, const Node& b) const {

        if (a.f != b.f)
            return a.f > b.f;

        // Khi hòa f, ưu tiên g lớn hơn, sau đó ưu tiên bảng vào trước.
        if (a.g != b.g)
            return a.g < b.g;

        return a.thuTu > b.thuTu;
    }
};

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

// A* với khoảng cách Manhattan. Trả về kết quả để so sánh với BFS và DFS.
KetQua thuattoasncore(string batdau) {

    priority_queue<Node, vector<Node>, SoSanh> hangdoi;

    vector<string> danhsachbang;
    vector<int> danhsachG;
    KetQua ketqua;
    int thuTu = 0;

    // Tạo Node ban đầu
    Node dau;

    dau.bang = batdau;
    dau.g = 0;
    dau.h = manhattan(batdau);

    dau.f = dau.g + dau.h;
    dau.thuTu = thuTu++;
    dau.duongdi.push_back(batdau);

    hangdoi.push(dau);

    danhsachbang.push_back(batdau);
    danhsachG.push_back(0);

    while (!hangdoi.empty()) {

        Node hienTai = hangdoi.top();
        hangdoi.pop();

        int vitriHienTai = timBang(danhsachbang, hienTai.bang);

        // Bỏ qua Node cũ nếu đã tìm được đường ngắn hơn tới bảng này.
        if (hienTai.g != danhsachG[vitriHienTai])
            continue;

        // Chỉ kết luận khi lấy đích ra khỏi hàng đợi.
        if (hienTai.bang == DICH) {
            ketqua.duongdi = hienTai.duongdi;
            ketqua.soBangLuu = (int)danhsachbang.size();
            return ketqua;
        }

        ketqua.moRong++;
        int pos = timkhong(hienTai.bang);

        // Sinh các trạng thái mới
        for (int i = 0; i < 4; i++) {

            int vitriMoi = timViTriMoi(pos, i);

            if (vitriMoi == -1)
                continue;

            string bangMoi = hienTai.bang;

            swap(bangMoi[pos], bangMoi[vitriMoi]);

            int gMoi = hienTai.g + 1;

            int vitri = timBang(danhsachbang, bangMoi);

            if (vitri == -1 || gMoi < danhsachG[vitri]) {

                if (vitri == -1) {

                    danhsachbang.push_back(bangMoi);
                    danhsachG.push_back(gMoi);
                }
                else {

                    danhsachG[vitri] = gMoi;
                }

                int hMoi = manhattan(bangMoi);

                Node moi;

                moi.bang = bangMoi;
                moi.g = gMoi;
                moi.h = hMoi;
                moi.f = gMoi + hMoi;
                moi.thuTu = thuTu++;

                // Sao chép đường đi cha và thêm bước mới
                moi.duongdi = hienTai.duongdi;
                moi.duongdi.push_back(bangMoi);

                hangdoi.push(moi);
            }
        }
    }

    return ketqua;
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

struct SoLieu {
    string batdau, loi;
    int soBuoc;
    KetQua ketqua[3];
};

// Chạy trên cùng bảng, luân phiên thứ tự. Đồng hồ chỉ đo các hàm giải.
SoLieu soSanh(string batdau, int soLan = 1) {

    if (soLan < 1)
        throw invalid_argument("Can it nhat 1 lan chay.");

    SoLieu ds;
    ds.batdau = batdau;
    ds.soBuoc = kiemTraBang(batdau, ds.loi);

    if (ds.soBuoc <= 0)
        return ds;

    vector<double> thoigian[3];

    for (int lan = 0; lan < soLan; lan++) {

        for (int i = 0; i < 3; i++) {

            int k = (lan + i) % 3;
            KetQua kq;

            auto dau = chrono::steady_clock::now();

            if (k == 0)
                kq = BFS(batdau);
            else if (k == 1)
                kq = thuattoasncore(batdau);
            else
                kq = DFS_CaiTien(batdau);

            auto cuoi = chrono::steady_clock::now();

            thoigian[k].push_back(chrono::duration<double, milli>(cuoi - dau).count());

            kq.huong = layHuong(kq.duongdi);

            if (kiemTraLai(batdau, kq.huong) != kq.duongdi)
                throw logic_error("Sai bang trung gian cua " + ten[k]);

            if (lan == 0 && k == 0)
                ds.soBuoc = (int)kq.huong.size();

            if ((int)kq.huong.size() != ds.soBuoc)
                throw logic_error("So buoc khac BFS o " + ten[k]);

            ds.ketqua[k] = kq;
        }
    }

    for (int i = 0; i < 3; i++) {

        sort(thoigian[i].begin(), thoigian[i].end());

        // Lấy trung vị, nếu số lần chẵn thì lấy trung bình hai giá trị giữa.
        ds.ketqua[i].thoiGian = (thoigian[i][(soLan-1)/2] + thoigian[i][soLan/2])/2;
    }

    return ds;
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

bool thuChuoi(const SoLieu& ds, string huong) {

    if (ds.soBuoc < 0)
        return false;

    for (char& x : huong)
        x = (char)toupper((unsigned char)x);

    try {
        kiemTraLai(ds.batdau, huong);
    }
    catch (const invalid_argument& loi) {
        cout << loi.what() << endl;
        return false;
    }

    cout << "Hop le, da den dich sau " << huong.size() << " buoc. ";

    if ((int)huong.size() == ds.soBuoc) {
        cout << "Toi uu!" << endl;
        return true;
    }

    cout << "Chua toi uu. Chi can " << ds.soBuoc << " buoc." << endl;
    return false;
}

// setw đếm byte. Bù các byte phụ của chữ tiếng Việt để cột tên rộng 22 ký tự.
int doRongTen(const string& thuatToan) {
    int rong = 22;
    for (unsigned char c : thuatToan) {
        if ((c & 0xC0) == 0x80)
            rong++;
    }
    return rong;
}

void inKetQua(const SoLieu& ds, bool inHet) {

    if (ds.soBuoc == -2) {
        cout << "Trang thai khong hop le! " << ds.loi << endl;
        return;
    }

    cout << "\nTrang thai ban dau:\n";
    inBang(ds.batdau);
    cout << "So nghich the: " << demNghichThe(ds.batdau) << endl;

    if (ds.soBuoc == -1) {
        cout << "Bang hop le nhung khong the giai vi so nghich the le!\n";
        return;
    }

    if (ds.soBuoc == 0) {
        cout << "Da o dich! 0 buoc, chuoi huong rong.\n";
        return;
    }

    cout << "\nTim thay loi giai!\n";
    cout << "So buoc di chuyen toi thieu: " << ds.soBuoc << endl;
    cout << "U = Len, D = Xuong, L = Trai, R = Phai (huong cua so 0)\n\n";
    cout << "Thuat toan             Buoc   Mo rong   Bang luu     Thoi gian(ms)    Huong\n";

    for (int i = 0; i < 3; i++) {

        const KetQua& kq = ds.ketqua[i];

        cout << left << setw(doRongTen(ten[i])) << ten[i] << right << setw(5) << kq.huong.size()
             << setw(10) << kq.moRong << setw(11) << kq.soBangLuu
             << fixed << setprecision(6) << setw(18) << kq.thoiGian
             << "    " << kq.huong << endl;
    }

    cout << ten[2] << " thu " << ds.ketqua[2].soLanDFS << " nguong. "
         << "Bang luu = so bang toi da trong cau truc chong lap.\n";

    if (ds.ketqua[0].huong != ds.ketqua[1].huong ||
        ds.ketqua[0].huong != ds.ketqua[2].huong)
        cout << "Co cac chuoi huong khac nhau.\n";

    cout << "Da kiem tra ca 3 chuoi: tung buoc hop le, cung den dich va cung so buoc.\n";

    if (inHet) {
        for (int i = 0; i < 3; i++) {

            cout << "\n" << ten[i] << ": " << ds.ketqua[i].huong << endl;

            int j = 0;
            while (j < i && ds.ketqua[j].huong != ds.ketqua[i].huong)
                j++;

            if (j < i)
                cout << "Cac bang trung gian giong " << ten[j] << " o tren.\n";
            else
                inDuongDi(ds.ketqua[i], false);
        }
    }
}

void xemLai(const SoLieu& ds) {

    if (ds.soBuoc <= 0)
        return;

    while (true) {

        cout << "\n1. BFS   2. A*   3. " << ten[2] << "   4. In het\n"
             << "5. Kiem tra chuoi tu nhap   0. Quay lai\nChon: ";

        string x;
        if (!getline(cin, x) || x == "0")
            return;

        if (x == "1" || x == "2" || x == "3")
            inDuongDi(ds.ketqua[x[0]-'1'], true);
        else if (x == "4")
            inKetQua(ds, true);
        else if (x == "5") {
            string huong;
            cout << "Nhap chuoi huong viet lien (vi du RR): ";
            if (getline(cin, huong))
                thuChuoi(ds, huong);
        }
        else
            cout << "Lua chon khong hop le.\n";
    }
}

// Đọc hai cột case,steps của bộ đề.
map<string, int> docDapAn(const filesystem::path& tenFile) {

    ifstream file(tenFile);
    map<string, int> dapan;
    string dong;

    if (!getline(file, dong))
        throw runtime_error("Khong doc duoc expected.csv.");

    if (dong.substr(0, 3) == "\xEF\xBB\xBF")
        dong.erase(0, 3);
    if (dong != "case,steps" && dong != "case,steps\r")
        throw runtime_error("Tieu de phai la case,steps.");

    while (getline(file, dong)) {

        if (dong == "" || dong == "\r")
            continue;

        istringstream nhap(dong);
        string ma, thua;
        int buoc;

        if (!getline(nhap, ma, ',') || ma.empty() || !(nhap >> buoc) ||
            nhap >> thua || buoc < -2 || dapan.count(ma))
            throw runtime_error("Dong dap an khong hop le: " + dong);

        dapan[ma] = buoc;
    }

    if (dapan.empty())
        throw runtime_error("Tep dap an rong.");

    return dapan;
}

// Các bàn mẫu có sẵn trong chương trình, kể cả khi chỉ có tệp .cpp.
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

void inMenu() {

    cout << "\n==================== GIAI 8-PUZZLE ====================\n"
         << "  BO DE CUA GIANG VIEN\n";
    inDanhSach(boDe, 1);
    cout << "\n  BO TU TAO\n";
    inDanhSach(boTuTao, (int)boDe.size() + 1);
    cout << "\nt. Chay ca bo de            m. Chay ca bo tu tao\n"
         << "f. Doc tep khac             q. Thoat\n"
         << "Chon so mau (1-27) hoac nhap ban moi (9 so): ";
}

// Chọn theo số thứ tự. Chuỗi 9 số, kể cả có số 0 đầu, vẫn là một bàn mới.
const BangMau* chonMau(int i) {

    if (i <= 0 || i > (int)(boDe.size() + boTuTao.size()))
        return nullptr;

    if (i <= (int)boDe.size())
        return &boDe[i-1];

    return &boTuTao[i-1-boDe.size()];
}

bool chayBoTest(string thuMuc, int soLan, string tenFile,
                const vector<BangMau>& duPhong = {}) {

    if (soLan < 1 || soLan > 101)
        throw runtime_error("So lan chay phai tu 1 den 101.");

    if (!tenFile.empty() && (filesystem::exists(tenFile) ||
        filesystem::path(tenFile).extension() != ".csv"))
        throw runtime_error("Hay chon tep .csv moi de khong ghi de du lieu.");

    map<string, SoLieu> danhsach;

    map<string, int> dapan;

    // Nếu chạy riêng .cpp không có thư mục data, dùng các mẫu đã nhúng.
    // Khi có thư mục, luôn dùng tệp thực để phát hiện lỗi thiếu tệp hay sai đáp án.
    bool mauCoSan = !duPhong.empty() && !filesystem::exists(thuMuc);
    if (mauCoSan) {
        cout << "Dung bo mau co san trong chuong trinh. Vui long cho...\n";
        for (const BangMau& mau : duPhong)
            danhsach[mau.ma] = soSanh(mau.bang, soLan);

        for (const BangMau& mau : duPhong)
            dapan[mau.ma] = mau.mongDoi;
    }
    else {
        cout << "Dang chay bo test trong " << thuMuc << " ...\n";
        for (const auto& tep : filesystem::directory_iterator(thuMuc)) {

            if (!tep.is_regular_file() || tep.path().extension() != ".txt")
                continue;

            string ma = tep.path().stem().string();

            if (ma == "README" || ma == "readme")
                continue;

            danhsach[ma] = soSanh(docFile(tep.path()), soLan);
        }

        if (danhsach.empty())
            throw runtime_error("Khong co tep ban co .txt.");

        // Sau khi giải hết các bảng mới đọc expected.csv để đối chiếu.
        dapan = docDapAn(thuMuc + "/expected.csv");
    }

    int dung = 0, dungCSV = 0;
    bool thieu = false;

    for (const auto& x : dapan) {
        if (!danhsach.count(x.first)) {
            cout << "THIEU TEP " << x.first << ".txt\n";
            thieu = true;
        }
    }

    ofstream file;
    if (!tenFile.empty()) {
        file.open(tenFile);
        if (!file)
            throw runtime_error("Khong tao duoc tep ket qua.");

        file << "case,status,source,expected,algorithm,steps,expanded,stored,"
             << "median_ms,runs,dfs_rounds,moves,verdict\n";
    }

    cout << "\nThoi gian trung vi cua " << soLan << " lan chay (ms).\n"
         << "Bang luu la so bang lon nhat trong cau truc chong lap.\n"
         << "-1: vo nghiem, -2: sai du lieu.\n\n"
         << "Ma           Mong doi  Thuc te  Thuat toan             Mo rong   Bang luu"
         << "          ms     Kiem tra\n";

    for (const auto& x : danhsach) {

        string ma = x.first;
        const SoLieu& ds = x.second;

        // Bộ 04_Puzzle mô tả hai ca này trong README, không có dòng trong CSV.
        string nguon = mauCoSan ? "embedded" : "expected.csv";
        int mongDoi = -3;

        if (dapan.count(ma))
            mongDoi = dapan[ma];
        else if (ma == "unsolvable" || ma == "invalid") {
            nguon = "README.txt";
            mongDoi = (ma == "invalid" ? -2 : -1);
        }
        else
            nguon = "none";

        string ketluan = "FAIL";
        if (mongDoi == ds.soBuoc) {
            ketluan = "PASS";
            dung++;
            if (nguon == "expected.csv")
                dungCSV++;
        }
        else if (nguon == "none")
            ketluan = "NO_REFERENCE";

        string trangThai = "SOLVED";
        if (ds.soBuoc == -2) trangThai = "INVALID";
        if (ds.soBuoc == -1) trangThai = "UNSOLVABLE";
        if (ds.soBuoc == 0) trangThai = "GOAL";

        int soDong = ds.soBuoc > 0 ? 3 : 1;
        string dapAn = nguon == "none" ? "?" : to_string(mongDoi);

        for (int i = 0; i < soDong; i++) {

            const KetQua& kq = ds.ketqua[i];
            string thuatToan = ds.soBuoc > 0 ? ten[i] : "Kiem tra dau";
            string thoiGian = ds.soBuoc > 0 ? to_string(kq.thoiGian) : "";

            cout << left << setw(13) << ma << right << setw(8) << dapAn
                 << setw(9) << ds.soBuoc << "  " << left << setw(doRongTen(thuatToan)) << thuatToan
                 << right << setw(8) << kq.moRong << setw(11) << kq.soBangLuu
                 << setw(13) << thoiGian << "     " << ketluan << endl;

            if (file.is_open()) {
                file << quoted(ma, '"', '"') << "," << trangThai << "," << nguon
                     << "," << dapAn << "," << thuatToan << "," << ds.soBuoc
                     << "," << kq.moRong << "," << kq.soBangLuu << "," << thoiGian
                     << "," << (ds.soBuoc > 0 ? soLan : 0) << "," << kq.soLanDFS
                     << "," << kq.huong << "," << ketluan << "\n";
            }
        }
    }

    if (file.is_open()) {
        file.close();
        if (!file)
            throw runtime_error("Loi ghi ket qua.");
    }

    if (mauCoSan)
        cout << "Doi chieu voi dap an co san. ";
    else
        cout << "Khop expected.csv: " << dungCSV << "/" << dapan.size()
             << ". Khop README: " << dung - dungCSV << ". ";

    cout << "Tong dat: " << dung << "/" << danhsach.size() << endl;

    return !thieu && dung == (int)danhsach.size();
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

// Bộ kiểm chứng dùng lại hàm giải, có điểm vào riêng.
#ifndef PUZZLE_TEST
int main(int argc, char* argv[]) {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif

    string batdau;

    try {
        // Tham số dòng lệnh để chạy thử và xuất kết quả hàng loạt.
        if (argc > 1) {

            string lenh = argv[1];

            if (lenh == "--batch" && argc >= 3 && argc <= 5) {

                int soLan = 9;
                if (argc >= 4) {
                    istringstream nhap(argv[3]);
                    string thua;
                    if (!(nhap >> soLan) || nhap >> thua)
                        throw runtime_error("So lan chay khong hop le.");
                }

                return chayBoTest(argv[2], soLan, argc == 5 ? argv[4] : "") ? 0 : 1;
            }

            if (lenh == "--stdin" && argc == 2) {
                ostringstream dulieu;
                dulieu << cin.rdbuf();
                batdau = docBang(dulieu.str());
            }
            else if (((lenh == "--file" || lenh == "--play") && argc == 3) ||
                     (lenh == "--check" && argc == 4))
                batdau = docFile(argv[2]);
            else {
                cout << "puzzle\n"
                     << "puzzle --file tep.txt\n"
                     << "puzzle --play tep.txt\n"
                     << "puzzle --stdin\n"
                     << "puzzle --check tep.txt RR\n"
                     << "puzzle --batch thu_muc [so_lan [ket_qua.csv]]\n";
                return lenh == "--help" ? 0 : 2;
            }

            SoLieu ds = soSanh(batdau);
            inKetQua(ds, lenh == "--file" || lenh == "--stdin");

            if (lenh == "--check")
                return thuChuoi(ds, argv[3]) ? 0 : 1;

            if (lenh == "--play")
                xemLai(ds);

            return ds.soBuoc == -2 ? 1 : 0;
        }

        // Nhập trực tiếp như chương trình ban đầu, không cần chọn thuật toán.
        while (true) {

            inMenu();
            string dong;

            if (!getline(cin, dong))
                break;

            size_t dau = dong.find_first_not_of(" \t\r");
            if (dau == string::npos)
                continue;
            dong = dong.substr(dau, dong.find_last_not_of(" \t\r") - dau + 1);

            if (dong == "q" || dong == "Q")
                break;

            try {
                if (dong == "t" || dong == "m") {
                    string thuMuc = dong == "t" ? "data/04_Puzzle" : "data/tu_tao";
                    cout << "Ten tep .csv moi (Enter neu chi xem): ";
                    string tenFile;
                    getline(cin, tenFile);
                    chayBoTest(thuMuc, 9, tenFile, dong == "t" ? boDe : boTuTao);
                    continue;
                }

                if (dong.size() <= 2 && dong.find_first_not_of("0123456789") == string::npos) {

                    int i = stoi(dong);
                    const BangMau* mau = chonMau(i);

                    if (mau == nullptr) {
                        cout << "So mau khong hop le. Hay chon tu 1 den 27.\n";
                        continue;
                    }

                    batdau = mau->bang;
                    cout << "\nDa chon mau " << i << " - " << mau->ma
                         << " (" << batdau << ")\n";
                }
                else if (dong == "f") {
                    cout << "Nhap duong dan tep: ";
                    string tenFile;
                    getline(cin, tenFile);
                    batdau = docFile(tenFile);
                }
                else
                    batdau = nhapBang(dong);

                SoLieu ds = soSanh(batdau);
                inKetQua(ds, true);
                xemLai(ds);
            }
            catch (const exception& loi) {
                cout << "Loi: " << loi.what() << endl;
            }
        }
    }
    catch (const exception& loi) {
        cerr << "Loi: " << loi.what() << endl;
        return 2;
    }

    return 0;
}
#endif
