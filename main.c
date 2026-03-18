#include <stdio.h>
#include <string.h>
#include <ctype.h>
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
        sayac++;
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
    int kelimeSayisi;
    int satirNo = 0;
    int toplam = 0;

    printf("Dosya adini giriniz: ");
    scanf("%s", dosyaAdi);

    printf("Kac kelime aranacak: ");
    scanf("%d", &kelimeSayisi);

    for (int i = 0; i < kelimeSayisi; i++) {
        printf("%d. kelime: ", i + 1);
        scanf("%s", kelimeler[i]);
        kucukHarfCevir(kelimeler[i]);
    }

    dosya = fopen(dosyaAdi, "r");
    if (dosya == NULL) {
        printf("Dosya acilamadi, lütfen tekrar deneyiniz.\n");
        return 1;
    }

    rapor = fopen("rapor.txt", "w");
    if (rapor == NULL) {
        printf("Rapor dosyasi olusturulamadi!\n");
        fclose(dosya);
        return 1;
    }

    while (fgets(satir, max_satir, dosya) != NULL) {
        satirNo++;

        strcpy(kopya, satir);
        kucukHarfCevir(kopya);

        int bulundu = 0;

        for (int i = 0; i < kelimeSayisi; i++) {
            int adet = kelimeSay(kopya, kelimeler[i]);

            if (adet > 0) {
                if (bulundu == 0) {
                    fprintf(rapor, "\n%d. satir:\n", satirNo);
                    bulundu = 1;
                }
                fprintf(rapor, "%s: %d\n", kelimeler[i], adet);
                toplam += adet;
            }
        }
    }

    if (toplam == 0) {
        printf("\nKelime bulunamadi.\n");
        fprintf(rapor, "\nKelime bulunamadi.\n");
    } else {
        printf("\nToplam tekrar sayisi: %d\n", toplam);
        fprintf(rapor, "\nToplam tekrar sayisi: %d\n", toplam);
    }

    fclose(dosya);
    fclose(rapor);
    printf("Arama islemi tammalandi!\n");
    return 0;
}