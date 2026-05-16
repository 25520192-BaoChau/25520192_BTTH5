#include "NhanVien.h"
#include <string>
#include <vector>
#include <iomanip>
#include <iostream>
using namespace std;

//NHAN VIEN
NhanVien::NhanVien()
{
	HoTen = "";
	Date = 0; Month = 0; Year = 0;
	Luong = 0;
}
NhanVien::~NhanVien()
{

}
//input: ngay, thang, nam
//Kiem tra tinh hop le cua ngay sinh
//output: Khong hop le hoac khong
void testNgaySinh(int &d, int &m, int &y)
{
	while (true)
	{
		int numDay;
		if (y < 1960 || y>2008)
		{
			cout << "Nam khong hop le. Nhap lai ngay sinh: ";
			cin >> d >> m >> y;
			continue;
		}
		if (m < 1 || m>12)
		{
			cout << "Thang khong hop le. Nhap lai ngay sinh: ";
			cin >> d >> m >> y;
			continue;
		}
		if (m == 1 || m == 3 || m == 5 || m == 7 || m == 8 || m == 10 || m == 12) numDay = 31;
		else if (m == 2)
		{
			if (y % 400 == 0 || (y % 100 != 0 && y % 4 == 0)) numDay = 29;
			else numDay = 28;
		}
		else numDay = 30;
		while (d<1 || d>numDay)
		{
			cout << "Ngay khong hop le. Nhap lai ngay sinh: ";
			cin >> d >> m >> y;
			continue;
		}
		break;
	}
}

void NhanVien::nhap()
{
	cin.ignore();
	cout << "Nhap ho ten: "; getline(cin, HoTen);
	cout << "Nhap ngay sinh: "; cin>>Date>>Month>>Year;
	testNgaySinh(Date,Month,Year);
}
void NhanVien::xuat()
{
	cout << "Ho ten: " << HoTen << " | Ngay sinh: " <<Date<<"/"<<Month<<"/"<<Year;
}
double NhanVien::tinhLuong()
{
	return 0;
}

string NhanVien::getHoTen()
{
	return HoTen;
}


//NV SAN XUAT
void NhanVienSanXuat::nhap()
{
	NhanVien::nhap();
	cout << "Nhap luong can ban: "; cin >> LuongCanBan;
	cout << "Nhap so san pham: "; cin >> SoSanPham;
}
void NhanVienSanXuat::xuat()
{
	NhanVien::xuat();
	cout << fixed<<setprecision(0)<<" | Loai: San Xuat | So san pham: " << SoSanPham << " | Luong: " << Luong<<"\n";

}
//input:Luong can ban, so san pham
//output: luong
double NhanVienSanXuat::tinhLuong()
{
	Luong = LuongCanBan + SoSanPham * 5000;
	return Luong;
}


//NV VAN PHONG
void NhanVienVanPhong::nhap()
{
	NhanVien::nhap();
	cout << "Nhap so ngay lam: "; cin >> SoNgayLam;
}
void NhanVienVanPhong::xuat()
{
	NhanVien::xuat();
	cout <<fixed<<setprecision(0)<< " | Loai: Van Phong  | So ngay lam: " << SoNgayLam << " | Luong: " << Luong<<"\n";
}
//input: so ngay lam
//output: luong
double NhanVienVanPhong::tinhLuong()
{
	Luong = SoNgayLam * 100000;
	return Luong;
}



//CONG TY
CongTy::CongTy()
{
	for (NhanVien* nv : DanhSachNhanVien)
	{
		nv=nullptr;
	}
}
void CongTy::NhapDanhSach()
{
	cout << "So nhan vien: "; int n; cin >> n;
	
	for (int i = 0; i < n; i++)
	{
		cout << "Nhan vien thuoc bo phan: "; int loai;
		cin >> loai;
		while(loai!=1&&loai!=2)
		{
         cout << "Chi nhap 1(San Xuat) hoac 2(Van Phong). Nhap lai: ";
         cin >> loai;
		}
		NhanVien* nv = nullptr;
		if (loai == 1)nv = new NhanVienSanXuat();
		else if (loai == 2)nv = new NhanVienVanPhong();
		
		nv->nhap();
		if(nv!=nullptr)DanhSachNhanVien.push_back(nv);
	}
	
}
CongTy::~CongTy()
{
	for (auto nv : DanhSachNhanVien) delete nv;
}
void CongTy::XuatDanhSach()
{
	for (auto nv : DanhSachNhanVien)
	{
		nv->xuat();
	}
}
//input: danh sach nhan vien
//output: tong luong can tra
double CongTy::tinhTongLuong()
{
	double tLuong=0;
	for (auto nv : DanhSachNhanVien)
	{
		tLuong += nv->tinhLuong();
	}
	return tLuong;
}
//input: danh sach nhan vien
//output: nhan vien san xuat co luong thap nhat
void CongTy::timNVSXLuongMin()
{
	NhanVienSanXuat* min = nullptr;
	for (auto nv : DanhSachNhanVien)
	{
		NhanVienSanXuat* nvSX = dynamic_cast<NhanVienSanXuat*>(nv);
		if (nvSX != nullptr)
		{
			if (min == nullptr || min->tinhLuong() > nvSX->tinhLuong()) min = nvSX;
		}
	}
	if (min != nullptr)
	{
		cout << "Nhan vien san xuat co luong thap nhat: ";
		for (auto nv : DanhSachNhanVien)
		{
			NhanVienSanXuat* nvSX = dynamic_cast<NhanVienSanXuat*>(nv);
			if (min->tinhLuong() == nv->tinhLuong())
			{
				cout << nv->getHoTen() << " ";
			}
		}
		cout << "\n";
	}
	else cout << "Khong co nhan vien san xuat trong danh sach!\n";
}

//input: danh sach nhan vien
//output: nhan vien van phong lon tuoi nhat
void CongTy::timNVVPLonTuoiNhat()
{
	NhanVienVanPhong* max = nullptr;
	for (auto nv : DanhSachNhanVien)
	{
		NhanVienVanPhong* nvSX = dynamic_cast<NhanVienVanPhong*>(nv);
		if (nvSX != nullptr)
		{
			if (max == nullptr || max->quydoiTuoi() > nvSX->quydoiTuoi()) max = nvSX;
		}
	}
	if (max != nullptr)
	{
		cout << "Nhan vien van phong lon tuoi nhat: ";
		for (auto nv : DanhSachNhanVien)
		{
			NhanVienVanPhong* nvSX = dynamic_cast<NhanVienVanPhong*>(nv);
			if (max->quydoiTuoi() == nv->quydoiTuoi())
			{
				cout << nv->getHoTen() << " ";
			}
		}
		cout << "\n";
	}
	else cout << "Khong co nhan vien van phong trong danh sach!\n";
}
//input: danh sach nhan vien
//output: tuoi sau khi quy doi
int NhanVien::quydoiTuoi()
{
	int result =Date + Month * 100 +  Year* 10000;
	return result;
}

void CongTy::tinhLuongchoNV()
{
	for (NhanVien* nv : DanhSachNhanVien)
	{
		nv->tinhLuong();
	}
}