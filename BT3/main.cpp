#include "SinhVien.h"
#include <iostream>
#include <string>
#include<vector>
using namespace std;
int main()
{
	QuanLy dssv;
	dssv.NhapDS();
	dssv.XuatDS();
	dssv.XuatSVTotNghiep();
	dssv.XuatSVNotTotNghiep();
	dssv.SVDaiHocDTBMax();
	dssv.SVCaoDangDTBMax();
	dssv.SoLuongSVNotTNMoiLoai();
	return 0;
}