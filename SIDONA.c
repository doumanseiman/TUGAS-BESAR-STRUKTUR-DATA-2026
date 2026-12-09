/* File : SIDONA.c */
/* Deskripsi : realisasi body ADT SIDONA (Sistem Donasi Bencana) */
/*             dengan representasi fisik berkait*/
/* Tanggal : 2026-12-01 */

#include "SIDONA.h"
#include <string.h>

/************************ REALISASI ADT BARANG ************************/
/* Function createBarang(nama: string, jumlah: integer, satuan: string) -> Barang
   {Mengkonstruksi sebuah objek Barang dari nilai-nilai masukan} */
Barang createBarang(const char *nama, int jumlah, const char *satuan)
{
    // kamus lokal
    Barang B;
    // algoritma
    strcpy(B.nama, nama);
    B.jumlah = jumlah;
    strcpy(B.satuan, satuan);
    return B;
}

/* Function AlokasiBarang(B: Barang) -> adrBarang
   {Mengembalikan alamat elemen Barang B bila berhasil, NIL bila gagal} */
adrBarang AlokasiBarang(Barang B)
{
    // kamus lokal
    adrBarang P;
    // algoritma
    P = (adrBarang)malloc(sizeof(ElmBarang));
    if (P != NIL)
    {
        info(P) = B;
        next(P) = NIL;
    }
    return P;
}

/* Procedure DealokasiBarang(input/output P: adrBarang)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Barang P ke sistem} */
void DealokasiBarang(adrBarang *P)
{
    // kamus lokal

    // algoritma
    if (*P != NIL)
    {
        free(*P);
        *P = NIL;
    }
}

/* Procedure CreateListBarang(output LB: ListBarang)
   {I.S. sembarang}
   {F.S. Terbentuk ListBarang kosong}
   {Proses: Menginisialisasi First(LB) menjadi NIL} */
void CreateListBarang(ListBarang *LB)
{
    // kamus lokal

    // algoritma
    First(*LB) = NIL;
}

/* Function IsEmptyListBarang(LB: ListBarang) -> boolean
   {Mengembalikan true bila ListBarang LB kosong} */
boolean IsEmptyListBarang(ListBarang LB)
{
    // kamus lokal

    // algoritma
    return First(LB) == NIL;
}

/* Procedure PrintListBarang(input LB: ListBarang)
   {I.S. LB terdefinisi}
   {F.S. -}
   {Proses: Menampilkan semua barang pada LB ke layar, atau "-" jika kosong} */
void PrintListBarang(ListBarang LB)
{
    // kamus lokal
    adrBarang P;
    // algoritma
    if (IsEmptyListBarang(LB))
    {
        printf("-");
    }
    else
    {
        P = First(LB);
        while (P != NIL)
        {
            printf("%d %s %s", info(P).jumlah, info(P).satuan, info(P).nama);
            if (next(P) != NIL)
            {
                printf(", ");
            }
            P = next(P);
        }
    }
}

/*********************** REALISASI ADT DERMAWAN ***********************/
/* Function createDermawan(nik: string, nama: string, telepon: string,
                           tanggal: string, uang: integer,
                           barang: ListBarang) -> Dermawan
   {Mengkonstruksi sebuah objek Dermawan dari nilai-nilai masukan} */
Dermawan createDermawan(const char *nik, const char *nama, const char *telepon,
                        const char *tanggal, long uang, ListBarang barang)
{
    // kamus lokal
    Dermawan D;
    // algoritma
    strcpy(D.nik, nik);
    strcpy(D.nama, nama);
    strcpy(D.telepon, telepon);
    strcpy(D.tanggal, tanggal);
    D.uang = uang;
    D.barang = barang;
    return D;
}

/* Function AlokasiDermawan(D: Dermawan) -> adrDermawan
   {Mengembalikan alamat elemen Dermawan D bila berhasil, NIL bila gagal} */
adrDermawan AlokasiDermawan(Dermawan D)
{
    // kamus lokal
    adrDermawan P;
    // algoritma
    P = (adrDermawan)malloc(sizeof(ElmDermawan));
    if (P != NIL)
    {
        info(P) = D;
        next(P) = NIL;
    }
    return P;
}

/* Procedure DealokasiDermawan(input/output P: adrDermawan)
   {I.S. P terdefinisi}
   {F.S. P didealokasi dan dikembalikan ke NIL}
   {Proses: Mengembalikan memori elemen Dermawan P ke sistem} */
void DealokasiDermawan(adrDermawan *P)
{
    // kamus lokal

    // algoritma
    if (*P != NIL)
    {
        free(*P);
        *P = NIL;
    }
}

/* Procedure CreateListDermawan(output L: ListDermawan)
   {I.S. sembarang}
   {F.S. Terbentuk ListDermawan kosong}
   {Proses: Menginisialisasi First(L) menjadi NIL} */
