/* =========================================================================
   PERTEMUAN 1: Pengenalan Lingkungan Pemrograman & Struktur Program C
   (Header file, struktur fungsi utama main, dan komentar)
   ========================================================================= */
#include <stdio.h>
#include <string.h> // Untuk manipulasi string (Pertemuan 12)

#define MAX_MHS 20
#define JML_MATKUL 3

/* =========================================================================
   PERTEMUAN 14: Representasi Data dengan struct, typedef, & Array of Struct
   ========================================================================= */
typedef struct
{
    int nim;
    char nama[50];   // String (Pertemuan 12)
    char grade;      // Karakter (Pertemuan 12)
    char status[25]; // String (Pertemuan 12)
    float rataRata;
} Mahasiswa;

// Deklarasi Fungsi (Pertemuan 9)
void tukarData(Mahasiswa *a, Mahasiswa *b);
void tukarBarisMatriks(float matriks[][JML_MATKUL], int baris1, int baris2);
void beriBonusNilai(float *nilai, float bonus);
float hitungTotalRataRekursif(Mahasiswa data[], int n);
void sequentialSearchNama(Mahasiswa data[], int n, char target[]);
void bubbleSortNIM(Mahasiswa data[], float matriks[][JML_MATKUL], int n);
void selectionSortNilai(Mahasiswa data[], float matriks[][JML_MATKUL], int n);
int binarySearchNIM(Mahasiswa data[], int n, int targetNim);

