#include <iostream>
#include <conio.h>
#include <math.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>
#include <fstream>

using namespace std;

struct Siparisler
{
    char urunAdi[50];
    char musteri[50];
    int masaNo;
    int adet;
    float tutar;
};


void MenuGoster(int &secim)
{
    system("cls");
    cout << "-------------------------------------" << endl;
    cout << "|   KAFE SIPARIS TAKIP OTOMASYONU   |" << endl;
    cout << "-------------------------------------" << endl;
    cout << "| 1 - Yeni Siparis Ekle             |" << endl;
    cout << "| 2 - Siparis Ara                   |" << endl;
    cout << "| 3 - Tum Siparisleri Listele       |" << endl;
    cout << "| 4 - Siparis Sil                   |" << endl;
    cout << "| 5 - Cikis                         |" << endl;
    cout << "-------------------------------------" << endl;
    cout << "Seciminiz: ";
    cin >> secim;
    cin.ignore();
    
}


void SiparisEkle()
{
    ofstream dosya("siparisler.dat", ios::binary | ios::app); 
    if (!dosya)
    {
        cout << "Dosya acilamadi..." << endl;
        return;
    }

    Siparisler s;
    char devam;

    do
    {
        system("cls");
        cout << "--- YENI SIPARIS EKLE ---" << endl;

        cout << "Urun Adi: ";
        cin.getline(s.urunAdi, 50);

        cout << "Urun Adeti: ";
        cin >> s.adet;

        cout << "Masa No: ";
        cin >> s.masaNo;
        cin.ignore();

        cout << "Musteri Adi: ";
        cin.getline(s.musteri, 50);

        cout << "Toplam Tutar: ";
        cin >> s.tutar;
        cin.ignore();

        dosya.write((char*)&s, sizeof(Siparisler));

        cout << "Baska Siparis Eklemek Ister misiniz? (E/H): ";
        cin >> devam;
        cin.ignore();

    } while (devam == 'e' || devam == 'E');

    dosya.close();
}

void SiparisAra()
{
    ifstream dosya("siparisler.dat", ios::binary);
    if (!dosya)
    {
        cout << "Siparis dosyasi bulunamadi!" << endl;
        getch();
        return;
    }

    int aramaSecim;
    system("cls");
    cout << "--- SIPARIS ARAMA ---" << endl;
    cout << "1 - Musteri Adina Gore" << endl;
    cout << "2 - Urun Adina Gore" << endl;
    cout << "3 - Masa Numarasina Gore" << endl;
    cout << "Seciminiz: ";
    cin >> aramaSecim;
    cin.ignore();

    Siparisler s;
    bool bulundu = false;
    int sayac = 0;

    if (aramaSecim == 1 || aramaSecim == 2)
    {
        string arananMetin;
        cout << "Aranacak kelimeyi giriniz: ";
        getline(cin, arananMetin);

        system("cls");
        cout << "--- ARAMA SONUCLARI ---" << endl;
        while (dosya.read((char*)&s, sizeof(Siparisler)))
        {
            string kontrolEdilecek = (aramaSecim == 1) ? s.musteri : s.urunAdi;
            
            if (kontrolEdilecek.find(arananMetin) != -1)
            {
                sayac++;
                cout << "Siparis No: " << sayac << endl;
                cout << "Musteri: " << s.musteri << " | Urun: " << s.urunAdi 
                     << " | Masa: " << s.masaNo << " | Tutar: " << s.tutar << " TL" << endl;
                cout << "-------------------------------------" << endl;
                bulundu = true;
            }
        }
    }
    else if (aramaSecim == 3)
    {
        int arananMasa;
        cout << "Aranacak Masa No: ";
        cin >> arananMasa;
        cin.ignore();

        system("cls");
        cout << "--- MASA " << arananMasa << " SIPARISLERI ---" << endl;
        while (dosya.read((char*)&s, sizeof(Siparisler)))
        {
            if (s.masaNo == arananMasa)
            {
                sayac++;
                cout << "Siparis No: " << sayac << endl;
                cout << "Musteri: " << s.musteri << " | Urun: " << s.urunAdi 
                     << " | Tutar: " << s.tutar << " TL" << endl;
                cout << "-------------------------------------" << endl;
                bulundu = true;
            }
        }
    }

    if (!bulundu)
        cout << "Eslesen kayit bulunamadi." << endl;
    else
        cout << "Toplam " << sayac << " kayit listelendi." << endl;

    dosya.close();
    cout << "Geri donmek icin tusa basin...";
    getch();
}


