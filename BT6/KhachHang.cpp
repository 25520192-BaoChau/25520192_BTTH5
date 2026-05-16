#include "KhachHang.h"
#include <vector>
#include <string>
#include<iostream>
#include <iomanip>
using namespace std;

void KhachHang::nhap()
{
	cout << "Nhap ho ten: ";
	cin.ignore(); getline(cin, HoTen);
	cout << "Nhap so luong hang: "; cin >> SoLuongHang;
	cout << "Nhap gia hang: "; cin >> DonGiaHang;
}
void KhachHang::xuat()
{
	cout << HoTen<<"\n";
	cout <<fixed<<setprecision(0)<<tinhTien() << "\n\n";
}

long long KhachHang::tinhTien()
{
	TienTra = 0;
	return TienTra;
}


void LoaiA::nhap()
{
	KhachHang::nhap();
}
void LoaiA::xuat()
{
	KhachHang::xuat();
}
long long LoaiA::tinhTien()
{
	TienTra = (SoLuongHang * DonGiaHang) * 1.1;
	return TienTra;
}


void LoaiB::nhap()
{
	KhachHang::nhap();
	cout << "Nhap so nam than thiet: ";
	cin >> SoNamThanThiet;
}
void LoaiB::xuat()
{
	KhachHang::xuat();
}
double LoaiB::tinhKhuyenMai()
{
	double km = 0;
	km = max(SoNamThanThiet * 0.05, 0.5);
	return km;
}
long long LoaiB::tinhTien()
{
	TienTra = (SoLuongHang * DonGiaHang * (1-tinhKhuyenMai()))*1.1;
	return TienTra;
}

void LoaiC::nhap()
{
	KhachHang::nhap();
}
void LoaiC::xuat()
{
	KhachHang::xuat();
}
long long LoaiC::tinhTien()
{
	TienTra = (SoLuongHang * DonGiaHang) * 0.5*1.1;
	return TienTra;
}


CongTy::CongTy()
{
	for (auto kh : DanhSachKhachHang)
	{
		kh = NULL;
	}
}
CongTy::~CongTy()
{
	for (auto kh : DanhSachKhachHang)
	{
		delete kh;
	}
	DanhSachKhachHang.clear();
}
void CongTy::nhapDS()
{
	cin >> x >> y >> z;
	for (int i = 0; i < x; i++)
	{
		KhachHang* kh = NULL;
		kh = new LoaiA;
		kh->nhap();
		DanhSachKhachHang.push_back(kh);
	}
	for (int t = 0; t < y; t++)
	{
		KhachHang* kh = NULL;
		kh = new LoaiB;
		kh->nhap();
		DanhSachKhachHang.push_back(kh);
	}
	for (int u = 0; u < z; u++)
	{
		KhachHang* kh = NULL;
		kh = new LoaiC;
		kh->nhap();
		DanhSachKhachHang.push_back(kh);
	}
}

void CongTy::xuatDS()
{
	cout << x << " " << y << " " << z<<"\n";
	for (auto kh : DanhSachKhachHang)
	{
		LoaiA* A = dynamic_cast<LoaiA*>(kh);
		if(A!=nullptr)A->xuat();
	}
	for (auto kh : DanhSachKhachHang)
	{
		LoaiB* B = dynamic_cast<LoaiB*>(kh);
		if (B != nullptr)B->xuat();
	}
	for (auto kh : DanhSachKhachHang)
	{
		LoaiC* C = dynamic_cast<LoaiC*>(kh);
		if (C != nullptr)C->xuat();
	}
}

void CongTy::tinhTongTienCongTyThu()
{
	long long TongTien = 0;
	for (auto kh : DanhSachKhachHang)
	{
		TongTien += kh->tinhTien();
	}
	cout << TongTien;
}