# nqueens-ga

CS3005 dönem projesi: C ile N-Queens problemi için genetik algoritma ve deney platformu.

## Gereksinimler
- gcc (C11), make
- İsteğe bağlı: valgrind (bellek kontrolü, Linux/WSL)

## Komutlar
| Komut | Ne yapar |
|---|---|
| `make` | Programı derler |
| `make run` | Programı çalıştırır |
| `make test` | Testleri çalıştırır |
| `make memcheck` | Testleri valgrind ile çalıştırır |
| `make clean` | Derleme çıktılarını siler |

## Klasörler
- `include/` – başlık dosyaları (`.h`)
- `src/` – kaynak kod (`.c`)
- `tests/` – testler
- `results/` – ham deney sonuçları
- `docs/` – rapor, test dokümanı, katkı tablosu