void CreateListDermawan(ListDermawan *L)
{
    // kamus lokal

    // algoritma
    First(*L) = NIL;
}

/* Function IsEmptyListDermawan(L: ListDermawan) -> boolean
   {Mengembalikan true bila ListDermawan L kosong} */
boolean IsEmptyListDermawan(ListDermawan L)
{
    // kamus lokal

    // algoritma
    return First(L) == NIL;
}

/* Procedure PrintDermawan(input D: Dermawan)
   {I.S. D terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh komponen Dermawan D ke layar} */
void PrintDermawan(Dermawan D)
{
    // kamus lokal

    // algoritma
    printf("%-12s | %-16s | %-13s | %-10s | %10ld | ",
           D.nik, D.nama, D.telepon, D.tanggal, D.uang);
    PrintListBarang(D.barang);
    printf("\n");
}

/* Procedure PrintListDermawan(input L: ListDermawan)
   {I.S. L terdefinisi}
   {F.S. -}
   {Proses: Menampilkan seluruh elemen ListDermawan L dalam format tabel} */
void PrintListDermawan(ListDermawan L)
{
    // kamus lokal
    adrDermawan P;
    int no;
    // algoritma
    if (IsEmptyListDermawan(L))
    {
        printf("List Dermawan kosong.\n");
    }
    else
    {
        printf("%-3s | %-12s | %-16s | %-13s | %-10s | %10s | %s\n",
               "No", "NIK", "Nama Lengkap", "Telepon", "Tanggal", "Uang (Rp)", "Barang");
        printf("----+--------------+------------------+---------------+------------+------------+---------------------\n");
        P = First(L);
        no = 1;
        while (P != NIL)
        {
            printf("%-3d | ", no);
            PrintDermawan(info(P));
            P = next(P);
            no++;
        }
    }
}

/*********************** REALISASI ADT TREE ***********************/
/* Function Ftree(A: Dermawan, L: Tree, R: Tree) -> Tree
   {Menghasilkan pohon baru dengan info A, anak kiri L, anak kanan R} */
Tree Ftree(Dermawan A, Tree L, Tree R)
{
    // kamus lokal
    Tree P;
    // algoritma
    P = (Tree)malloc(sizeof(Simpul));
    if (P != NIL)
    {
        info(P) = A;
        left(P) = L;
        right(P) = R;
    }
    return P;
}

/* Procedure AddDermawanUrut(input/output T: Tree, input D: Dermawan)
   {I.S. T dan D terdefinisi}
   {F.S. T bertambah 1 daun}
   {Proses: Menambahkan D ke posisi kiri jika D.uang > info(T).uang,
            atau ke kanan jika D.uang <= info(T).uang} */
void AddDermawanUrut(Tree *T, Dermawan D)
{
    // kamus lokal

    // algoritma
    if (*T == NIL)
    {
        *T = Ftree(D, NIL, NIL);
    }
    else
    {
        if (D.uang > info(*T).uang)
        {
            AddDermawanUrut(&left(*T), D);
        }
        else
        {
            AddDermawanUrut(&right(*T), D);
        }
    }
}

/* Procedure BuildTreeFromRekap(input R: ListDermawan, output T: Tree)
   {I.S. R terdefinisi, mungkin kosong; T sembarang}
   {F.S. T berisi seluruh elemen R yang tersusun terurut berdasarkan uang}
   {Proses: Menginisialisasi T kosong lalu menelusuri R dan menambahkan
            setiap elemennya ke T menggunakan AddDermawanUrut} */
void BuildTreeFromRekap(ListDermawan R, Tree *T)
{
    // kamus lokal
    adrDermawan P;
    // algoritma
    *T = NIL;
    P = First(R);
    while (P != NIL)
    {
        AddDermawanUrut(T, info(P));
        P = next(P);
    }
}

/*************** REALISASI HELPER REKAPITULASI ***************/
/* Function SearchBarang(LB: ListBarang, nama: string, satuan: string) -> adrBarang
   {Mencari elemen Barang pada LB dengan nama dan satuan yang sama;
    mengembalikan alamat elemen jika ditemukan, atau NIL jika tidak ditemukan} */
adrBarang SearchBarang(ListBarang LB, const char *nama, const char *satuan)
{
    // kamus lokal
    adrBarang P;
    boolean found;
    // algoritma
    P = First(LB);
    found = false;
    while (P != NIL && !found)
    {
        if (strcmp(info(P).nama, nama) == 0 && strcmp(info(P).satuan, satuan) == 0)
        {
            found = true;
        }
        else
        {
            P = next(P);
        }
    }
    return P;
}

/* Procedure InsertLastBarang(input/output LB: ListBarang, input B: Barang)
   {I.S. LB terdefinisi, mungkin kosong; B terdefinisi}
   {F.S. Elemen baru berisi B ditambahkan sebagai elemen terakhir LB}
   {Proses: Mengalokasikan elemen B dan menyambungkannya di akhir list LB} */
