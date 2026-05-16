#pragma once
#include <string>
#include<vector>
class SinhVien
{
protected:
	int MSSV;
	std::string HoTen;
	std::string DiaChi;
	int TongTinChi;
	double DTB;
public:
	SinhVien();
	~SinhVien();
	virtual void nhap();
	virtual void xuat();
	virtual bool XetTotNghiep();
	std::string getHoTen();
	double getDTB();
};

class SVCaoDang: public SinhVien
{
private:
	double DiemTHPT;
public:
	void nhap()override;
	void xuat()override;
	bool XetTotNghiep()override;
};

class SVDaiHoc : public SinhVien
{
private:
	std::string TenLuanVan;
	double DiemLuanVan;
public:
	void nhap()override;
	void xuat()override;
	bool XetTotNghiep()override;
};
class QuanLy
{
private:
	std::vector <SinhVien*>DanhSachSV;
public:
	QuanLy();
	~QuanLy();
	void NhapDS();
	void XuatDS();
	void XuatSVTotNghiep();
	void XuatSVNotTotNghiep();
	void SVDaiHocDTBMax();
	void SVCaoDangDTBMax();
	void SoLuongSVNotTNMoiLoai();
};