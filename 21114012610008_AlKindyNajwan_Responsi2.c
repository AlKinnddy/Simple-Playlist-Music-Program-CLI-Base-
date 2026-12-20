#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define MAX_TEXT 100    
#define MAX_GENRE 20
#define JUMLAH_GENRE 5

const char daftarGenre[JUMLAH_GENRE][MAX_GENRE] = {
    "Pop", "Rock", "Indie", "R&B", "Lainnya"
};

typedef struct Lagu{
    int id;
    char judul[MAX_TEXT];
    char artis[MAX_TEXT];
    int durasi;
    int genre;
    struct Lagu *next;
    struct Lagu *prev;
} Lagu;

typedef struct{
    Lagu *head;
    Lagu *current;
    int jumlah;
    int repeat;
} Playlist;

void tambahLagu(Playlist *p, Lagu *baru);
void hapusLagu(Playlist *p, Lagu *hapus);
void tampilkanPlaylist(Playlist *p);
void tambahLaguBaru(Playlist *p, int id, const char *judul, const char *artis, int durasi, int genre);
void bebaskanSemua(Playlist *p);
void bacaTeks(const char *pesan, char *tujuan, int ukuran);
int nextLagu(Playlist *p);
int previousLagu(Playlist *p);
void tampilkanMenu(void);
void tampilkanGenre(void);
void statistikGenre(Playlist *p);
void shuffleLagu(Playlist *p);
void kecilHuruf(const char *asal, char *tujuan, int ukuran);
void cariJudulArtis(Playlist *p, const char *kunci);
void tukarData(Lagu *a, Lagu *b);
void urutkanLagu(Playlist *p, int kriteria);
int bandingkan(Lagu *a, Lagu *b, int kriteria);
int bacaInt(const char *pesan, int min, int max);
int hitungDurasi(Lagu *node, Lagu *head);
int hitungTotalDurasi(Playlist *p);
Lagu *buatLagu(int id, const char *judul, const char *artis, int durasi, int genre); //durasinya dalam detik
Lagu *cariLagu(Playlist *p, int id);




int main(void){
    srand((unsigned) time(NULL));
    Playlist playlist = {NULL, NULL, 0, 0};
    int pilihan;
    int idBerikut = 1;

    do{
        tampilkanMenu();
        printf("Repeat: %s\n", playlist.repeat ? "ON" : "OFF");
        pilihan = bacaInt("Pilih Menu: ", 0, 11);

        switch(pilihan){
            case 1: {
                char judul[MAX_TEXT], artis[MAX_TEXT];
                bacaTeks("Judul: ", judul, MAX_TEXT);
                bacaTeks("Artis: ", artis, MAX_TEXT);
                int menit = bacaInt("Durasi (menit): ", 0, 600);
                int detik = bacaInt("Durasi (detik): ", 0, 59);
                int durasi = menit * 60 + detik;
                tampilkanGenre();
                int genre = bacaInt("Pilih Genre: ", 1, JUMLAH_GENRE) - 1;

                if(durasi == 0){
                    printf("Durasi tidak boleh nol!\n");
                }else{
                    tambahLaguBaru(&playlist, idBerikut, judul, artis, durasi, genre);
                    idBerikut++;
                }
                break;
            }
            case 2: {
                if(playlist.head == NULL){
                    printf("Playlist masih kosong\n");
                }else{
                    tampilkanPlaylist(&playlist);
                    int id = bacaInt("ID Lagu yang mau dihapus: ", 1, 1000);
                    Lagu *target = cariLagu(&playlist, id);
                    if(target == NULL){ 
                        printf("Lagu tidak ditemukan\n");
                    }else{
                        char buff[10];
                        printf("Yakin akan menghapus ? (y/n): ");
                        if(fgets(buff, sizeof(buff), stdin) == NULL){
                            buff[0] = 'n';
                        }
                        char yakin = buff[0];   
                        if(yakin == 'y' || yakin == 'Y'){
                        printf("Berhasil menghapus %s\n", target->judul);
                        hapusLagu(&playlist, target);
                        }else{
                            printf("Hapus dibatalkan\n");
                        }
                    }
                }
                break;
            }
            case 3: {
                tampilkanPlaylist(&playlist);
                break;
            }
            case 4: {
                if(nextLagu(&playlist)){
                    tampilkanPlaylist(&playlist);
                }
                break;
            }
            case 5: {
                if(previousLagu(&playlist)){
                    tampilkanPlaylist(&playlist);
                }
                break;
            }
            case 6: {
                playlist.repeat = !playlist.repeat;
                break;
            }
            case 7:{
                int total = hitungTotalDurasi(&playlist);
                printf("Waww! kamu mendengarkan selama %d:%.02d dari %d lagu...\n", total / 60, total % 60, playlist.jumlah);
                break;
            }
            case 8: {
                statistikGenre(&playlist);
                break;
            }
            case 9: {
                shuffleLagu(&playlist);
                break;
            }
            case 10: {
                char kunci[MAX_TEXT];
                bacaTeks("Kata Kunci: ", kunci, MAX_TEXT);
                cariJudulArtis(&playlist, kunci);
                break;
            }
            case 11: {
                printf("1. Judul (A-Z)\n2. Durasi terpendek\n3. Durasi terpanjang\n");
                int kriteria = bacaInt("Urutkan berdasarkan: ", 1, 3);
                urutkanLagu(&playlist, kriteria);
                tampilkanPlaylist(&playlist);
                break;
            }
            case 0: {
                printf("Sudah mendingan setelah dengar lagu? Sampai Jumpaaa....\n");
                break;
            }
        }
    }while(pilihan != 0);
    
    bebaskanSemua(&playlist);

    return 0;
}




