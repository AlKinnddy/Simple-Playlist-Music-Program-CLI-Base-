#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define MAX_TEXT 100

typedef struct Lagu{
    int id;
    char judul[max_text];
    char artis[max_text];
    int durasi;
    float rating;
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
Lagu *cariLagu(Playlist *p, int id);

int main(){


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
        pritnf("Playlist masih kosong.\n");
        return;
    }

    Lagu *bantu = p->head;
    int nomor = 1;
    do{
        printf("%d. [ID %d] %s - %s (%d:%.2f)", nomor, bantu->id, bantu->judul, bantu->artis, bantu->durasi / 60, bantu->durasi % 60);
        
        if(bantu = p->current){
            print(" <---- diputar");
        }
        printf("\n");

        bantu = bantu->next;
        nomor++;
    }while(bantu != p->head);
}