void SiparisListele()
{
    {
    ifstream dosya("siparisler.dat", ios::binary);
    if (!dosya)
    {
        cout << "Siparis bulunamadi!" << endl;
        getch();
        return;
    }

    Siparisler s;
    system("cls");
    cout << "--- TUM SIPARISLER ---" << endl;
    
    int sayac = 0;

    while (dosya.read((char*)&s, sizeof(Siparisler)))
    {
        sayac++;
        cout << "----------------------" << endl;
        cout << "Siparis No: " << sayac << endl;
        cout << "Urun: " << s.urunAdi << endl;
        cout << "Masa: " << s.masaNo << endl;
        cout << "Musteri: " << s.musteri << endl;
        cout << "Tutar: " << s.tutar << " TL" << endl;
    }

    cout << "----------------------" << endl;
    cout << "Toplam Siparis Sayisi: " << sayac << endl;
    dosya.close();
    cout << "Geri donmek icin tusa basin...";
    getch();
    }
}   

void SiparisSil()
{
    ifstream dosya("siparisler.dat", ios::binary);
    if (!dosya)
    {
        cout << "Siparis dosyasi acilamadi!" << endl;
        getch();
        return;
    }

    string aranan;
    system("cls");
    cout << "--- SIPARIS SILME ---" << endl;
    cout << "Silmek istediginiz musterinin adini giriniz veya siparis listesi icin enter'a basin: ";
    getline(cin, aranan);

    Siparisler s;
    int bulunanSayisi = 0;
    
    system("cls");
    cout << "--- BULUNAN KAYITLAR ---" << endl;
    while (dosya.read((char*)&s, sizeof(Siparisler)))
    {
        string musteriAdi = s.musteri;
        if (musteriAdi.find(aranan) != -1)
        {
            bulunanSayisi++;
            cout << bulunanSayisi << ") " 
                 << "Musteri: " << s.musteri 
                 << " | Urun: " << s.urunAdi 
                 << " | Masa: " << s.masaNo 
                 << " | Tutar: " << s.tutar << " TL" << endl;
        }
    }

    if (bulunanSayisi == 0)
    {
        cout << "Aranan kriterde kayit bulunamadi." << endl;
        dosya.close();
        getch();
        return;
    }

    int silinecekNo;
    cout << "\nSilmek istediginiz kaydin sira numarasini giriniz: ";
    cin >> silinecekNo;
    cin.ignore();

    dosya.clear();
    dosya.seekg(0, ios::beg);
    
    ofstream temp("temp.dat", ios::binary);
    int sayac = 0;
    bool silindi = false;

    while (dosya.read((char*)&s, sizeof(Siparisler)))
    {
        string musteriAdi = s.musteri;
        if (musteriAdi.find(aranan) != -1)
        {
            sayac++;
            if (sayac == silinecekNo)
            {
                silindi = true;
                continue;
            }
        }
        temp.write((char*)&s, sizeof(Siparisler));
    }

    dosya.close();
    temp.close();

    remove("siparisler.dat");
    rename("temp.dat", "siparisler.dat");

    if (silindi)
        cout << "Siparis basariyla silindi." << endl;
    else
        cout << "Hatali sira numarasi secildi!" << endl;

    cout << "Ana menuye donmek icin tusa basin...";
    getch();
}

int main()
{   
    int secim;
    do{
        
        MenuGoster(secim);

        switch (secim)
        {
        case 1:
            SiparisEkle();
            break;

        case 2:
            SiparisAra();
            break;

        case 3:
            SiparisListele();
            break;
        case 4:
            SiparisSil();
            break;
        case 5:
            cout << "Programdan cikiliyor..." << endl;
            break;

        default:
            cout << "Geçersiz işlem yaptiniz." << endl;
        }
        
    }while (secim != 5);
    


    system("pause");
    return 0;
}