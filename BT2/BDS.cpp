#include "BDS.h"
#include <string>
#include <vector>
#include <iomanip>
#include <iostream>
using namespace std;

//NHAN VIEN
BDS::BDS()
{
	MaGiaoDich = "";
	Date = 0; Month = 0; Year = 0;
	DonGia = 0;
	DienTich = 0;
}
BDS::~BDS()
{

}
int BDS::getMonth()
{
	return Month;
}
int BDS::getYear()
{
	return Year;
}
void testNgay(int& d, int& m, int& y)
{
	while (true)
	{
		int numDay;
		if (y < 1975 || y>2026)
		{
			cout << "Nam khong hop le. Nhap lai ngay giao dich: ";
			cin >> d >> m >> y;
			continue;
		}
		if (m < 1 || m>12)
		{
			cout << "Thang khong hop le. Nhap lai ngay giao dich: ";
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
			cout << "Ngay khong hop le. Nhap lai ngay giao dich: ";
			cin >> d >> m >> y;
			continue;
		}
		break;
	}
}
void BDS::nhap()
{
	cin.ignore();
	cout << "Nhap ma giao dich: "; getline(cin, MaGiaoDich);
	cout << "Nhap ngay giao dich: "; cin >> Date >> Month >> Year;
	testNgay(Date, Month, Year);
}
void BDS::xuat()
{
	cout << "Ma giao dich: " << MaGiaoDich << " | Ngay giao dich: " << Date << "/" << Month << "/" << Year;

}
long long BDS::thanhTien()
{
	return 0;
}
string BDS::getMGD()
{
	return MaGiaoDich;
}


//DAT
void Dat::nhap()
{
	BDS::nhap();
	cout << "Nhap loai dat: "; cin >> LoaiDat;
	while (LoaiDat != 'A' && LoaiDat != 'B' && LoaiDat != 'C')
	{
		cout << "Chi co ba loai dat: A, B,C. Nhap lai loai dat: ";
		cin >> LoaiDat;
	}

	cout << "Nhap gia dat: "; cin >> DonGia;
	cout << "Nhap dien tich dat: "; cin >> DienTich;

}
void Dat::xuat()
{
	BDS::xuat();
	cout << fixed << setprecision(0) <<" | Don gia : "<<DonGia<<" | Dien tich : "<<DienTich<<" | Thanh Tien : "<< thanhTien() <<"\n";
}
long long Dat::thanhTien()
{
	double Tien;
	if (LoaiDat == 'A') { Tien = DienTich * DonGia * 1.5; }
	else if (LoaiDat == 'B'||LoaiDat=='C') { Tien = DienTich * DonGia; }
	return Tien;
}


//NHA PHO
void NhaPho::nhap()
{
	BDS::nhap();
	cout << "Nhap loai nha: "; cin.ignore(); getline(cin, LoaiNha);
	while (LoaiNha != "thuong" && LoaiNha != "cao cap")
	{
		cout << "Chi co hai loai nha: thuong va cao cap. Nhap lai loai nha: ";
		cin >> LoaiNha;
	}
	cout << "Nhap gia nha: "; cin >> DonGia;
	cout << "Nhap dien tich nha: "; cin >> DienTich;
	cout << "Nhap dia chi nha: "; cin.ignore(); getline(cin, DiaChi);
}
void NhaPho::xuat()
{
	BDS::xuat();
	cout << fixed << setprecision(0) << " | Don gia : " << DonGia << " | Dien tich : " << DienTich << " | Thanh Tien : " << thanhTien()<<"\n";
}
long long NhaPho::thanhTien()
{
	double Tien;
	if (LoaiNha== "thuong") { Tien = DienTich * DonGia * 0.9; }
	else if (LoaiNha == "cao cap") { Tien = DienTich * DonGia; }
	return Tien;
}
//CHUNG CU
void ChungCu::nhap()
{
	BDS::nhap();
	cout << "Nhap ma can: "; cin.ignore(); getline(cin,MaCan);
	cout << "Nhap vi tri: "; cin >> ViTriTang;
	cout << "Nhap gia chung cu: "; cin >> DonGia;
	cout << "Nhap dien tich chung cu: "; cin >> DienTich;
}
void ChungCu::xuat()
{
	BDS::xuat();
	cout << fixed << setprecision(0) << " | Don gia : " << DonGia << " | Dien tich : " << DienTich << " | Thanh Tien : " << thanhTien() << "\n";
}
long long ChungCu::thanhTien()
{
	double Tien;
	if (ViTriTang == 1) { Tien = DienTich * DonGia * 2; }
	else if (ViTriTang >=15) { Tien = DienTich * DonGia*1.2; }
	else Tien = DienTich * DonGia;
	return Tien;
}