// Function
void tampilkanMenu(void){
    printf("\n<=========PLAYLIST MUSIKKK=========>\n");
    printf("1. Tambah Lagu\n");
    printf("2. Hapus Lagu\n");
    printf("3. Lihat Playlist\n");
    printf("4. Next\n");
    printf("5. Previous\n");
    printf("6. Repeat ON/OFF\n");
    printf("7. Total Durasi Mendengar\n");
    printf("8. Statistik Mendengar per Genre\n");
    printf("9. Shuffle Lagu\n");
    printf("10. Cari Lagu\n");
    printf("11. Urutkan Lagu\n");
    printf("0. Keluar\n");
}

void tambahLagu(Playlist *p, Lagu *baru){
    if(p->head == NULL){
        baru->next = baru;
        baru->prev = baru;
        p->head = baru;
        p->current = baru;
    }else{
        Lagu *ekor = p->head->prev;
        baru->prev = ekor;
        baru->next = p->head;
        ekor->next = baru;
        p->head->prev = baru;
    }
    p->jumlah++;
}

void hapusLagu(Playlist *p, Lagu *hapus){
    if(hapus->next == hapus){
        p->head = NULL;
        p->current = NULL;
    }else{
        hapus->prev->next = hapus->next;
        hapus->next->prev = hapus->prev;

        if(p->head == hapus){
            p->head = hapus->next;
        }
        if(p->current == hapus){
            p->current = hapus->next;
        }
    }
    free(hapus);
    p->jumlah--;
}

Lagu *cariLagu(Playlist *p, int id){
    if(p->head == NULL){
        return NULL;
    }

    Lagu *bantu = p->head;
    do{
        if(bantu->id == id){
            return bantu;
        }
        bantu = bantu->next;
    }while(bantu != p->head);

    return NULL;
}

void tampilkanPlaylist(Playlist *p){
    if(p-> head == NULL){
        printf("Playlist masih kosong.\n");
        return;
    }

    Lagu *bantu = p->head;
    int nomor = 1;
    do{
        printf("%d. [ID %d] %s - %s (%d:%.2d)", nomor, bantu->id, bantu->judul, bantu->artis, bantu->durasi / 60, bantu->durasi % 60);
        
        if(bantu == p->current){
            printf(" <---- diputar");
        }
        printf("\n");

        bantu = bantu->next;
        nomor++;
    }while(bantu != p->head);
}

