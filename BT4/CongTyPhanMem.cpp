#include "CongTyPhanMem.h"
#include <string>
#include<vector>
#include <iostream>
#include <iomanip>
using namespace std;
NhanVien::NhanVien()
{
	MaNhanVien = "";
	HoTen = "";
	email = "";
	Tuoi = 0;
	SoDienThoai = 0;
	LuongCoBan = 0;
}

NhanVien::~NhanVien()
{

}
void NhanVien::nhap()
{
	cout << "Nhap ma nhan vien: ";
	cin >> MaNhanVien;
	cout << "Nhap ho ten: ";
	cin.ignore(); getline(cin, HoTen);
	cout << "Nhap email: ";
	getline(cin, email);
	cout << "Nhap tuoi: ";
	cin >> Tuoi;
	cout << "Nhap so dien thoai: ";
	cin >> SoDienThoai;
	cout << "Nhap luong co ban: ";
	cin >> LuongCoBan;
}
void NhanVien::xuat()
{
	cout << "MNV: " << MaNhanVien << " | Ho ten: " << HoTen << " | Email: " << email << " | Tuoi: " << Tuoi << " | So dien thoai: " << SoDienThoai << " | LCB: " << LuongCoBan;
}
long long NhanVien::TinhLuong()
{
	Luong = 0;
	return Luong;
}
string NhanVien::getHoTen()
{
	return HoTen;
}


void LapTrinhVien::nhap()
{
	NhanVien::nhap();
	cout << "Nhap so gio overtime: ";
	cin >> SoGioOT;
}
void LapTrinhVien::xuat()
{
	NhanVien::xuat();
	cout <<fixed<<setprecision(0)<< " | Luong: " << Luong<<"\n";
}
long long LapTrinhVien::TinhLuong()
{
	Luong = LuongCoBan + SoGioOT * 200000;
	return Luong;
}



void KiemChungVien::nhap()
{
	NhanVien::nhap();
	cout << "Nhap so loi: ";
	cin >> SoLoi;
}
void KiemChungVien::xuat()
{
	NhanVien::xuat();
	cout << fixed << setprecision(0) << " | Luong: " << Luong<<"\n";
}
long long KiemChungVien::TinhLuong()
{
	Luong = LuongCoBan + SoLoi * 50000;
	return Luong;
}

CongTyPhanMem::CongTyPhanMem()
{
	for (NhanVien* nv : DanhSachNV)
	{
		nv = nullptr;
	}
}
CongTyPhanMem::~CongTyPhanMem()
{
	for (NhanVien* nv : DanhSachNV)
	{
		delete nv;
	}
	DanhSachNV.clear();
}

void CongTyPhanMem::NhapDS()
{
	cout << "Nhap so luong nhan vien: ";
	int n; cin >> n;
	cout << "Loai: 1(Lap trinh vien), 2(Kiem chung vien)\n";
	int loai;
	for (int i = 0; i < n; i++)
	{
		cout << "Nhap loai nhan vien: "; cin >> loai;
		while (loai != 1 && loai != 2)
		{
			cout << "Chi nhap 1 hoac 2. Nhap lai: ";
			cin >> loai;
		}
		NhanVien* nv=NULL;
		if (loai == 1) nv = new LapTrinhVien;
		else if (loai == 2)nv = new KiemChungVien;
		nv->nhap();
		DanhSachNV.push_back(nv);
	}
}
void CongTyPhanMem::XuatDS()
{
	cout << "Danh sach nhan vien\n";
	for (auto nv : DanhSachNV)
	{
		nv->xuat();
	}
	cout << "\n";
}
void CongTyPhanMem::TinhLuong()
{
	for (auto nv : DanhSachNV)
	{
		nv->TinhLuong();
	}
}

void CongTyPhanMem::XuatNVLuonglessLuongTB()
{
	cout << "Nhan vien co luong thap hon luong trung binh\n";
	vector <double> arr;
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			arr.push_back(nv->TinhLuong());
		}
	}
	double TongLuong = 0;
	for (double x : arr)
	{
		TongLuong += x;
	}
	double TrungBinh = TongLuong / DanhSachNV.size();
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			if (nv->TinhLuong() < TrungBinh) nv->xuat();
		}
	}
	cout << "\n";
}
void CongTyPhanMem::NVLuongMax()
{
	cout << "Nhan vien co luong cao nhat\n";
	NhanVien* max = nullptr;
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			if (max == nullptr || max->TinhLuong() < nv->TinhLuong()) max = nv;
		}
	}
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			if (max->TinhLuong() == nv->TinhLuong()) nv->xuat();
		}
	}
	cout << "\n";
}

void CongTyPhanMem::NVLuongMin()
{
	cout << "Nhan vien co luong thap nhat\n";
	NhanVien* min = nullptr;
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			if (min == nullptr || min->TinhLuong() > nv->TinhLuong()) min = nv;
		}
	}
	for (auto nv : DanhSachNV)
	{
		if (nv != NULL)
		{
			if (min->TinhLuong() == nv->TinhLuong()) nv->xuat();
		}
	}
	cout << "\n";
}
void CongTyPhanMem::LTVLuongMax()
{
	cout << "Lap trinh vien co luong cao nhat\n";
	NhanVien* max = nullptr;
	for (auto nv : DanhSachNV)
	{
		LapTrinhVien* ltv = dynamic_cast<LapTrinhVien*>(nv);
		if (ltv != NULL)
		{
			if (max == nullptr || max->TinhLuong() < ltv->TinhLuong()) max = ltv;
		}
	}
	for (auto nv : DanhSachNV)
	{
		LapTrinhVien* ltv = dynamic_cast<LapTrinhVien*>(nv);
		if (ltv != NULL)
		{
			if (max->TinhLuong() == ltv->TinhLuong()) ltv->xuat();
		}
	}
	if (max == nullptr) cout << "Khong co lap trinh vien trong danh sach";
	cout << "\n";
}
void CongTyPhanMem::KCVLuongMin()
{
	cout << "Kiem chung vien co luong thap nhat\n";
	NhanVien* min = nullptr;
	for (auto nv : DanhSachNV)
	{
		KiemChungVien* kcv = dynamic_cast<KiemChungVien*>(nv);
		if (kcv != NULL)
		{
			if (min == nullptr || min->TinhLuong() > kcv->TinhLuong()) min = kcv;
		}
	}
	for (auto nv : DanhSachNV)
	{
		KiemChungVien* kcv = dynamic_cast<KiemChungVien*>(nv);
		if (kcv != NULL)
		{
			if (min->TinhLuong() == kcv->TinhLuong()) kcv->xuat();
		}
	}
	if(min==nullptr) cout << "Khong co kiem chung vien trong danh sach";
	cout << "\n";
}