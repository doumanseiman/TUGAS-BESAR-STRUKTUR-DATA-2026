// test saja

#include "SIDONA.h"

void PrintInOrder(Tree T) // Ini buat nampilin BST nya, biar kita tau isinya, ga cuman asal jalan aja
{
    if (T != NIL)
    {
        PrintInOrder(left(T));
        PrintDermawan(info(T));
        PrintInOrder(right(T));
    }
}

void DealokasiTree(Tree *T)
{
    if (*T != NIL)
    {
        DealokasiTree(&left(*T));
        DealokasiTree(&right(*T));
        free(*T);
        *T = NIL;
    }
}

int main(void)
{
    // kamus lokal
    ListDermawan L;
    ListBarang LB1, LB2, LB3, LB4;
    ListBarang LBCopy, LBTambah;
    Dermawan D1, D2, D3, D4;
    adrDermawan P1, P2, P3, foundD;
    adrBarang B1, B2;
    Tree T;

    /* Variabel uji Anggota 5 (Integrasi Rekap -> BST & Tracing Data Soal) */    
    ListDermawan RSim;
    ListBarang LBArifRekap, LBBudimanRekap;
    Tree TRekap;
    adrDermawan PR;
    adrBarang PB;

    // algoritma
    CreateListDermawan(&L);
    printf("List awal kosong? %s\n\n", IsEmptyListDermawan(L) ? "true" : "false");

    /* Data 1: Arif Bijaksana (uang saja) */
    CreateListBarang(&LB1);
    D1 = createDermawan("337411005", "Arif Bijaksana", "081234567890",
                        "10-12-2025", 1000000, LB1);
    P1 = AlokasiDermawan(D1);

    /* Data 2: Budiman Luhur (barang: 120 kg beras + contoh barang kedua) */
    CreateListBarang(&LB2);
    B1 = AlokasiBarang(createBarang("beras", 120, "kg"));
    B2 = AlokasiBarang(createBarang("mie instan", 10, "dus"));
    First(LB2) = B1;
    next(B1) = B2;
    D2 = createDermawan("332112003", "Budiman Luhur", "081987654321",
                        "12-12-2025", 0, LB2);
    P2 = AlokasiDermawan(D2);

    /* Data 3: Arif Bijaksana (donasi kedua) */
    CreateListBarang(&LB3);
    D3 = createDermawan("337411005", "Arif Bijaksana", "081234567890",
                        "15-12-2025", 500000, LB3);
    P3 = AlokasiDermawan(D3);

    /* Rangkai simpul secara manual untuk uji struktur berkait */
    First(L) = P1;
    next(P1) = P2;
    next(P2) = P3;

    printf("=== DATA DONASI SENARAI DERMAWAN (SIDONA) ===\n");
    PrintListDermawan(L);

    /* ================= UJI BAGIAN ANGGOTA 3 (HELPER) ================= */
    printf("\n=== UJI HELPER ANGGOTA 3 ===\n");

    /* Uji SearchDermawanByNIK */
    foundD = SearchDermawanByNIK(L, "332112003");
    printf("Cari NIK 332112003: %s\n", (foundD != NIL) ? info(foundD).nama : "Tidak ketemu");

    /* Uji CopyListBarang + InsertLastBarang + MergeListBarang */
    CopyListBarang(LB2, &LBCopy);
    CreateListBarang(&LBTambah);
    InsertLastBarang(&LBTambah, createBarang("beras", 30, "kg"));
    InsertLastBarang(&LBTambah, createBarang("air mineral", 5, "dus"));
    MergeListBarang(&LBCopy, LBTambah);

    printf("Barang LB2 asli   : ");
    PrintListBarang(LB2);
    printf("\n");
    printf("Barang LBCopy+Mrg : ");
    PrintListBarang(LBCopy);
    printf("\n");

    /* Uji InsertLastDermawan */
    CreateListBarang(&LB4);
    D4 = createDermawan("337411099", "Citra Derma", "081111222333",
                        "16-12-2025", 2000000, LB4);
    InsertLastDermawan(&L, D4);
    printf("\n=== LIST DERMAWAN SETELAH InsertLastDermawan (D4) ===\n");
    PrintListDermawan(L);

    /* ================= UJI BAGIAN ANGGOTA 4 (BST) ================= */
    T = NIL;
    AddDermawanUrut(&T, D1); /* 1.000.000 Root */
    AddDermawanUrut(&T, D2); /* 0 Kanan Root */
    AddDermawanUrut(&T, D3); /* 500.000  Kanan Root dan Kiri dari 0 */
    AddDermawanUrut(&T, D4); /* 2.000.000 Kiri Root */

    printf("\n=== UJI BST DERMAWAN (IN-ORDER: UANG TERBESAR -> TERKECIL) ===\n");
    PrintInOrder(T);

    /* ================= UJI BAGIAN ANGGOTA 5 (INTEGRASI & TRACING) ================= */
    /* Simulasi List Rekapitulasi (RSim) sesuai 3 data tabel contoh soal:
       - Arif Bijaksana : 1.000.000 + 500.000 = 1.500.000 (barang kosong)
       - Budiman Luhur  : 0 (120 kg beras)
       TODO (setelah Anggota 2 merge): ganti simulasi RSim dengan RekapDermawan(L, &RSim); */
    CreateListDermawan(&RSim);

    CreateListBarang(&LBArifRekap);
    InsertLastDermawan(&RSim,
        createDermawan("337411005", "Arif Bijaksana", "081234567890",
                       "15-12-2025", 1500000, LBArifRekap));

    CreateListBarang(&LBBudimanRekap);
    InsertLastBarang(&LBBudimanRekap, createBarang("beras", 120, "kg"));
    InsertLastDermawan(&RSim,
        createDermawan("332112003", "Budiman Luhur", "081987654321",
                       "12-12-2025", 0, LBBudimanRekap));

    printf("\n=== UJI ANGGOTA 5: SIMULASI LIST REKAPITULASI (RSim) ===\n");
    PrintListDermawan(RSim);

    BuildTreeFromRekap(RSim, &TRekap);
    printf("\n=== UJI ANGGOTA 5: HASIL BuildTreeFromRekap (IN-ORDER) ===\n");
    PrintInOrder(TRekap);

    /* Bersihkan memori milik uji Anggota 5 */
    DealokasiTree(&TRekap);
    while (!IsEmptyListDermawan(RSim))
    {
        PR = First(RSim);
        First(RSim) = next(PR);
        while (!IsEmptyListBarang(info(PR).barang))
        {
            PB = First(info(PR).barang);
            First(info(PR).barang) = next(PB);
            DealokasiBarang(&PB);
        }
        DealokasiDermawan(&PR);
    }

    /* Bersihkan memori di paling akhir */
    DealokasiTree(&T);
    DealokasiBarang(&B1);
    DealokasiBarang(&B2);
    DealokasiDermawan(&P1);
    DealokasiDermawan(&P2);
    DealokasiDermawan(&P3);

    return 0;
}