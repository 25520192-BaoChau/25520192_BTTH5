#include "SinhVien.h"
#include <iostream>
#include <string>
#include<vector>
using namespace std;
//SINH VIEN
SinhVien::SinhVien()
{
	MSSV=0;
	HoTen="";
	DiaChi="";
	TongTinChi=0;
	DTB=0;
}
SinhVien::~SinhVien()
{

}
bool SinhVien::XetTotNghiep()
{
	bool TN = false;
	return TN;
}
void SinhVien::nhap()
{
	cout << "Nhap ma so sinh vien: ";
	cin >> MSSV;
	cout << "Nhap Ho ten: ";
	cin.ignore(); getline(cin, HoTen);
	cout << "Nhap tong tin chi: ";
	cin >> TongTinChi;
	cout << "Nhap diem trung binh: ";
	cin >> DTB;
}
void SinhVien::xuat()
{
	cout << "MSSV: "<< MSSV<<" | Ho ten: "<< HoTen<<" | Tong tin chi: "<<TongTinChi<< " | DTB: "<<DTB;
}
string SinhVien::getHoTen()
{
	return HoTen;
}
double SinhVien::getDTB()
{
	return DTB;
}

//SINH VIEN CAO DANG
void SVCaoDang::nhap()
{
	SinhVien:: nhap();
	cout << "Nhap diem tot nghiep THPT: ";
	cin >> DiemTHPT;
}
void SVCaoDang::xuat()
{
	SinhVien:: xuat();
	cout << " | Diem tot nghiep THPT: " << DiemTHPT;
}
//input: sinh vien
//output: true false
bool SVCaoDang::XetTotNghiep()
{
	bool TotNghiep = false;
	if (TongTinChi >= 120 && DTB >= 5 && DiemTHPT >= 5)TotNghiep = true;
	return TotNghiep;
}
//SINH VIEN DAI HOC
void SVDaiHoc::nhap()
{
	SinhVien:: nhap();
	cout << "Nhap ten luan van: ";
	cin.ignore(); getline(cin, TenLuanVan);
	cout << "Nhap diem diem luan van: ";
	cin >> DiemLuanVan;
}
void SVDaiHoc::xuat()
{
	SinhVien:: xuat();
	cout << " | Diem luan van: " << DiemLuanVan;
}
//input: sinh vien
//output: true false
bool SVDaiHoc::XetTotNghiep()
{
	bool TotNghiep = false;
	if (TongTinChi >= 170 && DTB >= 5 && DiemLuanVan >= 5)TotNghiep = true;
	return TotNghiep;
}

