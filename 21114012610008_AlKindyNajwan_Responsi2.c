#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define MAX_TEXT 100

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
Lagu *buatLagu(int id, const char *judul, const char *artis, int durasi, int genre); //durasinya dalam detik
Lagu *cariLagu(Playlist *p, int id);

int main(void){
    Playlist playlist = {NULL, NULL, 0, 0};

    tambahLaguBaru(&playlist, 1, "Kan gen (Ku Kan Datang)", "Dewa 19", 335, 0);
    tambahLaguBaru(&playlist, 2, "Lalu Biru", "eleanor whisper", 325, 0);
    tambahLaguBaru(&playlist, 3, "Anything You Want", "Reality Club", 237, 0);

    tampilkanPlaylist(&playlist);
    
    bebaskanSemua(&playlist);

    return 0;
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