//CONG TY
CongTy::CongTy()
{
	for (BDS* nv : DanhSachBDS)
	{
		nv = nullptr;
	}
}
void CongTy::NhapDanhSach()
{
	cout << "So giao dich: "; int n; cin >> n;

	for (int i = 0; i < n; i++)
	{
		cout << "Giao dich thuoc loai: "; int loai;
		cin >> loai;
		while (loai != 1 && loai != 2 && loai != 3)
		{
			cout << "Chi nhap 1(Dat), 2(Nha pho) hoac 3(Chung cu). Nhap lai: ";
			cin >> loai;
		}
		BDS* nv = nullptr;
		if (loai == 1)nv = new Dat();
		else if (loai == 2)nv = new NhaPho();
		else if (loai==3) nv=new ChungCu();

		nv->nhap();
		if (nv != nullptr)DanhSachBDS.push_back(nv);
	}

}
CongTy::~CongTy()
{
	for (auto nv : DanhSachBDS) delete nv;
}
void CongTy::XuatDanhSachThang12Nam2024()
{
	for (auto nv : DanhSachBDS)
	{
		if(nv->getMonth() == 12 &&nv->getYear()==2024) nv->xuat();
	}
}
long long CongTy::tinhTrungBinhChungCu()
{
	double TrungBinh = 0;
	int dem = 0;
	for (auto nv : DanhSachBDS)
	{
		ChungCu* CanHo = dynamic_cast <ChungCu*> (nv);
		if (CanHo != nullptr)
		{
			TrungBinh += nv->thanhTien();
			dem++;
		}
	}
	if(dem!=0)TrungBinh /= dem;
	return TrungBinh;
}
void CongTy::timGiaoDichNhaPhoMax()
{
	NhaPho* max = nullptr;
	for (auto nv : DanhSachBDS)
	{
		NhaPho* city = dynamic_cast<NhaPho*>(nv);
		if (city != nullptr)
		{
			if (max == nullptr || max->thanhTien() < city->thanhTien()) max = city;
		}
	}
	if (max != nullptr)
	{
		cout << "Giao dich nha pho co gia tri cao nhat: ";
		for (auto nv : DanhSachBDS)
		{
			NhaPho* city = dynamic_cast<NhaPho*>(nv);
			if (max->thanhTien() == nv->thanhTien())
			{
				cout << nv->getMGD() << " ";
			}
		}
		cout << "\n";
	}
	else cout << "Khong co giao dich nha pho trong danh sach!\n";
}
void CongTy::tinhTongSoLuong()
{
	int dat = 0;
	int pho = 0;
	int chungcu = 0;
	NhaPho* city = nullptr;
	Dat* land = nullptr;
	ChungCu * apm=nullptr;
	for (auto nv : DanhSachBDS)
	{
		city = dynamic_cast<NhaPho*>(nv);
		land = dynamic_cast<Dat*>(nv);
		apm = dynamic_cast<ChungCu*>(nv);
		if (land != nullptr) dat ++;
		if (city != nullptr)pho++;
		if (apm != nullptr)chungcu++;
	}
	cout << "Tong so luong giao dich dat: " << dat << "\n";
	cout << "Tong so luong giao dich nha pho: " << pho << "\n";
	cout << "Tong so luong giao dich chung cu: " <<chungcu << "\n";
}
