#pragma once
#include <string>
#include <vector>
class NhanVien
{
protected:
	std:: string HoTen;
	int Date,Month,Year;
	double Luong;
public:
	NhanVien();
	~NhanVien();
	std::string getHoTen();
	virtual void nhap();
	virtual void xuat();
	virtual double tinhLuong();
	int quydoiTuoi();
};
class NhanVienSanXuat : public NhanVien
{
private:
	double LuongCanBan;
	int SoSanPham;
public:
	void nhap()override;
	void xuat()override;
	double tinhLuong()override;
};
class NhanVienVanPhong : public NhanVien
{
private:
	int SoNgayLam;
public:
	void nhap()override;
	void xuat()override;
	double tinhLuong()override;
};
class CongTy
{
private:
	 std::vector <NhanVien*> DanhSachNhanVien;
public:
	CongTy();
	void NhapDanhSach();
	void XuatDanhSach();
	double tinhTongLuong();
	~CongTy();
	void timNVSXLuongMin();
	void timNVVPLonTuoiNhat();
	void tinhLuongchoNV();
};
