/* File : SIDONA.h */
/* Deskripsi : definisi dan spesifikasi ADT SIDONA (Sistem Donasi Bencana) */
/*             dengan representasi fisik berkait*/
/* Tanggal : 2026-12-01 */

#ifndef SIDONA_H
#define SIDONA_H

#include "boolean.h"
#include <stdio.h>
#include <stdlib.h>

/* pendefinisian macro */
#define NIL NULL
#define First(L) (L).First
#define info(P) (P)->info
#define next(P) (P)->next
/* Tambahan untuk Tree */
#define left(P) (P)->left
#define right(P) (P)->right
/****************** DEFINISI TYPE BARANG & LISTBARANG ******************/
/* Type Barang = < nama: string, jumlah: integer, satuan: string > */
typedef struct
{
    char nama[50];
    int jumlah;
    char satuan[20];
} Barang;

/* Type adrBarang = pointer to ElmBarang */
typedef struct tElmBarang *adrBarang;

/* Type ElmBarang = < info: Barang, next: adrBarang > */
typedef struct tElmBarang
{
    Barang info;
    adrBarang next;
} ElmBarang;

/* Type ListBarang = < First: adrBarang > */
typedef struct
{
    adrBarang First;
} ListBarang;

/****************** DEFINISI TYPE DERMAWAN & LISTDERMAWAN ******************/
/* Type Dermawan = < nik: string, nama: string, telepon: string,
                     tanggal: string, uang: integer, barang: ListBarang > */
typedef struct
{
    char nik[20];
    char nama[50];
    char telepon[20];
    char tanggal[15];
    long uang;
    ListBarang barang;
} Dermawan;

/* Type adrDermawan = pointer to ElmDermawan */
typedef struct tElmDermawan *adrDermawan;

/* Type ElmDermawan = < info: Dermawan, next: adrDermawan > */
typedef struct tElmDermawan
{
    Dermawan info;
    adrDermawan next;
} ElmDermawan;

/* Type ListDermawan = < First: adrDermawan > */
typedef struct
{
    adrDermawan First;
} ListDermawan;

/************************ DEFINISI TYPE SIMPUL & TREE *****************/
/* Type Tree = pointer to Simpul */
    typedef struct tSimpul *Tree;

/* Type Simpul = < info : Dermawan, left:Tree, right: Tree> */
typedef struct tSimpul
{
    Dermawan info;
    Tree left;
    Tree right;
} Simpul;
/************************ PROTOTYPE ADT BARANG ************************/
/* Function createBarang(nama: string, jumlah: integer, satuan: string) -> Barang
   {Mengkonstruksi sebuah objek Barang dari nilai-nilai masukan} */
Barang createBarang(const char *nama, int jumlah, const char *satuan);

/* Function AlokasiBarang(B: Barang) -> adrBarang
   {Mengembalikan alamat elemen Barang B bila berhasil, NIL bila gagal} */
adrBarang AlokasiBarang(Barang B);

/* Procedure DealokasiBarang(input/output P: adrBarang)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Barang P ke sistem} */
void DealokasiBarang(adrBarang *P);

/* Procedure CreateListBarang(output LB: ListBarang)
   {I.S. sembarang}
   {F.S. Terbentuk ListBarang kosong}
   {Proses: Menginisialisasi First(LB) menjadi NIL} */
void CreateListBarang(ListBarang *LB);

/* Function IsEmptyListBarang(LB: ListBarang) -> boolean
   {Mengembalikan true bila ListBarang LB kosong} */
boolean IsEmptyListBarang(ListBarang LB);

/* Procedure PrintListBarang(input LB: ListBarang)
   {I.S. LB terdefinisi}
   {F.S. -}
   {Proses: Menampilkan semua barang pada LB ke layar, atau "-" jika kosong} */
void PrintListBarang(ListBarang LB);

/*********************** PROTOTYPE ADT DERMAWAN ***********************/
/* Function createDermawan(nik: string, nama: string, telepon: string,
                           tanggal: string, uang: integer,
                           barang: ListBarang) -> Dermawan
   {Mengkonstruksi sebuah objek Dermawan dari nilai-nilai masukan} */
Dermawan createDermawan(const char *nik, const char *nama, const char *telepon,
                        const char *tanggal, long uang, ListBarang barang);

/* Function AlokasiDermawan(D: Dermawan) -> adrDermawan
   {Mengembalikan alamat elemen Dermawan D bila berhasil, NIL bila gagal} */
adrDermawan AlokasiDermawan(Dermawan D);

/* Procedure DealokasiDermawan(input/output P: adrDermawan)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Dermawan P ke sistem} */
void DealokasiDermawan(adrDermawan *P);

/* Procedure CreateListDermawan(output L: ListDermawan)
   {I.S. sembarang}
   {F.S. Terbentuk ListDermawan kosong}
   {Proses: Menginisialisasi First(L) menjadi NIL} */
void CreateListDermawan(ListDermawan *L);

/* Function IsEmptyListDermawan(L: ListDermawan) -> boolean
   {Mengembalikan true bila ListDermawan L kosong} */
