// Chạy riêng tệp này từ thư mục gốc của kho có main.cpp và data/.
#define PUZZLE_TEST
#include "../main.cpp"

void kiem(bool dung, string tenTest) {
    if (!dung)
        throw logic_error("FAIL " + tenTest);
}

// So sánh từng lựa chọn với dữ liệu và đáp án gốc trong ZIP.
void thuMenu() {
    kiem(boDe.size() == 17 && boTuTao.size() == 10, "so mau");
    kiem(!chonMau(0) && !chonMau(28), "ngoai menu");
    int i = 0;
    for (string thuMuc : {"data/04_Puzzle", "data/tu_tao"}) {
        auto dapan = docDapAn(thuMuc + "/expected.csv");
        if (thuMuc == "data/04_Puzzle") {
            dapan["invalid"] = -2;
            dapan["unsolvable"] = -1;
        }
        const auto& ds = thuMuc == "data/04_Puzzle" ? boDe : boTuTao;
        for (const BangMau& mau : ds) {
            kiem(chonMau(++i) == &mau, "so thu tu");
            kiem(docFile(thuMuc + "/" + mau.ma + ".txt") == mau.bang, "ban " + mau.ma);
            kiem(dapan.at(mau.ma) == mau.mongDoi, "dap an " + mau.ma);
            dapan.erase(mau.ma);
        }
        kiem(dapan.empty(), "thieu mau");
    }
    cout << "PASS  27 lua chon khop voi tep goc va dap an.\n";
}

void thuNhapVaPhatLai() {

    string loi;
    for (string s : {"123456078", "1 2 3 4 5 6 0 7 8", "1 2 3\n4 5 6\n0 7 8",
                     "123\n456\n078", "\xEF\xBB\xBF" "1 2 3\r\n4 5 6\r\n0 7 8"})
        kiem(docBang(s) == "123456078", "doc bang");

    for (string s : {"", "12345677", "123456770", "12345678x", "123456789",
                     "1 2 3 4 5 6 7 8 -1", "1 2 3 4 5 6 7 8 0 9", "10 2 3 4 5 6 7 8"})
        kiem(kiemTraBang(docBang(s), loi) == -2, "tu choi " + s);

    kiem(soSanh("123456870").soBuoc == -1, "vo nghiem");
    kiem(soSanh(DICH).soBuoc == 0, "dich");
    SoLieu ds = soSanh("123456078");
    for (const KetQua& kq : ds.ketqua) {
        kiem(kq.huong == "RR", "hai buoc phai");
        kiem(kq.duongdi.at(1) == "123456708", "bang trung gian");
    }

    for (string s : {"L", "D", "R", "RRR", "X", "RRU"}) {
        bool biChan = false;
        try { kiemTraLai("123456078", s); }
        catch (const invalid_argument&) { biChan = true; }
        kiem(biChan, "chuoi loi " + s);
    }
    kiem(kiemTraLai("123456078","RLRR").size() == 5, "vong 4 buoc");
    ds = soSanh("102853476");
    kiem(ds.soBuoc == 9 && ds.ketqua[0].huong != ds.ketqua[1].huong, "hai loi giai");
    cout << "PASS  Nhap lieu, phan loai, RR, phat lai va hai loi giai 9 buoc.\n";
}

// In lại từng lượt DFS và đối chiếu các chỉ số với hàm chạy đầy đủ.
void thuNguongDFS(string tep) {

    string batdau = docFile(tep);
    KetQua dayDu = DFS_CaiTien(batdau);
    vector<string> duongdi = {batdau};
    int gioiHan = manhattan(batdau);
    int tong = 0, dem = 0, luu = 0;

    cout << ten[2] << "   " << tep << endl;
    while (true) {
        KetQua ketqua;
        int k = DFS(duongdi, gioiHan, ketqua);
        tong += ketqua.moRong;
        dem++;
        luu = max(luu, ketqua.soBangLuu);

        cout << "      Nguong " << gioiHan << " | Mo rong " << ketqua.moRong
             << " | Luu nhieu nhat " << ketqua.soBangLuu << endl;
        if (k == -1)
            break;

        kiem(duongdi.size() == 1 && duongdi[0] == batdau, "quay lui DFS");
        kiem(k > gioiHan && k <= (int)dayDu.duongdi.size()-1, "tang nguong DFS");
        gioiHan = k;
    }

    kiem(duongdi == dayDu.duongdi && tong == dayDu.moRong &&
         dem == dayDu.soLanDFS && luu == dayDu.soBangLuu, "doi chieu tung nguong");
    cout << "PASS  " << dem << " luot, " << tong << " lan mo rong." << endl;
}

