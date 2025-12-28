#include <stdio.h>
#include <stdlib.h>


float *dosyadanAl(int *ogrenciSayisi,int *kapasite){
FILE *nfp;

if((nfp = fopen("notlar.txt","r"))==NULL){
    printf("Dosya acilamadi");
    }

float *liste = NULL;
float tempNot;

while(!feof(nfp)){
if(fscanf(nfp,"%f",&tempNot)){
    liste =realloc(liste,(*ogrenciSayisi + 1) * sizeof(float));
    liste [*ogrenciSayisi] = tempNot;
    (*ogrenciSayisi)++;
    }
}

*kapasite = *ogrenciSayisi;
fclose(nfp);
return liste;
}

float* notEkle(float *notListe, int *ogrenciSayisi, int *kapasite){
float temp;
if(*ogrenciSayisi == *kapasite){
    *kapasite += 1;
    notListe = realloc(notListe,(*kapasite) * sizeof(float));
}
printf("Ekleyeceginiz notu giriniz:\n",*ogrenciSayisi+1);
scanf("%f",&temp);
notListe[*ogrenciSayisi] = temp;
(*ogrenciSayisi)++;
return notListe;

}
void dosyayaKaydet(float *notListe,int ogrenciSayisi){
FILE *nfp;

if((nfp = fopen("notlar.txt","w"))==NULL){
    printf("Dosya acilamadi");
    return;
    }
for(int i = 0;i<ogrenciSayisi;i++){
    if(i == ogrenciSayisi-1)
        fprintf(nfp,"%.2f",notListe[i]);
    else
        fprintf(nfp,"%.2f\n",notListe[i]);
    }

fclose(nfp);
}


void basariDurumu(float *notListe, int ogrenciSayisi){
    float ortalama, toplam = 0;
    int gecen = 0, kalan =0;
    for(int i = 0; i < ogrenciSayisi;i++){
        toplam += notListe[i];
    }
    ortalama = toplam / ogrenciSayisi;

    for(int i = 0; i< ogrenciSayisi; i++){
        if(notListe[i] >= ortalama)
            gecen++;
        else
            kalan++;
    }
    printf("Sinif ortalamasi: %.2f\nOrtalama ve ustu alan ogrenci sayisi: %d\nOrtalama ve alti alan ogrenci sayisi: %d\nBasari orani: %.2f",ortalama,gecen,kalan,((float)gecen/ogrenciSayisi) * 100);

}

void maxNot(float *notListe, int ogrenciSayisi){
    float temp = 0;
    for(int i = 0;i < ogrenciSayisi;i++){
        if(notListe[i] > temp){
            temp = notListe[i];
        }
    }
    printf("\nEn yuksek not %.2f!\n",temp);
}

int main(){
float *notListe = NULL;
int ogrenciSayisi = 0;
int kapasite;
int secim;

notListe = dosyadanAl(&ogrenciSayisi,&kapasite);

while(1){
secim = 0;

printf("\nHangi islemi yapmak istersiniz\n1-Notlari goruntule\n2-Listeye not ekle\n3-Sinifin basari oranini goruntule\n4-En yuksek notu goruntule\n5-Dosyayi kaydet ve cik.\n");
scanf("%d",&secim);

if(secim == 1){
    for(int i = 0; i<ogrenciSayisi; i++){
        printf("%d. %.2f\n", i+1 ,notListe[i]);
    }
}
else if(secim == 2){
    notListe = notEkle(notListe,&ogrenciSayisi,&kapasite);
    printf("\n%.2f %dinci sayi olarak listeye eklendi!\n",notListe[ogrenciSayisi-1],ogrenciSayisi);
}
else if(secim == 3){
    basariDurumu(notListe,ogrenciSayisi);
}
else if(secim == 4){
    maxNot(notListe,ogrenciSayisi);
}
else if(secim == 5){
    dosyayaKaydet(notListe,ogrenciSayisi);
    printf("\nNotlar dosyaya kaydedilmistir.\n");
    break;
}
else
    printf("\nLutfen verilen secenekler arasinda secim yapin.\n");
}
free(notListe);
}