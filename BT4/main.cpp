#include "CongTyPhanMem.h"
#include <iostream>
#include <string>
#include<vector>
using namespace std;
int main()
{
	CongTyPhanMem dsnv;
	dsnv.NhapDS();
	dsnv.TinhLuong();
	dsnv.XuatDS();
	dsnv.XuatNVLuonglessLuongTB();
	dsnv.NVLuongMax();
	dsnv.NVLuongMin();
	dsnv.LTVLuongMax();
	dsnv.KCVLuongMin();
	return 0;
}