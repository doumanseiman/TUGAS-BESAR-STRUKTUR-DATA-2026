# Integrasi Tree, Manual Tracing & Audit Tipe Data (Anggota 5)

Dokumen ini memuat bagian **Anggota 5 (Tree Integration & Trace Verification Specialist)** untuk Tugas Besar Struktur Data (SIDONA):
1. Spesifikasi dan notasi algoritmik prosedur integrasi `BuildTreeFromRekap`.
2. Simulasi penelusuran manual (*dry run* / *manual tracing*) menggunakan data tabel contoh soal.
3. Audit keterkaitan antartipe data dari Soal 1, 2, hingga 3 sebagai acuan penulisan kertas folio (Anggota 6) dan integrasi `RekapDermawan` (Anggota 2).

---

## 1. Notasi Algoritmik `BuildTreeFromRekap` (Siap Salin Folio)

```text
{ Prosedur Pendukung Soal 3: Mengonstruksi Tree dari List Rekapitulasi Dermawan }
procedure BuildTreeFromRekap (input R : ListDermawan, output T : Tree)
{ I.S.: R terdefinisi, mungkin kosong; T sembarang }
{ F.S.: T berisi seluruh elemen R yang tersusun dalam pohon terurut
        (uang lebih besar di kiri, uang lebih kecil/sama di kanan) }
{ Proses: Menginisialisasi T menjadi pohon kosong, lalu melakukan traversal
          pada R dari elemen pertama s.d. terakhir dan menyisipkan setiap
          elemen ke T dengan prosedur AddDermawanUrut }

KAMUS LOKAL
    P : adrDermawan

ALGORITMA
    T ← NIL
    P ← First(R)
    while (P ≠ NIL) do
        AddDermawanUrut(T, info(P))
        P ← next(P)
```

---

## 2. Manual Tracing (*Dry Run*) dengan Data Tabel Soal

### Data Masukan Awal (`ListDermawan L`)

| No | NIK | Nama Lengkap | Telepon | Tanggal | Uang (Rp) | Barang |
| :--- | :--- | :--- | :--- | :--- | :--- | :--- |
| 1 | 337411005 | Arif Bijaksana | 081234567890 | 10-12-2025 | 1.000.000 | *(kosong)* |
| 2 | 332112003 | Budiman Luhur | 081987654321 | 12-12-2025 | 0 | 120 kg beras |
| 3 | 337411005 | Arif Bijaksana | 081234567890 | 15-12-2025 | 500.000 | *(kosong)* |

Representasi berkait `L`:
```text
First(L) ─> [P1: 337411005 | Arif | 1.000.000 | barang: NIL]
         ─> [P2: 332112003 | Budiman | 0 | barang ─> ("beras", 120, "kg") ─> NIL]
         ─> [P3: 337411005 | Arif | 500.000 | barang: NIL]
         ─> NIL
```

---

### Tahap Rekapitulasi (`RekapDermawan(L, R)`)

Dengan asumsi `RekapDermawan` memakai `InsertLastDermawan`, `SearchDermawanByNIK`, `CopyListBarang`, dan `MergeListBarang` (serta `tanggal` menyimpan tanggal donasi terakhir):

1. **Baca `P1` (Arif, NIK `337411005`):**
   - `SearchDermawanByNIK(R, "337411005")` → `NIL` (belum ada di `R`).
   - Sisipkan ke akhir `R`: `R1 = <"337411005", "Arif Bijaksana", "081234567890", "10-12-2025", 1000000, NIL>`.
2. **Baca `P2` (Budiman, NIK `332112003`):**
   - `SearchDermawanByNIK(R, "332112003")` → `NIL` (belum ada di `R`).
   - `CopyListBarang` menyalin `("beras", 120, "kg")` ke simpul barang baru.
   - Sisipkan ke akhir `R`: `R2 = <"332112003", "Budiman Luhur", "081987654321", "12-12-2025", 0, [("beras", 120, "kg")]>`.
3. **Baca `P3` (Arif, NIK `337411005`):**
   - `SearchDermawanByNIK(R, "337411005")` → ketemu di alamat `R1`.
   - Update `info(R1).uang ← 1.000.000 + 500.000 = 1.500.000`.
   - `MergeListBarang(info(R1).barang, info(P3).barang)` → tidak ada barang tambahan (`NIL`).
   - Update `info(R1).tanggal ← "15-12-2025"` *(menyesuaikan kesepakatan Anggota 2)*.

Hasil akhir `List Rekapitulasi R` (2 simpul unik):
```text
First(R) ─> [R1: 337411005 | Arif Bijaksana | 1.500.000 | barang: NIL]
         ─> [R2: 332112003 | Budiman Luhur  | 0         | barang ─> ("beras", 120, "kg")]
         ─> NIL
```

---

### Tahap Konstruksi Pohon (`BuildTreeFromRekap(R, T)`)