void InsertLastBarang(ListBarang *LB, Barang B)
{
    // kamus lokal
    adrBarang P, Last;
    // algoritma
    P = AlokasiBarang(B);
    if (P != NIL)
    {
        if (IsEmptyListBarang(*LB))
        {
            First(*LB) = P;
        }
        else
        {
            Last = First(*LB);
            while (next(Last) != NIL)
            {
                Last = next(Last);
            }
            next(Last) = P;
        }
    }
}

/* Procedure CopyListBarang(input LB1: ListBarang, output LB2: ListBarang)
   {I.S. LB1 terdefinisi, mungkin kosong; LB2 sembarang}
   {F.S. LB2 berisi salinan independen (deep copy) seluruh elemen LB1}
   {Proses: Membuat LB2 kosong lalu menyalin tiap elemen LB1 ke LB2} */
void CopyListBarang(ListBarang LB1, ListBarang *LB2)
{
    // kamus lokal
    adrBarang P;
    // algoritma
    CreateListBarang(LB2);
    P = First(LB1);
    while (P != NIL)
    {
        InsertLastBarang(LB2, info(P));
        P = next(P);
    }
}

/* Procedure MergeListBarang(input/output LBTarget: ListBarang, input LBSource: ListBarang)
   {I.S. LBTarget dan LBSource terdefinisi, mungkin kosong}
   {F.S. Semua barang pada LBSource tergabung ke LBTarget; jika nama dan satuan
         sudah ada maka jumlahnya dijumlahkan, jika belum ditambahkan di akhir}
   {Proses: Menelusuri LBSource dan menggabungkan tiap elemennya ke LBTarget} */
void MergeListBarang(ListBarang *LBTarget, ListBarang LBSource)
{
    // kamus lokal
    adrBarang P, Q;
    // algoritma
    P = First(LBSource);
    while (P != NIL)
    {
        Q = SearchBarang(*LBTarget, info(P).nama, info(P).satuan);
        if (Q != NIL)
        {
            info(Q).jumlah = info(Q).jumlah + info(P).jumlah;
        }
        else
        {
            InsertLastBarang(LBTarget, info(P));
        }
        P = next(P);
    }
}

/* Function SearchDermawanByNIK(L: ListDermawan, nik: string) -> adrDermawan
   {Mencari elemen Dermawan pada L berdasarkan NIK;
    mengembalikan alamat elemen jika ditemukan, atau NIL jika tidak ditemukan} */
adrDermawan SearchDermawanByNIK(ListDermawan L, const char *nik)
{
    // kamus lokal
    adrDermawan P;
    boolean found;
    // algoritma
    P = First(L);
    found = false;
    while (P != NIL && !found)
    {
        if (strcmp(info(P).nik, nik) == 0)
        {
            found = true;
        }
        else
        {
            P = next(P);
        }
    }
    return P;
}

/* Procedure InsertLastDermawan(input/output L: ListDermawan, input D: Dermawan)
   {I.S. L terdefinisi, mungkin kosong; D terdefinisi}
   {F.S. Elemen baru berisi D ditambahkan sebagai elemen terakhir L}
   {Proses: Mengalokasikan elemen D dan menyambungkannya di akhir list L} */
void InsertLastDermawan(ListDermawan *L, Dermawan D)
{
    // kamus lokal
    adrDermawan P, Last;
    // algoritma
    P = AlokasiDermawan(D);
    if (P != NIL)
    {
        if (IsEmptyListDermawan(*L))
        {
            First(*L) = P;
        }
        else
        {
            Last = First(*L);
            while (next(Last) != NIL)
            {
                Last = next(Last);
            }
            next(Last) = P;
        }
    }
}

/*************** REALISASI SOAL 2: REKAPITULASI ***************/
/* Procedure RekapDermawan(input L: ListDermawan, output R: ListDermawan)
   {I.S. L terdefinisi, mungkin kosong}
   {F.S. R berisi satu elemen per NIK unik pada L; uang dan barang adalah total
         seluruh donasi NIK tersebut; L tidak berubah} */
void RekapDermawan(ListDermawan L, ListDermawan *R)
{
    // kamus lokal
    adrDermawan P, Q;
    Dermawan D;
    // algoritma
    CreateListDermawan(R);
    P = First(L);
    while (P != NIL)
    {
        Q = SearchDermawanByNIK(*R, info(P).nik);
        if (Q != NIL)
        {
            /* NIK sudah ada di R: akumulasi */
            info(Q).uang = info(Q).uang + info(P).uang;
            MergeListBarang(&info(Q).barang, info(P).barang);
        }
        else
        {
            /* NIK baru: salin dermawan; barang di-deep copy agar R tidak berbagi simpul dengan L */
            D = info(P);
            CopyListBarang(info(P).barang, &D.barang);
            InsertLastDermawan(R, D);
        }
        P = next(P);
    }
}