Lagu *buatLagu(int id, const char *judul, const char *artis, int durasi, int genre){
    Lagu *baru = (Lagu*)malloc(sizeof(Lagu));
    if(baru == NULL){
        return NULL;
    }

    baru->id = id;
    strncpy(baru->judul, judul, MAX_TEXT - 1);
    baru->judul[MAX_TEXT - 1] = '\0';
    strncpy(baru->artis, artis, MAX_TEXT - 1);
    baru->artis[MAX_TEXT - 1] = '\0';
    baru->durasi = durasi;
    baru->genre = genre;

    baru->next = NULL;
    baru->prev = NULL;

    return baru;
}

void tambahLaguBaru(Playlist *p, int id, const char *judul, const char *artis, int durasi, int genre){
    Lagu *baru = buatLagu(id, judul, artis, durasi, genre);
    if(baru == NULL){
        printf("Gagal menambah lagu: memori penuh.\n");
        return;
    }
    tambahLagu(p, baru);
}

void bebaskanSemua(Playlist *p) {
    while (p->head != NULL) {
        hapusLagu(p, p->head);
    }
}

int bacaInt(const char *pesan, int min, int max){
    char buff[50];
    char *akhir;
    long nilai;

    while(1){
        printf("%s", pesan);
        if(fgets(buff, sizeof(buff), stdin) == NULL){
            return min;
        }
        nilai = strtol(buff, &akhir, 10);
        if(akhir == buff || (*akhir != '\n' && *akhir != '\0')){
            printf("Input harus berupa angka!\n");
        }else if(nilai < min || nilai > max){
            printf("Input harus dalam rentang %d - %d!\n", min, max);
        }else{
            return (int)nilai;
        }
    }
}

void bacaTeks(const char *pesan, char *tujuan, int ukuran){
    do{
        printf("%s", pesan);
        if(fgets(tujuan, ukuran, stdin) == NULL){
            tujuan[0] = '\0';
            return;
        }
        tujuan[strcspn(tujuan, "\n")] = '\0';
        if(strlen(tujuan) == 0){
            printf("Teks tidak boleh kosong!\n");
        }
    }while(strlen(tujuan) == 0);
}

int nextLagu(Playlist *p){
    if (p->current == NULL){
        printf("Playlist masih kosong.\n");
        return 0;
    }else if(p->current->next == p->head && p->repeat == 0){
        printf("Sudah di lagu terakhir.\n");
        return 0;
    }
    p->current = p->current->next;
    return 1;
}

int previousLagu(Playlist *p){
    if (p->current == NULL){
        printf("Playlist masih kosong.\n");
        return 0;
    }else if(p->current == p->head && p->repeat == 0){
        printf("Sudah di lagu pertama.\n");
        return 0;
    }
    p->current = p->current->prev;
    return 1;
}

int hitungDurasi(Lagu *node, Lagu *head){
    if(node->next == head){
        return node->durasi;
    }
    return node->durasi + hitungDurasi(node->next, head);
}

int hitungTotalDurasi(Playlist *p){
    if(p->head == NULL){
        return 0;
    }
    return hitungDurasi(p->head, p->head);
}

void tampilkanGenre(void){
    for(int i = 0; i < JUMLAH_GENRE; i++){
        printf("%d. %s\n", i + 1, daftarGenre[i]);
    }
}

void statistikGenre(Playlist *p){
    if(p->head == NULL){
        printf("Playlist masih kosong\n");
        return;
    }

    int stat[JUMLAH_GENRE][2];

    for(int i = 0; i < JUMLAH_GENRE; i++){
        for(int j = 0; j < 2; j++){
            stat[i][j] = 0;
        }
    }

    Lagu *bantu = p->head;

    do{
        stat[bantu->genre][0]++;
        stat[bantu->genre][1] += bantu->durasi;
        bantu = bantu->next;
    }while(bantu != p->head);

    for(int i = 0; i < JUMLAH_GENRE; i++){
        if(stat[i][0] > 0){
            float rata = (float)stat[i][1] / stat[i][0];
            printf("%-10s: %d lagu, total %d:%.2d, rata-rata %.1f detik\n", daftarGenre[i], stat[i][0], stat[i][1] / 60, stat[i][1] % 60, rata);
        }
    }
}