int main()
{
    /* =====================================================================
       PERTEMUAN 2, 10, 11, 14: Variabel, Tipe Data, Array 1D, Array 2D,
       dan Array of Structures
       ===================================================================== */
    Mahasiswa daftarMhs[MAX_MHS]; // Array of Structures (P.14)
    const char *namaMatkul[JML_MATKUL] = {
        "Pengantar Teknologi Informasi",
        "Dasar Pemrograman",
        "Basis Data"};                       // Array String (P.12)
    int sksMatkul[JML_MATKUL] = {2, 4, 3};   // Array 1 Dimensi (P.10)
    float matriksNilai[MAX_MHS][JML_MATKUL]; // Array 2 Dimensi (P.11)

    int jumlah = 0;
    int pilihan;

    /* =====================================================================
       PERTEMUAN 5: Perulangan (do-while untuk menu utama)
       ===================================================================== */
    do
    {
        printf("\n=== SISTEM NILAI MAHASISWA ===\n");
        printf("1. Tambah Data Mahasiswa\n");
        printf("2. Tampilkan Semua Data & Matriks Nilai\n");
        printf("3. Cari Mahasiswa (Sequential Search - Nama)\n");
        printf("4. Urutkan & Cari NIM (Bubble Sort + Binary Search)\n");
        printf("5. Ranking Nilai Tertinggi (Selection Sort)\n");
        printf("6. Tambah Bonus Nilai (Demo Pointer)\n");
        printf("7. Hitung Rata-Rata Kelas (Demo Rekursi)\n");
        printf("0. Keluar\n");
        printf("Pilih menu: ");
        scanf("%d", &pilihan);

        /* =================================================================
           PERTEMUAN 4: Percabangan (switch, if, if-else, else-if, Nested if)
           ================================================================= */
        switch (pilihan)
        {
        case 1:
        {
            if (jumlah >= MAX_MHS)
            {
                printf("Kapasitas data penuh!\n");
                break;
            }

            printf("\n--- Input Mahasiswa ke-%d ---\n", jumlah + 1);
            printf("Masukkan NIM  : ");
            scanf("%d", &daftarMhs[jumlah].nim);

            printf("Masukkan Nama : ");
            scanf(" %[^\n]", daftarMhs[jumlah].nama);

            // Cek panjang string menggunakan strlen (Pertemuan 12)
            if (strlen(daftarMhs[jumlah].nama) == 0)
            {
                strcpy(daftarMhs[jumlah].nama, "Tanpa Nama");
            }

            int totalBulat = 0;
            // Perulangan for (Pertemuan 5)
            for (int j = 0; j < JML_MATKUL; j++)
            {
                int nilaiInput;
                printf("Nilai %s (%d SKS): ", namaMatkul[j], sksMatkul[j]);
                scanf("%d", &nilaiInput);

                matriksNilai[jumlah][j] = (float)nilaiInput; // Simpan ke Array 2D
                totalBulat += nilaiInput;                    // Operator penjumlahan (Pertemuan 3)
            }

            /* PERTEMUAN 3: Operator, Ekspresi, & Konversi Tipe Data (Casting) */
            float rata = (float)totalBulat / JML_MATKUL;
            daftarMhs[jumlah].rataRata = rata;

            /* PERTEMUAN 4: if - else if - else */
            if (rata >= 85)
            {
                daftarMhs[jumlah].grade = 'A';
            }
            else if (rata >= 70)
            {
                daftarMhs[jumlah].grade = 'B';
            }
            else if (rata >= 60)
            {
                daftarMhs[jumlah].grade = 'C';
            }
            else
            {
                daftarMhs[jumlah].grade = 'D';
            }

            /* PERTEMUAN 4: Nested if (if bersarang) */
            if (rata >= 60)
            {
                if (rata >= 85)
                {
                    strcpy(daftarMhs[jumlah].status, "Lulus (Cumlaude)");
                }
                else
                {
                    strcpy(daftarMhs[jumlah].status, "Lulus");
                }
            }
            else
            {
                strcpy(daftarMhs[jumlah].status, "Tidak Lulus");
            }

            jumlah++;
            printf("Data berhasil disimpan!\n");
            break;
        }

        case 2:
        {
            if (jumlah == 0)
            {
                printf("Belum ada data.\n");
                break;
            }

            printf("\n--- Daftar Mahasiswa ---\n");
            for (int i = 0; i < jumlah; i++)
            {
                printf("%d. NIM: %d | Nama: %s | Rata-rata: %.2f | Grade: %c | %s\n",
                       i + 1, daftarMhs[i].nim, daftarMhs[i].nama,
                       daftarMhs[i].rataRata, daftarMhs[i].grade, daftarMhs[i].status);
            }

            /* PERTEMUAN 7: Perulangan Bersarang (Nested Loop) untuk Array 2D */
            printf("\n--- Matriks Nilai (Array 2D) ---\n");
            printf("NIM\\MK\t\t");
            for (int j = 0; j < JML_MATKUL; j++)
            {
                printf("[%s]\t", namaMatkul[j]);
            }
            printf("\n");

            for (int i = 0; i < jumlah; i++)
            {
                printf("%d\t\t", daftarMhs[i].nim);
                for (int j = 0; j < JML_MATKUL; j++)
                {
                    printf("%.0f\t\t\t", matriksNilai[i][j]);
                }
                printf("\n");
            }
            break;
        }

        case 3:
        {
            char cariNama[50];
            printf("Masukkan nama yang dicari: ");
            scanf(" %[^\n]", cariNama);
            sequentialSearchNama(daftarMhs, jumlah, cariNama);
            break;
        }

        case 4:
        {
            if (jumlah == 0)
            {
                printf("Belum ada data.\n");
                break;
            }
            int cariNim;
            printf("Mengurutkan NIM dengan Bubble Sort terlebih dahulu...\n");
            bubbleSortNIM(daftarMhs, matriksNilai, jumlah);

            printf("Masukkan NIM yang dicari (Binary Search): ");
            scanf("%d", &cariNim);
            int hasil = binarySearchNIM(daftarMhs, jumlah, cariNim);

            if (hasil != -1)
            {
                printf("Ditemukan! Nama: %s, Rata-rata: %.2f\n",
                       daftarMhs[hasil].nama, daftarMhs[hasil].rataRata);
            }
            else
            {
                printf("NIM %d tidak ditemukan.\n", cariNim);
            }
            break;
        }

        case 5:
        {
            if (jumlah == 0)
            {
                printf("Belum ada data.\n");
                break;
            }
            selectionSortNilai(daftarMhs, matriksNilai, jumlah);
            printf("Data & matriks nilai berhasil diurutkan dari nilai tertinggi (Selection Sort)!\n");
            break;
        }

        case 6:
        {
            if (jumlah == 0)
            {
                printf("Belum ada data.\n");
                break;
            }
            int idx;
            float bonus;
            printf("Pilih nomor urut mahasiswa (1 - %d): ", jumlah);
            scanf("%d", &idx);
            if (idx >= 1 && idx <= jumlah)
            {
                printf("Masukkan poin bonus: ");
                scanf("%f", &bonus);
                // Mengirim alamat memori (&) ke fungsi (Pertemuan 13)
                beriBonusNilai(&daftarMhs[idx - 1].rataRata, bonus);
            }
            else
            {
                printf("Nomor tidak valid.\n");
            }
            break;
        }

        case 7:
        {
            if (jumlah == 0)
            {
                printf("Belum ada data.\n");
            }
            else
            {
                float totalSemua = hitungTotalRataRekursif(daftarMhs, jumlah);
                printf("Total akumulasi nilai: %.2f\n", totalSemua);
                printf("Rata-rata seluruh kelas: %.2f\n", totalSemua / jumlah);
            }
            break;
        }

        case 0:
            printf("Program selesai.\n");
            break;

        default:
            printf("Pilihan tidak valid.\n");
        }
    } while (pilihan != 0);

    return 0;
}

