#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QVector>
#include "urun.h"

class QLineEdit;
class QTableWidget;
class QComboBox;
class QSpinBox;
class QDoubleSpinBox;
class QLabel;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // Butonlara basılınca çalışan fonksiyonlar
    void urunEkle();
    void stokArttir();
    void stokAzalt();
    void urunSil();
    void tabloyuGuncelle();

private:
    Ui::MainWindow *ui;

    // Ekrandaki parçalar
    QLineEdit *aramaKutusu;
    QTableWidget *urunTablosu;
    QLineEdit *adKutusu;
    QComboBox *kategoriKutusu;
    QSpinBox *stokKutusu;
    QDoubleSpinBox *fiyatKutusu;
    QSpinBox *minStokKutusu;
    QSpinBox *miktarKutusu;
    QLabel *ozetEtiketi;

    // Ürünlerin listesi
    QVector<Urun> urunler;
    int sonrakiId = 1001;

    // Yardımcı fonksiyonlar
    void arayuzuOlustur();
    void stilUygula();
    int seciliUrunIndeksi();
    QString dosyaYolu();
    void dosyayaKaydet();
    void dosyadanYukle();
};

#endif // MAINWINDOW_H