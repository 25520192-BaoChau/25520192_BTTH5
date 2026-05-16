#pragma once
#include <string>
#include<vector>
class NhanVien
{
protected:
	std::string MaNhanVien;
	std::string HoTen;
	std::string email;
	int Tuoi;
	long long SoDienThoai;
	long long LuongCoBan;
	long long Luong;
public:
	NhanVien();
	~NhanVien();
	virtual void nhap();
	virtual void xuat();
	virtual long long TinhLuong();
	std::string getHoTen();
};

class LapTrinhVien : public NhanVien
{
private:
	double SoGioOT;
public:
	void nhap()override;
	void xuat()override;
	long long TinhLuong()override;
};

class KiemChungVien : public NhanVien
{
private:
	int SoLoi;
public:
	void nhap()override;
	void xuat()override;
	long long TinhLuong()override;
};

class CongTyPhanMem
{
private:
	std::vector <NhanVien*> DanhSachNV;
public:
	CongTyPhanMem();
	~CongTyPhanMem();
	void NhapDS();
	void XuatDS();
	void TinhLuong();
	void XuatNVLuonglessLuongTB();
	void NVLuongMax();
	void NVLuongMin();
	void LTVLuongMax();
	void KCVLuongMin();
};
