#pragma once
#include <string>
#include <vector>
class BDS
{
protected:
	std::string MaGiaoDich;
	int Date, Month, Year;
	double DonGia;
	double DienTich;
public:
	BDS();
	~BDS();
	std::string getMGD();
	int getMonth();
	int getYear();
	virtual void nhap();
	virtual void xuat();
	virtual	long long thanhTien();
};
class Dat : public BDS
{
private:
	char LoaiDat;
public:
	void nhap()override;
	void xuat()override;
	long long thanhTien()override;
};
class NhaPho : public BDS
{
private:
	std::string LoaiNha;
	std::string DiaChi;
public:
	void nhap()override;
	void xuat()override;
	long long thanhTien()override;
};
class ChungCu : public BDS
{
private:
	std::string MaCan;
	int ViTriTang;
public:
	void nhap()override;
	void xuat()override;
	long long thanhTien()override;
};
class CongTy
{
private:
	std::vector <BDS*> DanhSachBDS;
public:
	CongTy();
	void NhapDanhSach();
	void XuatDanhSachThang12Nam2024();
	void tinhTongSoLuong();
	~CongTy();
	long long tinhTrungBinhChungCu();
	void timGiaoDichNhaPhoMax();
};
