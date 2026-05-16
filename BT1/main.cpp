#include "NhanVien.h"
#include <string>
#include <vector>
#include <iostream>
using namespace std;
int main()
{
	CongTy DanhSachNV;
	DanhSachNV.NhapDanhSach();
	DanhSachNV.tinhLuongchoNV();
	DanhSachNV.XuatDanhSach();
	cout<<"Tong luong can tra: "<<DanhSachNV.tinhTongLuong()<<"\n";
	DanhSachNV.timNVSXLuongMin();
	DanhSachNV.timNVVPLonTuoiNhat();
}