#pragma once
#include <vector>
#include <string>
class KhachHang
{
protected:
	int SoLuongHang;
	long long DonGiaHang;
    std::string HoTen;
	long long TienTra;
public:
	virtual void nhap();
	virtual void xuat();
	virtual long long tinhTien();
};

class LoaiA :public KhachHang
{
private:
	
public:
	void nhap()override;
	void xuat()override;
	long long tinhTien() override;
};

class LoaiB :public KhachHang
{
private:
	int SoNamThanThiet;
public:
	void nhap()override;
	void xuat()override;
	double tinhKhuyenMai();
	long long tinhTien() override;
};
class LoaiC :public KhachHang
{
private:

public:
	void nhap()override;
	void xuat()override;
	long long tinhTien() override;
};

class CongTy
{
private:
	std::vector<KhachHang*> DanhSachKhachHang;
	int x, y, z;
public:
	CongTy();
	~CongTy();
	void nhapDS();
	void xuatDS();
	void tinhTongTienCongTyThu();
};