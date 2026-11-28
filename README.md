# 📦 Stok Yönetim Sistemi

C++ ve Qt ile geliştirilmiş, küçük işletmeler için basit ve kullanışlı bir masaüstü stok takip uygulaması.

![Uygulama ekran görüntüsü](ekran-goruntusu.png)

## ✨ Özellikler

- **Ürün yönetimi:** Ürün ekleme ve silme
- **Stok hareketleri:** Seçili ürün için stok girişi ve çıkışı (yetersiz stok kontrolü ile)
- **Kritik stok uyarısı:** Minimum seviyenin altına düşen ürünler kırmızı ile gösterilir
- **Anlık arama:** Ürün adına veya kategoriye göre filtreleme
- **Kalıcı veri:** Tüm veriler otomatik olarak CSV dosyasına kaydedilir, uygulama kapanınca kaybolmaz
- **Özet bilgi:** Toplam ürün sayısı ve kritik stoktaki ürün sayısı
- **Modern arayüz:** Qt Style Sheets (QSS) ile özelleştirilmiş tasarım

## 🛠️ Kullanılan Teknolojiler

- **C++17**
- **Qt 6** (Qt Widgets)
- **QSS** (Qt Style Sheets) – arayüz tasarımı
- **CMake** – derleme sistemi

## 📁 Proje Yapısı

```
StokYonetim/
├── main.cpp           → Uygulamanın başlangıç noktası
├── mainwindow.h/.cpp  → Ana pencere: arayüz, buton işlemleri, dosya kaydetme
├── urun.h/.cpp        → Urun sınıfı: ürün bilgileri ve stok işlemleri
├── mainwindow.ui      → Qt Designer form dosyası
└── CMakeLists.txt     → Derleme ayarları
```

## 🚀 Nasıl Çalıştırılır?

1. [Qt](https://www.qt.io/download-open-source) ve Qt Creator'ı kurun (Qt 6).
2. Bu projeyi indirin:
   ```
   git clone https://github.com/KULLANICI_ADIN/StokYonetim.git
   ```
3. Qt Creator'da **File → Open File or Project** ile `CMakeLists.txt` dosyasını açın.
4. Sol alttaki **Run** butonuna basın.

## 🗺️ Yol Haritası

- [ ] Ürün bilgilerini düzenleme
- [ ] Tedarikçi bilgisi
- [ ] Excel/CSV dosyasından ürün içe aktarma
- [ ] SQLite veritabanı desteği
- [ ] Android sürümü

## 👩‍💻 Geliştirici

**Fatmanur** – Altınbaş Üniversitesi, Yönetim Bilişim Sistemleri
