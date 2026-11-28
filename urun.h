#ifndef URUN_H
#define URUN_H

#include <QString>

class Urun
{
public:
    // Constructor: yeni ürün oluşturulurken 6 bilgiyi alır
    Urun(int yeniId, QString yeniAd, QString yeniKategori,
         int yeniStokAdedi, double yeniFiyat, int yeniMinStok);

    // Getter'lar: private bilgileri dışarıya okutur
    int getId();
    QString getAd();
    QString getKategori();
    int getStokAdedi();
    double getFiyat();
    int getMinStok();

    // Stok işlemleri
    void stokEkle(int miktar);
    bool stokCikar(int miktar);   // yeterli stok yoksa false döner
    bool stokAzMi();              // stok minimumun altındaysa true döner

private:
    int id;
    QString ad;
    QString kategori;
    int stokAdedi;
    double fiyat;
    int minStok;
};

#endif // URUN_H