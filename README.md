# Valorant Map & Site Navigation (Console)

Tugas Besar Struktur Data 2026/2027. Simulasi sederhana navigasi map Bind dari Valorant.

**Identitas:** Muhamad Fadil Malik (103042310101), mandiri

## Fitur
- Melihat map dan jalur antar area
- Pindah area dan mundur ke area sebelumnya
- Melihat riwayat posisi
- Mencari rute tercepat (BFS)
- Menutup jalur (Sage Wall) dan membukanya lagi
- Menambah area dan mencari area berdasarkan nama
- Teleporter satu arah (A Short ke B Short, B Long ke A Lobby)

## Struktur Data
| Struktur | Jenis | Kegunaan |
|---|---|---|
| Graph (adjacency list) | Non-linier | Area dan jalur map |
| Queue | Linier | Antrean area saat BFS |
| Stack | Linier | Riwayat posisi dan penyusunan rute |

## Cara Menjalankan
Butuh compiler C++ (g++ atau clang++).

    g++ -Wall -o valorant main.cpp map.cpp
    ./valorant

Pilih menu dengan mengetik angkanya.