// Dùng danh sách kề cố định, độc lập với hàm sinh nước đi của chương trình chính.
void duyetNguoc() {

    vector<vector<int>> ke = {{1,3}, {0,2,4}, {1,5}, {0,4,6}, {1,3,5,7},
                              {2,4,8}, {3,7}, {4,6,8}, {5,7}};
    unordered_map<string, int> khoangCach;
    queue<string> hangdoi;
    map<int,string> daidien;
    int soCanh = 0, soBanDFS = 0;

    hangdoi.push(DICH);
    khoangCach[DICH] = 0;

    while (!hangdoi.empty()) {

        string bang = hangdoi.front();
        hangdoi.pop();

        int d = khoangCach.at(bang);
        if (!daidien.count(d))
            daidien[d] = bang;

        int pos = (int)bang.find('0');
        int h = manhattan(bang);
        kiem(h <= d, "Manhattan vuot khoang cach thuc");
        vector<int> sinhRa;

        for (int i = 0; i < 4; i++) {
            int j = timViTriMoi(pos, i);
            if (j >= 0)
                sinhRa.push_back(j);
        }
        sort(sinhRa.begin(), sinhRa.end());
        kiem(sinhRa == ke[pos], "sinh sai lang gieng");

        for (int j : ke[pos]) {
            string bangMoi = bang;
            swap(bangMoi[pos], bangMoi[j]);
            soCanh++;
            kiem(abs(h-manhattan(bangMoi)) == 1, "tinh nhat quan");
            if (!khoangCach.count(bangMoi)) {
                khoangCach[bangMoi] = d+1;
                hangdoi.push(bangMoi);
            }
        }

        // Lấy mẫu xác định theo thứ tự duyệt, không dùng đáp án của đề.
        if (soCanh % 173 == 0) {
            KetQua kq = DFS_CaiTien(bang);
            kiem((int)kq.duongdi.size() == d+1, "DFS khong toi uu");
            kiem(kiemTraLai(bang, layHuong(kq.duongdi)) == kq.duongdi, "phat lai DFS");
            soBanDFS++;
        }
    }

    kiem(khoangCach.size() == 181440 && soCanh == 483840 && daidien.size() == 32,
         "kich thuoc do thi");
    cout << "PASS  181440 bang giai duoc, 483840 canh co huong.\n";
    cout << "PASS  So sanh " << ten[2] << " voi khoang cach chinh xac tren "
         << soBanDFS << " bang lay mau.\n";

    string bang = "012345678";
    int soBang = 0;
    do {
        kiem((demNghichThe(bang)%2 == 0) == (khoangCach.count(bang) == 1), "chan le");
        soBang++;
    } while (next_permutation(bang.begin(), bang.end()));
    cout << "PASS  Kiem tra nghich the tren " << soBang << " hoan vi.\n";

    for (int d = 0; d <= 31; d++) {
        string batdau = daidien.at(d);
        for (int i = 0; i < 3; i++) {
            KetQua kq;
            if (i == 0) kq = BFS(batdau);
            if (i == 1) kq = thuattoasncore(batdau);
            if (i == 2) kq = DFS_CaiTien(batdau);
            kiem((int)kq.duongdi.size() == d+1, "so buoc cua " + ten[i]);
            kiem(kiemTraLai(batdau, layHuong(kq.duongdi)) == kq.duongdi, "phat lai");
            for (int j = 0; j <= d; j++)
                kiem(khoangCach.at(kq.duongdi[j]) == d-j, "sai buoc trung gian");
        }
    }
    cout << "PASS  BFS, A* va " << ten[2] << " tren 32 bang dai dien tu 0 den 31 buoc.\n";

    for (string thuMuc : {"data/04_Puzzle","data/tu_tao"}) {
        for (const auto& x : docDapAn(thuMuc + "/expected.csv")) {
            string s = docFile(thuMuc + "/" + x.first + ".txt");
            string chuan = s;
            sort(chuan.begin(), chuan.end());
            int d = chuan != "012345678" ? -2 : (khoangCach.count(s) ? khoangCach.at(s) : -1);
            kiem(d == x.second, "dap an " + x.first);
        }
    }
    cout << "PASS  Hai tep expected.csv khop kiem chung doc lap.\n";
}

int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);
#endif
    try {
        thuMenu();
        thuNhapVaPhatLai();
        thuNguongDFS("data/04_Puzzle/p24.txt");
        thuNguongDFS("data/tu_tao/khac_loi.txt");
        duyetNguoc();
    }
    catch (const exception& loi) {
        cerr << loi.what() << endl;
        return 1;
    }
    return 0;
}
