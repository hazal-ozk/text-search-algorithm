#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#define max_satir 1000
#define max 100
#define max_kelime 10

void kucukHarfCevir(char metin[]) {
    int i = 0;
    while (metin[i] != '\0') {
        metin[i] = tolower(metin[i]);
        i++;
    }
}
int kelimeSay(char satir[], char kelime[]) {
    int sayac = 0;
    char *bulunanKelime;
    int len = strlen(kelime);

    bulunanKelime = strstr(satir, kelime);
    while (bulunanKelime != NULL) {
        
        int sol_kontrol = (bulunanKelime == satir) || isalnum(*(bulunanKelime-1)) == 0;
        int sag_kontrol = (*(bulunanKelime + len) == '\0') || isalnum(*(bulunanKelime + len)) == 0;
        if(sol_kontrol && sag_kontrol){
            sayac++;
        }
        bulunanKelime = strstr(bulunanKelime + len, kelime);
    }
    return sayac;
}

int main() {
    FILE *dosya, *rapor;
    char dosyaAdi[max];
    char satir[max_satir];
    char kopya[max_satir];
    char kelimeler[max_kelime][max];
    int kelimeSayaclari[max_kelime] = {0};
    int kelimeSayisi;
    int satirNo = 0;
    int toplam = 0;

    do
    {
        printf("Islennecek dosya adini giriniz(cikmak icin 'q' yazin): ");
        scanf("%99s", dosyaAdi);
        
        if(strcmp(dosyaAdi,"q") == 0){
            printf("Programdan cikiliyor...\n");
            return 0;
        }
        
        dosya = fopen(dosyaAdi,"r");
        if(dosya == NULL){
            printf("HATA: '%s' dosyasi bulunamadi. Lutfen tekrar deneyin.\n",dosyaAdi);
        }

    } while (dosya == NULL);
    

    printf("Kac kelime aranacak: ");
    scanf("%d", &kelimeSayisi);

    while(kelimeSayisi <= 0 || kelimeSayisi > max_kelime){
        printf("HATA: Gireceginiz kelime sayisi 1 ile %d arasinda olmalidir\n", max_kelime);
        printf("Lutfen tekrar girin: ");
        scanf("%d", &kelimeSayisi);
    }

    for (int i = 0; i < kelimeSayisi; i++) {
        printf("%d. kelime: ", i + 1);
        scanf("%99s", kelimeler[i]);
        kucukHarfCevir(kelimeler[i]);
    }

    

    rapor = fopen("rapor.txt", "w");
    clock_t basla = clock();
    
    if (rapor == NULL) {
        printf("Rapor dosyasi olusturulamadi!\n");
        fclose(dosya);
        return 1;
    }
    fprintf(rapor, "---DETAYLI ARAMA RAPORU---\n");

    while (fgets(satir, max_satir, dosya) != NULL) {
        satirNo++;

        strcpy(kopya, satir);
        kucukHarfCevir(kopya);

        int bulundu = 0;

        for (int i = 0; i < kelimeSayisi; i++) {
            int adet = kelimeSay(kopya, kelimeler[i]);

            if (adet > 0) {
                if (bulundu == 0) {
                    fprintf(rapor, "\n[Satir %d]: %s\n", satirNo, satir);
                    bulundu = 1;
                }
                fprintf(rapor, "> '%s' kelimesi %d kez gecti.\n", kelimeler[i], adet);
                kelimeSayaclari[i] += adet;
                toplam += adet;
            }
        }
    }
    clock_t bitis = clock();
    double sure = (double)(bitis - basla)/CLOCKS_PER_SEC;

    fprintf(rapor, "\n\n--GENEL OZET--\n");
    printf("\n--ARAMA SONUCLARI--\n");

    if (toplam == 0) {
        printf("\nKelime bulunamadi.\n");
        fprintf(rapor, "\nKelime bulunamadi.\n");
    } else {
        for(int i= 0; i<kelimeSayisi; i++){
            char sonuc[150];
            sprintf(sonuc, "'%s' kelimesi toplam %d kez bulundu.\n", kelimeler[i], kelimeSayaclari[i]);
            printf("%s", sonuc);
            fprintf(rapor, "%s", sonuc);
        }
        printf("\nToplam tekrar sayisi: %d\n", toplam);
        printf("Islem suresi: %.4f saniye", sure);
        fprintf(rapor, "\nToplam tekrar sayisi: %d\nIslem suresi: %.4f saniye\n", toplam, sure);
    }

    fclose(dosya);
    fclose(rapor);
    printf("\nArama islemi tammalandi!\n");
    return 0;
}