//QUAN LY
QuanLy::QuanLy()
{
	for (SinhVien* sv : DanhSachSV)
	{
		sv = NULL;
	}
}
QuanLy::~QuanLy()
{
	for (auto sv : DanhSachSV)
	{
		delete sv;
	}
	DanhSachSV.clear();
}
void QuanLy::NhapDS()
{
	cout << "Nhap so sinh vien: ";
	int n; cin >> n;
	int loai;
	cout << "Loai sinh vien: 1(Cao dang), 2(Dai hoc)\n";
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap loai sinh vien: ";
		cin >> loai;
		while (loai != 1 && loai != 2)
		{
			cout << "Chi nhap 1 hoac 2. Nhap lai: ";
			cin >> loai;
		}
		SinhVien* sv=NULL;
		if (loai == 1) sv = new SVCaoDang();
		else if (loai == 2) sv = new SVDaiHoc();
		sv->nhap();

		if(sv!=NULL)DanhSachSV.push_back(sv);
	}
}
void QuanLy::XuatDS()
{
	for (auto sv : DanhSachSV)
	{
		sv->xuat();
		cout << "\n";
	}
	
}
//input: Danh sach sinh vien
//output: Ho ten sinh vien tot nghiep
void QuanLy::XuatSVTotNghiep()
{
	cout << "Cac sinh vien tot nghiep: ";
	for (auto sv : DanhSachSV)
	{
		if (sv->XetTotNghiep() == true) cout << sv->getHoTen();
	}
	cout << "\n";
}
//input: Danh sach sinh vien
//output: Ho ten sinh vien chua tot nghiep
void QuanLy::XuatSVNotTotNghiep()
{
	cout << "Cac sinh vien chua tot nghiep: ";
	for (auto sv : DanhSachSV)
	{
		if (sv->XetTotNghiep() == false) cout << sv->getHoTen()<<" ";
	}
	cout << "\n";
}
//input: Danh sach sinh vien
//output: Sinh vien dai hoc DTB cao nhat
void QuanLy::SVDaiHocDTBMax()
{
	cout << "SVDH DTB cao nhat: ";
	SVDaiHoc* max = NULL;
	for (auto sv : DanhSachSV)
	{
		SVDaiHoc* dh = dynamic_cast<SVDaiHoc*>(sv);
		if (dh != nullptr)
		{
			if (max == NULL || max->getDTB() < dh->getDTB()) max = dh;
		}
	}
	if (max != NULL)
	{
		for (auto sv : DanhSachSV)
		{
			SVDaiHoc* dh = dynamic_cast<SVDaiHoc*>(sv);
			if (dh != nullptr)
			{
				if (max->getDTB() == dh->getDTB()) cout << dh->getHoTen() << " ";
			}
		}
		cout << "\n";
	}
	else cout << "Khong co sinh vien dai hoc trong danh sach.\n";
}
//input: Danh sach sinh vien
//output: Sinh vien cao dang DTB cao nhat
void QuanLy::SVCaoDangDTBMax()
{
	cout << "SVCD DTB cao nhat: ";
	SVCaoDang* max = NULL;
	for (auto sv : DanhSachSV)
	{
		SVCaoDang* cd = dynamic_cast<SVCaoDang*>(sv);
		if (cd != nullptr)
		{
			if (max == NULL || max->getDTB() < cd->getDTB()) max = cd;
		}
	}
	if (max != NULL)
	{
		for (auto sv : DanhSachSV)
		{
			SVCaoDang* cd = dynamic_cast<SVCaoDang*>(sv);
			if (cd != nullptr)
			{
				if (max->getDTB() == cd->getDTB()) cout << cd->getHoTen() << " ";
			}
		}
		cout << "\n";
	}
	else cout << "Khong co sinh vien cao dang trong danh sach.\n";
}
//input: Danh sach sinh vien
//output: SL sv cao dang, sl sv dai hoc
void QuanLy::SoLuongSVNotTNMoiLoai()
{
	int tontaiDH = 0;
	int tontaiCD = 0;
	int dem1 = 0;
	int dem2 = 0;
	for (auto sv : DanhSachSV)
	{
		SVDaiHoc* dh = dynamic_cast<SVDaiHoc*>(sv);
		if (dh != nullptr)
		{

			if (dh->XetTotNghiep() == false) dem1++;
			tontaiDH++;
		}
	}
	if (tontaiDH == 0)cout << "Khong co sinh vien dai hoc trong danh sach.\n";
	else
	{
		if (dem1 == 0) cout << "Tat ca sinh vien dai hoc deu tot nghiep.\n";
		else cout << "Sinh vien dai hoc chua tot nghiep: " << dem1 << "\n";
	}
	for (auto sv : DanhSachSV)
	{
		SVCaoDang* cd = dynamic_cast<SVCaoDang*>(sv);
		if (cd != NULL)
		{
			if (cd->XetTotNghiep() == false) dem2++;
			tontaiCD++;
		}
	}
	if (tontaiCD == 0)cout << "Khong co sinh vien cao dang trong danh sach.\n";
	else
	{
		if (dem2 == 0) cout << "Tat sinh vien cao dang deu tot nghiep.\n";
		else cout << "Sinh vien cao dang chua tot nghiep: " << dem2 << "\n";
	}
}
