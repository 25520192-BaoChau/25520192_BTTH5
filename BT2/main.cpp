#include "BDS.h"
#include <string>
#include <vector>
#include <iostream>
using namespace std;
int main()
{
	CongTy DanhSachBDS;
	DanhSachBDS.NhapDanhSach();
	DanhSachBDS.tinhTongSoLuong();
	cout << "Trung binh thanh tien chung cu: " << DanhSachBDS.tinhTrungBinhChungCu() << "\n";
	DanhSachBDS.timGiaoDichNhaPhoMax();
	DanhSachBDS.XuatDanhSachThang12Nam2024();
}  