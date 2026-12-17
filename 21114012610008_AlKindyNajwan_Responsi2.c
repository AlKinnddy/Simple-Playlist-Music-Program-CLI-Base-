#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>
#include <time.h>
#include <ctype.h>

#define max_text 100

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
            p-current = hapus->next;
        }
    }
    free(hapus);
    p->jumlah--;
}