void shuffleLagu(Playlist *p){
    if(p->head == NULL){
        printf("Playlist masih kosong\n");
        return;
    }

    Lagu **urutan = (Lagu **)malloc(p->jumlah * sizeof(Lagu *));
    if(urutan == NULL){
        printf("Gagal shuffle karena memori penuh\n");
        return;
    }

    Lagu *bantu = p->head;
    int i = 0;
    do{
        urutan[i] = bantu;
        i++;
        bantu = bantu->next;
    }while(bantu != p->head);

    for(int i = p->jumlah - 1; i > 0; i--){
        int j = rand() % (i + 1);
        Lagu *tukar = urutan[i];
        urutan[i] = urutan [j];
        urutan[j] = tukar;
    }

    printf("Hasil Shuffle: \n");
    for(int i = 0; i < p->jumlah; i++){
        printf("%d. %s - %s\n", i + 1, urutan[i]->judul, urutan[i]->artis);
    }
    p->current = urutan[0];

    free(urutan);
}

void kecilHuruf(const char *asal, char *tujuan, int ukuran){
    int i;
    for(i = 0; i < ukuran - 1 && asal[i] != '\0'; i++){
        tujuan[i] = (char)tolower((unsigned char) asal[i]);
    }
    tujuan[i] = '\0';
}

void cariJudulArtis(Playlist *p, const char *kunci){
    if(p->head == NULL){
        printf("Playlist masih kosong\n");
        return;
    }

    char kunciKecil[MAX_TEXT], judulKecil[MAX_TEXT], artisKecil[MAX_TEXT];
    kecilHuruf(kunci, kunciKecil, MAX_TEXT);

    int ketemu = 0;
    Lagu *bantu = p->head;
    do{
        kecilHuruf(bantu->judul, judulKecil, MAX_TEXT);
        kecilHuruf(bantu->artis, artisKecil, MAX_TEXT);

        if(strstr(judulKecil, kunciKecil) != NULL || strstr(artisKecil, kunciKecil) != NULL){
            printf("[ID %d] %s - %s (%d:%.2d)\n", bantu->id, bantu->judul, bantu->artis, bantu->durasi / 60, bantu->durasi % 60);
            ketemu++;
        }
        bantu = bantu->next;
    }while(bantu != p->head);

    if(ketemu == 0){
        printf("Lagu tidak ditemukan\n");
    }else{
        printf("%d Lagu ditemukan\n", ketemu);
    }
}

void tukarData(Lagu *a, Lagu *b){
    Lagu *aNext = a->next, *aPrev = a->prev;
    Lagu *bNext = b->next, *bPrev = b->prev;

    Lagu sementara = *a;
    *a = *b;
    *b = sementara;

    a->next = aNext, a->prev = aPrev;
    b->next = bNext, b->prev = bPrev;
}

int bandingkan(Lagu *a, Lagu *b, int kriteria){
    if(kriteria == 1){
        char x[MAX_TEXT], y[MAX_TEXT];
        kecilHuruf(a->judul, x, MAX_TEXT);
        kecilHuruf(b->judul, y, MAX_TEXT);
        return strcmp(x, y);
    }else if(kriteria == 2){
        return a->durasi - b->durasi;
    }
    return b->durasi - a->durasi;
}

void urutkanLagu(Playlist *p, int kriteria){
    if(p->head == NULL || p->jumlah < 2){
        return;
    }

    int idputar = p->current->id;

    for(int i = 0; i < p->jumlah - 1; i++){
        Lagu *bantu = p->head; 
        for(int j = 0; j < p->jumlah - 1; j++){
            if(bandingkan(bantu, bantu->next, kriteria) > 0){
                tukarData(bantu, bantu->next);
            }
            bantu = bantu->next;
        }
    }
    p->current = cariLagu(p, idputar);
}