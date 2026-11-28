#include "urun.h"

// Constructor: gelen bilgileri sınıfın değişkenlerine kaydeder
Urun::Urun(int yeniId, QString yeniAd, QString yeniKategori,
           int yeniStokAdedi, double yeniFiyat, int yeniMinStok)
{
    id = yeniId;
    ad = yeniAd;
    kategori = yeniKategori;
    stokAdedi = yeniStokAdedi;
    fiyat = yeniFiyat;
    minStok = yeniMinStok;
}

// Getter'lar: sadece değeri geri döndürür
int Urun::getId() { return id; }
QString Urun::getAd() { return ad; }
QString Urun::getKategori() { return kategori; }
int Urun::getStokAdedi() { return stokAdedi; }
double Urun::getFiyat() { return fiyat; }
int Urun::getMinStok() { return minStok; }

// Stoğa ürün ekler (eksi veya sıfır miktar kabul edilmez)
void Urun::stokEkle(int miktar)
{
    if (miktar > 0) {
        stokAdedi = stokAdedi + miktar;
    }
}

// Stoktan ürün düşer; yeterli stok yoksa işlem yapmaz
bool Urun::stokCikar(int miktar)
{
    if (miktar <= 0 || miktar > stokAdedi) {
        return false;
    }
    stokAdedi = stokAdedi - miktar;
    return true;
}

// Stok minimum seviyenin altına düştüyse uyarı için true döner
bool Urun::stokAzMi()
{
    return stokAdedi < minStok;
}