/* =========================================================================
   PERTEMUAN 13: Pointer Dasar, Alamat Memori (&), Dereference (*),
   dan Parameter Berdasarkan Alamat (Pass by Reference)
   ========================================================================= */
void tukarData(Mahasiswa *a, Mahasiswa *b)
{
    Mahasiswa temp = *a;
    *a = *b;
    *b = temp;
}

// Fungsi tambahan untuk menjaga sinkronisasi baris Array 2D saat sorting
void tukarBarisMatriks(float matriks[][JML_MATKUL], int baris1, int baris2)
{
    for (int j = 0; j < JML_MATKUL; j++)
    {
        float temp = matriks[baris1][j];
        matriks[baris1][j] = matriks[baris2][j];
        matriks[baris2][j] = temp;
    }
}

void beriBonusNilai(float *nilai, float bonus)
{
    printf("Alamat memori variabel nilai : %p\n", (void *)nilai);
    *nilai += bonus; // Dereference untuk mengubah isi nilai secara langsung
    if (*nilai > 100)
        *nilai = 100;
    printf("Nilai baru setelah bonus     : %.2f\n", *nilai);
}

/* =========================================================================
   PERTEMUAN 9: Fungsi dan Rekursi
   ========================================================================= */
float hitungTotalRataRekursif(Mahasiswa data[], int n)
{
    if (n <= 0)
    {
        return 0; // Base case (titik berhenti rekursi)
    }
    return data[n - 1].rataRata + hitungTotalRataRekursif(data, n - 1);
}

/* =========================================================================
   PERTEMUAN 15: Searching & Sorting
   (Sequential Search, Bubble Sort, Selection Sort, Binary Search)
   ========================================================================= */

// 1. Sequential Search
void sequentialSearchNama(Mahasiswa data[], int n, char target[])
{
    int ketemu = 0;
    for (int i = 0; i < n; i++)
    {
        if (strcmp(data[i].nama, target) == 0)
        { // Bandingkan string (P.12)
            printf("Ditemukan di indeks [%d]: NIM %d | Nilai %.2f (%c)\n",
                   i, data[i].nim, data[i].rataRata, data[i].grade);
            ketemu = 1;
        }
    }
    if (!ketemu)
    {
        printf("Mahasiswa bernama '%s' tidak ditemukan.\n", target);
    }
}

// 2. Bubble Sort (Ascending berdasarkan NIM + Sinkronisasi Matriks)
void bubbleSortNIM(Mahasiswa data[], float matriks[][JML_MATKUL], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (data[j].nim > data[j + 1].nim)
            {
                tukarData(&data[j], &data[j + 1]);
                tukarBarisMatriks(matriks, j, j + 1);
            }
        }
    }
}

// 3. Selection Sort (Descending berdasarkan Rata-Rata + Sinkronisasi Matriks)
void selectionSortNilai(Mahasiswa data[], float matriks[][JML_MATKUL], int n)
{
    for (int i = 0; i < n - 1; i++)
    {
        int maxIdx = i;
        for (int j = i + 1; j < n; j++)
        {
            if (data[j].rataRata > data[maxIdx].rataRata)
            {
                maxIdx = j;
            }
        }
        if (maxIdx != i)
        {
            tukarData(&data[i], &data[maxIdx]);
            tukarBarisMatriks(matriks, i, maxIdx);
        }
    }
}

// 4. Binary Search (Mencari NIM setelah data diurutkan)
int binarySearchNIM(Mahasiswa data[], int n, int targetNim)
{
    int kiri = 0, kanan = n - 1;
    while (kiri <= kanan)
    {
        int tengah = kiri + (kanan - kiri) / 2;
        if (data[tengah].nim == targetNim)
        {
            return tengah;
        }
        if (data[tengah].nim < targetNim)
        {
            kiri = tengah + 1;
        }
        else
        {
            kanan = tengah - 1;
        }
    }
    return -1;
}