| Langkah | Nilai `P` | Pemanggilan | Cek Kondisi di `AddDermawanUrut` | Hasil Perubahan pada `T` |
| :--- | :--- | :--- | :--- | :--- |
| **Inisialisasi** | `First(R)` (`R1`) | — | `T ← NIL` | Pohon kosong (`T = NIL`). |
| **Iterasi 1** | `R1` (Arif, Rp 1.500.000) | `AddDermawanUrut(T, info(R1))` | `T = NIL` → **Basis** terpenuhi. | `T ← Ftree(Arif, NIL, NIL)`. Arif menjadi **Root**. |
| **Iterasi 2** | `R2` (Budiman, Rp 0) | `AddDermawanUrut(T, info(R2))` | `T ≠ NIL`. Cek `D.uang > info(T).uang` → `0 > 1.500.000` (**false**). Masuk cabang `else` → rekursi ke `right(T)`. | Panggil `AddDermawanUrut(right(T), Budiman)`. |
| **Rekursi 2.1** | `R2` (Budiman, Rp 0) | `AddDermawanUrut(right(T), Budiman)` | `right(T) = NIL` → **Basis** terpenuhi. | `right(T) ← Ftree(Budiman, NIL, NIL)`. Budiman menjadi **anak kanan** Arif. |
| **Terminasi** | `next(R2)` (`NIL`) | — | Kondisi loop `P ≠ NIL` bernilai **false**. | Loop berhenti, pohon selesai dibentuk. |

### Diagram Pohon BST Akhir

```text
          [ Root ]
   NIK   : 337411005
   Nama  : Arif Bijaksana
   Uang  : Rp 1.500.000
   Barang: -
        /          \
      NIL       [ Right Child ]
                NIK   : 332112003
                Nama  : Budiman Luhur
                Uang  : Rp 0
                Barang: 120 kg beras
                   /        \
                 NIL        NIL
```

**Verifikasi Traversal In-Order (`left → root → right`):**
1. Kiri Root (`NIL`) → tidak ada.
2. Root → **Arif Bijaksana (Rp 1.500.000)**.
3. Kanan Root → **Budiman Luhur (Rp 0, 120 kg beras)**.

Hasil cetak terurut menurun dari donasi uang terbesar ke terkecil → **Terverifikasi benar.**

---

### Verifikasi *Edge Case* Tambahan

1. **Jika `R` kosong (`First(R) = NIL`):** Loop `while (P ≠ NIL)` tidak berjalan, menghasilkan `T = NIL` (aman, tidak *null dereference*).
2. **Jika ada donatur ke-3 dengan uang lebih besar (misal Citra, Rp 2.000.000):** `2.000.000 > 1.500.000` (**true**) → masuk `left(Root)`. In-Order menjadi: `Citra (2.000.000) → Arif (1.500.000) → Budiman (0)`.
3. **Jika ada donatur dengan uang sama (`D.uang = info(T).uang`, misal Rp 0 hanya barang):** Kondisi `D.uang > info(T).uang` bernilai **false** → masuk cabang `else` (`right(T)`), sehingga tetap menambah 1 daun baru sesuai `F.S.` tanpa menimpa data yang sudah ada.

---

## 3. Audit Keterkaitan Antartipe Data & Catatan QC Tim

### Matriks Kesesuaian Tipe & Macro (Soal 1 → 2 → 3)
- **`Barang` & `ListBarang` (`SIDONA.h`):** Komponen `nama`, `jumlah`, `satuan` serta macro `First`, `info`, `next` konsisten dipakai pada `createBarang`, `CopyListBarang`, `SearchBarang`, `InsertLastBarang`, dan `MergeListBarang`.
- **`Dermawan` & `ListDermawan` (`SIDONA.h`):** Komponen `nik`, `nama`, `telepon`, `tanggal`, `uang`, `barang` konsisten dipakai pada `createDermawan`, `SearchDermawanByNIK`, `InsertLastDermawan`, hingga `BuildTreeFromRekap`.
- **`Simpul` & `Tree` (`SIDONA.h`):** Komponen `info : Dermawan`, `left : Tree`, `right : Tree` beserta macro `info(P)`, `left(P)`, `right(P)` terhubung langsung ke `Ftree` dan `AddDermawanUrut`.

### Daftar Catatan untuk Anggota 2 & Anggota 6
1. **Untuk Anggota 2 (`RekapDermawan`):**
   - Seluruh fungsi bantu sudah tersedia di `SIDONA.h` (`SearchDermawanByNIK`, `InsertLastDermawan`, `CopyListBarang`, `MergeListBarang`).
   - Pastikan menyepakati nilai `tanggal` hasil rekap (misal `"-"` atau tanggal donasi terakhir) dan gunakan `InsertLastDermawan` agar urutan simpul `R` sesuai urutan kemunculan di `L`.
   - Setelah `RekapDermawan` selesai di-merge, ganti blok simulasi `RSim` di `main.c` dengan pemanggilan `RekapDermawan(L, &RSim)`.
2. **Untuk Anggota 6 (QC Penulisan Folio):**
   - Seragamkan penulisan nama field di pseudocode kertas folio (misal konsisten huruf kecil `uang`, `nik`, `barang` atau konsisten kapital `Uang`, `NIK`, `Barang`).
   - Di kode C, `Ftree` menyalin `Dermawan` secara *shallow copy* pada field `barang` (`ListBarang`); pastikan saat pembersihan memori di program utama, `Tree` didealokasi lebih dulu dan `ListBarang` milik `R` baru didealokasi setelah `Tree` tidak digunakan lagi.