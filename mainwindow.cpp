#include "mainwindow.h"
#include "./ui_mainwindow.h"

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QDoubleSpinBox>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QMessageBox>
#include <QFile>
#include <QDir>
#include <QTextStream>
#include <QStandardPaths>
#include <QStatusBar>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    setWindowTitle("Stok Yönetim Sistemi");
    resize(1000, 650);

    arayuzuOlustur();
    stilUygula();
    dosyadanYukle();
    tabloyuGuncelle();
}

MainWindow::~MainWindow()
{
    delete ui;
}

// ---------------------------------------------------------------
// ARAYÜZ: Penceredeki tüm parçaları oluşturur ve yerleştirir
// ---------------------------------------------------------------
void MainWindow::arayuzuOlustur()
{
    QWidget *anaAlan = new QWidget(this);
    QVBoxLayout *anaDuzen = new QVBoxLayout(anaAlan);
    anaDuzen->setContentsMargins(20, 20, 20, 20);
    anaDuzen->setSpacing(14);

    // Başlık
    QLabel *baslik = new QLabel("📦 Stok Yönetim Sistemi");
    baslik->setObjectName("baslik");
    anaDuzen->addWidget(baslik);

    // Arama kutusu
    aramaKutusu = new QLineEdit;
    aramaKutusu->setPlaceholderText("🔍 Ürün adı veya kategori ara...");
    anaDuzen->addWidget(aramaKutusu);

    // Ürün tablosu
    urunTablosu = new QTableWidget;
    urunTablosu->setColumnCount(6);
    urunTablosu->setHorizontalHeaderLabels(
        {"Kod", "Ürün Adı", "Kategori", "Stok", "Fiyat (₺)", "Min. Stok"});
    urunTablosu->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    urunTablosu->verticalHeader()->setVisible(false);
    urunTablosu->setSelectionBehavior(QAbstractItemView::SelectRows);
    urunTablosu->setSelectionMode(QAbstractItemView::SingleSelection);
    urunTablosu->setEditTriggers(QAbstractItemView::NoEditTriggers);
    urunTablosu->setAlternatingRowColors(true);
    anaDuzen->addWidget(urunTablosu, 1);

    // Alt kısım: solda "Yeni Ürün", sağda "Stok İşlemleri"
    QHBoxLayout *altDuzen = new QHBoxLayout;
    altDuzen->setSpacing(14);

    // --- Yeni ürün formu ---
    QGroupBox *yeniUrunKutusu = new QGroupBox("Yeni Ürün");
    QFormLayout *form = new QFormLayout(yeniUrunKutusu);

    adKutusu = new QLineEdit;
    adKutusu->setPlaceholderText("Örn: A4 Kağıt");

    kategoriKutusu = new QComboBox;
    kategoriKutusu->setEditable(true);   // listede olmayan kategori de yazılabilir
    kategoriKutusu->addItems({"Gıda", "Kırtasiye", "Elektronik", "Temizlik", "Diğer"});

    stokKutusu = new QSpinBox;
    stokKutusu->setRange(0, 1000000);

    fiyatKutusu = new QDoubleSpinBox;
    fiyatKutusu->setRange(0, 1000000);
    fiyatKutusu->setDecimals(2);
    fiyatKutusu->setSuffix(" ₺");

    minStokKutusu = new QSpinBox;
    minStokKutusu->setRange(0, 1000000);
    minStokKutusu->setValue(10);

    QPushButton *ekleButonu = new QPushButton("➕ Ürün Ekle");
    ekleButonu->setObjectName("anaButon");

    form->addRow("Ürün adı:", adKutusu);
    form->addRow("Kategori:", kategoriKutusu);
    form->addRow("Stok adedi:", stokKutusu);
    form->addRow("Birim fiyat:", fiyatKutusu);
    form->addRow("Minimum stok:", minStokKutusu);
    form->addRow(ekleButonu);

    // --- Stok işlemleri ---
    QGroupBox *islemKutusu = new QGroupBox("Seçili Ürün İçin İşlemler");
    QVBoxLayout *islemDuzen = new QVBoxLayout(islemKutusu);

    QHBoxLayout *miktarSatiri = new QHBoxLayout;
    miktarSatiri->addWidget(new QLabel("Miktar:"));
    miktarKutusu = new QSpinBox;
    miktarKutusu->setRange(1, 1000000);
    miktarSatiri->addWidget(miktarKutusu, 1);

    QPushButton *stokEkleButonu = new QPushButton("⬆️ Stok Girişi");
    QPushButton *stokCikarButonu = new QPushButton("⬇️ Stok Çıkışı");
    QPushButton *silButonu = new QPushButton("🗑️ Ürünü Sil");
    silButonu->setObjectName("silButonu");

    islemDuzen->addLayout(miktarSatiri);
    islemDuzen->addWidget(stokEkleButonu);
    islemDuzen->addWidget(stokCikarButonu);
    islemDuzen->addStretch();
    islemDuzen->addWidget(silButonu);

    altDuzen->addWidget(yeniUrunKutusu, 2);
    altDuzen->addWidget(islemKutusu, 1);
    anaDuzen->addLayout(altDuzen);

    // Alttaki özet yazısı (toplam ürün, kritik stok)
    ozetEtiketi = new QLabel;
    statusBar()->addWidget(ozetEtiketi);

    setCentralWidget(anaAlan);

    // Butonları fonksiyonlara bağla (signal -> slot)
    connect(ekleButonu, &QPushButton::clicked, this, &MainWindow::urunEkle);
    connect(stokEkleButonu, &QPushButton::clicked, this, &MainWindow::stokArttir);
    connect(stokCikarButonu, &QPushButton::clicked, this, &MainWindow::stokAzalt);
    connect(silButonu, &QPushButton::clicked, this, &MainWindow::urunSil);
    connect(aramaKutusu, &QLineEdit::textChanged, this, &MainWindow::tabloyuGuncelle);
}