boolean IsEmptyListDermawan(ListDermawan L);

/* Procedure PrintDermawan(input D: Dermawan)
   {I.S. D terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh komponen Dermawan D ke layar} */
void PrintDermawan(Dermawan D);

/* Procedure PrintListDermawan(input L: ListDermawan)
   {I.S. L terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh elemen ListDermawan L dalam format tabel} */
void PrintListDermawan(ListDermawan L);

/*----------Prototype ADT  TREE ----------------*/
/*Function Ftree(A: Dermawan, L: Tree, R: Tree) -> Tree
    { Menghasilkan Pohon baru dengan info A, Anak kiri L, anak kanan R} */
Tree Ftree(Dermawan A, Tree L, Tree R);

/*Procedure AddDermawanUrut(input/output T: Tree, input D:Dermawan)
    {I.S. T dan D Terdefinisi}
    {F.S. T bertambah 1 daun}
    {Proses : Menambahkan D ke Posisi kiri jika D.Uang > info(T).Uang, atau 
              ke kanan jika D.Uang <= info(T).uang} */
void AddDermawanUrut(Tree *T, Dermawan D);

/* Procedure BuildTreeFromRekap(input R: ListDermawan, output T: Tree)
   {I.S. R terdefinisi, mungkin kosong; T sembarang}
   {F.S. T berisi seluruh elemen R yang tersusun terurut berdasarkan uang}
   {Proses: Menginisialisasi T kosong lalu menelusuri R dan menambahkan
            setiap elemennya ke T menggunakan AddDermawanUrut} */
void BuildTreeFromRekap(ListDermawan R, Tree *T);

/*************** PROTOTYPE HELPER REKAPITULASI ***************/
/* Function SearchBarang(LB: ListBarang, nama: string, satuan: string) -> adrBarang
   {Mencari elemen Barang pada LB dengan nama dan satuan yang sama;
    mengembalikan alamat elemen jika ditemukan, atau NIL jika tidak ditemukan} */
adrBarang SearchBarang(ListBarang LB, const char *nama, const char *satuan);

/* Procedure InsertLastBarang(input/output LB: ListBarang, input B: Barang)
   {I.S. LB terdefinisi, mungkin kosong; B terdefinisi}
   {F.S. Elemen baru berisi B ditambahkan sebagai elemen terakhir LB}
   {Proses: Mengalokasikan elemen B dan menyambungkannya di akhir list LB} */
void InsertLastBarang(ListBarang *LB, Barang B);

/* Procedure CopyListBarang(input LB1: ListBarang, output LB2: ListBarang)
   {I.S. LB1 terdefinisi, mungkin kosong; LB2 sembarang}
   {F.S. LB2 berisi salinan independen (deep copy) seluruh elemen LB1}
   {Proses: Membuat LB2 kosong lalu menyalin tiap elemen LB1 ke LB2} */
void CopyListBarang(ListBarang LB1, ListBarang *LB2);

/* Procedure MergeListBarang(input/output LBTarget: ListBarang, input LBSource: ListBarang)
   {I.S. LBTarget dan LBSource terdefinisi, mungkin kosong}
   {F.S. Semua barang pada LBSource tergabung ke LBTarget; jika nama dan satuan
         sudah ada maka jumlahnya dijumlahkan, jika belum ditambahkan di akhir}
   {Proses: Menelusuri LBSource dan menggabungkan tiap elemennya ke LBTarget} */
void MergeListBarang(ListBarang *LBTarget, ListBarang LBSource);

/* Function SearchDermawanByNIK(L: ListDermawan, nik: string) -> adrDermawan
   {Mencari elemen Dermawan pada L berdasarkan NIK;
    mengembalikan alamat elemen jika ditemukan, atau NIL jika tidak ditemukan} */
adrDermawan SearchDermawanByNIK(ListDermawan L, const char *nik);

/* Procedure InsertLastDermawan(input/output L: ListDermawan, input D: Dermawan)
   {I.S. L terdefinisi, mungkin kosong; D terdefinisi}
   {F.S. Elemen baru berisi D ditambahkan sebagai elemen terakhir L}
   {Proses: Mengalokasikan elemen D dan menyambungkannya di akhir list L} */
void InsertLastDermawan(ListDermawan *L, Dermawan D);

/*************** PROTOTYPE SOAL 2: REKAPITULASI ***************/
/* Procedure RekapDermawan(input L: ListDermawan, output R: ListDermawan)
   {I.S. L terdefinisi, mungkin kosong}
   {F.S. R berisi satu elemen per NIK unik pada L. uang = total uang semua
         donasi NIK tersebut, barang = gabungan barang semua donasinya
         (nama dan satuan sama dijumlahkan). tanggal = tanggal donasi pertama.
         L tidak berubah}
   {Proses: Menelusuri L; bila NIK belum ada di R, salin dermawan (deep copy
            barang) ke akhir R; bila sudah ada, tambahkan uang dan gabungkan barang} */
void RekapDermawan(ListDermawan L, ListDermawan *R);

#endif