// ---------------------------------------------------------------
// STİL: Uygulamanın renkleri ve görünüşü (QSS, CSS'e çok benzer)
// ---------------------------------------------------------------
void MainWindow::stilUygula()
{
    setStyleSheet(R"(
        QMainWindow { background-color: #f4f6fa; }
        QWidget { font-size: 14px; color: #1f2937; }

        QLabel#baslik {
            font-size: 24px;
            font-weight: bold;
            color: #1e3a5f;
        }

        QLineEdit, QComboBox, QSpinBox, QDoubleSpinBox {
            background: white;
            border: 1px solid #cbd5e1;
            border-radius: 8px;
            padding: 6px 10px;
        }
        QLineEdit:focus, QComboBox:focus, QSpinBox:focus, QDoubleSpinBox:focus {
            border: 1px solid #2563eb;
        }

        QTableWidget {
            background: white;
            alternate-background-color: #f8fafc;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            gridline-color: #e2e8f0;
            selection-background-color: #dbeafe;
            selection-color: #1f2937;
        }
        QHeaderView::section {
            background-color: #1e3a5f;
            color: white;
            font-weight: bold;
            padding: 8px;
            border: none;
        }

        QGroupBox {
            background: white;
            border: 1px solid #e2e8f0;
            border-radius: 10px;
            margin-top: 14px;
            padding: 14px;
            font-weight: bold;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 12px;
            padding: 0 4px;
            color: #1e3a5f;
        }

        QPushButton {
            background-color: #e2e8f0;
            border: none;
            border-radius: 8px;
            padding: 9px 14px;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #cbd5e1; }

        QPushButton#anaButon { background-color: #2563eb; color: white; }
        QPushButton#anaButon:hover { background-color: #1d4ed8; }

        QPushButton#silButonu { background-color: #fee2e2; color: #b91c1c; }
        QPushButton#silButonu:hover { background-color: #fecaca; }

        QStatusBar { color: #475569; }
    )");
}

// ---------------------------------------------------------------
// TABLO: Ürün listesini tabloya yazar (arama filtresiyle)
// ---------------------------------------------------------------
void MainWindow::tabloyuGuncelle()
{
    QString aranan = aramaKutusu->text().trimmed();
    urunTablosu->setRowCount(0);

    int kritikSayisi = 0;

    for (int i = 0; i < urunler.size(); i++) {
        Urun &urun = urunler[i];

        if (urun.stokAzMi()) {
            kritikSayisi++;
        }

        // Arama kutusu doluysa, eşleşmeyen ürünleri atla
        if (!aranan.isEmpty()
            && !urun.getAd().contains(aranan, Qt::CaseInsensitive)
            && !urun.getKategori().contains(aranan, Qt::CaseInsensitive)) {
            continue;
        }

        int satir = urunTablosu->rowCount();
        urunTablosu->insertRow(satir);

        QStringList degerler = {
            QString::number(urun.getId()),
            urun.getAd(),
            urun.getKategori(),
            QString::number(urun.getStokAdedi()),
            QString::number(urun.getFiyat(), 'f', 2),
            QString::number(urun.getMinStok())
        };

        for (int sutun = 0; sutun < degerler.size(); sutun++) {
            QTableWidgetItem *hucre = new QTableWidgetItem(degerler[sutun]);
            hucre->setTextAlignment(Qt::AlignCenter);

            // Stoğu az olan ürünleri kırmızı göster
            if (urun.stokAzMi()) {
                hucre->setBackground(QColor("#fee2e2"));
                hucre->setForeground(QColor("#b91c1c"));
            }
            urunTablosu->setItem(satir, sutun, hucre);
        }

        // Satırın hangi ürüne ait olduğunu gizlice sakla (ürün kodu)
        urunTablosu->item(satir, 0)->setData(Qt::UserRole, urun.getId());
    }

    ozetEtiketi->setText(QString("Toplam ürün: %1   |   ⚠️ Kritik stokta: %2")
                             .arg(urunler.size())
                             .arg(kritikSayisi));
}

// Tabloda seçili satırın, urunler listesindeki sırasını bulur
int MainWindow::seciliUrunIndeksi()
{
    int satir = urunTablosu->currentRow();
    if (satir < 0 || urunTablosu->item(satir, 0) == nullptr) {
        return -1;
    }

    int id = urunTablosu->item(satir, 0)->data(Qt::UserRole).toInt();
    for (int i = 0; i < urunler.size(); i++) {
        if (urunler[i].getId() == id) {
            return i;
        }
    }
    return -1;
}

// ---------------------------------------------------------------
// BUTON İŞLEMLERİ
// ---------------------------------------------------------------
void MainWindow::urunEkle()
{
    QString ad = adKutusu->text().trimmed();
    QString kategori = kategoriKutusu->currentText().trimmed();

    if (ad.isEmpty()) {
        QMessageBox::warning(this, "Eksik bilgi", "Lütfen ürün adını girin.");
        return;
    }
    if (kategori.isEmpty()) {
        kategori = "Diğer";
    }

    Urun yeniUrun(sonrakiId, ad, kategori,
                  stokKutusu->value(), fiyatKutusu->value(), minStokKutusu->value());
    urunler.append(yeniUrun);
    sonrakiId++;

    // Formu temizle
    adKutusu->clear();
    stokKutusu->setValue(0);
    fiyatKutusu->setValue(0);
    minStokKutusu->setValue(10);
    adKutusu->setFocus();

    dosyayaKaydet();
    tabloyuGuncelle();
}

void MainWindow::stokArttir()
{
    int i = seciliUrunIndeksi();
    if (i == -1) {
        QMessageBox::information(this, "Ürün seçilmedi", "Önce tablodan bir ürün seçin.");
        return;
    }

    urunler[i].stokEkle(miktarKutusu->value());
    dosyayaKaydet();
    tabloyuGuncelle();
}

void MainWindow::stokAzalt()
{
    int i = seciliUrunIndeksi();
    if (i == -1) {
        QMessageBox::information(this, "Ürün seçilmedi", "Önce tablodan bir ürün seçin.");
        return;
    }

    bool basarili = urunler[i].stokCikar(miktarKutusu->value());
    if (!basarili) {
        QMessageBox::warning(this, "Yetersiz stok",
                             QString("Stokta sadece %1 adet var.")
                                 .arg(urunler[i].getStokAdedi()));
        return;
    }

    dosyayaKaydet();
    tabloyuGuncelle();
}

void MainWindow::urunSil()
{
    int i = seciliUrunIndeksi();
    if (i == -1) {
        QMessageBox::information(this, "Ürün seçilmedi", "Önce tablodan bir ürün seçin.");
        return;
    }

    QMessageBox::StandardButton cevap = QMessageBox::question(
        this, "Ürünü sil",
        QString("\"%1\" silinsin mi?").arg(urunler[i].getAd()));

    if (cevap == QMessageBox::Yes) {
        urunler.removeAt(i);
        dosyayaKaydet();
        tabloyuGuncelle();
    }
}

// ---------------------------------------------------------------
// DOSYA: Ürünleri kaydeder ve açılışta geri yükler (CSV formatı)
// ---------------------------------------------------------------
QString MainWindow::dosyaYolu()
{
    QString klasor = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(klasor);
    return klasor + "/urunler.csv";
}

void MainWindow::dosyayaKaydet()
{
    QFile dosya(dosyaYolu());
    if (!dosya.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Hata", "Veriler kaydedilemedi.");
        return;
    }

    QTextStream yazici(&dosya);
    for (int i = 0; i < urunler.size(); i++) {
        Urun &u = urunler[i];
        // Noktalı virgül ayırıcı olduğu için isimlerdeki ';' karakterini temizliyoruz
        yazici << u.getId() << ";"
               << QString(u.getAd()).replace(";", ",") << ";"
               << QString(u.getKategori()).replace(";", ",") << ";"
               << u.getStokAdedi() << ";"
               << u.getFiyat() << ";"
               << u.getMinStok() << Qt::endl;
    }
}

void MainWindow::dosyadanYukle()
{
    QFile dosya(dosyaYolu());

    // İlk açılışta dosya yoksa örnek ürünlerle başla
    if (!dosya.exists()) {
        urunler.append(Urun(sonrakiId++, "A4 Fotokopi Kağıdı", "Kırtasiye", 45, 129.90, 20));
        urunler.append(Urun(sonrakiId++, "Kablosuz Mouse", "Elektronik", 4, 349.00, 5));
        urunler.append(Urun(sonrakiId++, "Bulaşık Deterjanı", "Temizlik", 60, 84.50, 15));
        dosyayaKaydet();
        return;
    }

    if (!dosya.open(QIODevice::ReadOnly | QIODevice::Text)) {
        return;
    }

    QTextStream okuyucu(&dosya);
    while (!okuyucu.atEnd()) {
        QStringList parcalar = okuyucu.readLine().split(";");
        if (parcalar.size() != 6) {
            continue;   // bozuk satırı atla
        }

        int id = parcalar[0].toInt();
        urunler.append(Urun(id, parcalar[1], parcalar[2],
                            parcalar[3].toInt(), parcalar[4].toDouble(),
                            parcalar[5].toInt()));

        if (id >= sonrakiId) {
            sonrakiId = id + 1;
        }
    }
}