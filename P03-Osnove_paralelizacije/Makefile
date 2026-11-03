# Makefile — demonstracija optimizacija i učinka "restrict"
# Isti izvor (restrict_demo.c) prevodimo s različitim razinama optimizacije.
# Ciljevi:
#   make           -> izgradi sve varijante
#   make run       -> izgradi i pokreni sve varijante (usporedba vremena)
#   make report    -> prikaži zašto compiler (ne) vektorizira petlje
#   make clean     -> obriši izvršne datoteke

CC      = gcc
SRC     = restrict_demo.c
CSTD    = -std=c11

# -------- razine optimizacije --------
# -O0 : bez optimizacije (referentna, najsporija) — nema vektorizacije
# -O2 : standardne optimizacije, ali auto-vektorizacija je umjerena
# -O3 : agresivno + AUTO-VEKTORIZACIJA (SIMD: više elemenata po instrukciji)
# -O3 -march=native : dopušta SIMD skup instrukcija BAŠ ovog procesora
#                     (AVX/AVX2/AVX-512 -> 8 ili 16 float-ova odjednom)
# Napomena: -ffast-math dodatno dopušta preraspored operacija s pomičnim
#           zarezom (potrebno za vektorizaciju redukcija); mijenja numeriku!

BINARIES = demo_O0 demo_O2 demo_O3 demo_O3native

all: $(BINARIES)

demo_O0: $(SRC)
	$(CC) $(CSTD) -O0 $< -o $@

demo_O2: $(SRC)
	$(CC) $(CSTD) -O2 $< -o $@

demo_O3: $(SRC)
	$(CC) $(CSTD) -O3 $< -o $@

demo_O3native: $(SRC)
	$(CC) $(CSTD) -O3 -march=native $< -o $@

# -------- pokretanje i usporedba --------
run: all
	@echo "=============================================="
	@echo " -O0 (bez optimizacije)"      ; ./demo_O0
	@echo " -O2"                         ; ./demo_O2
	@echo " -O3"                         ; ./demo_O3
	@echo " -O3 -march=native"           ; ./demo_O3native
	@echo "=============================================="
	@echo "Usporedi redak BEZ restrict i S restrict unutar svake varijante,"
	@echo "te ukupno ubrzanje od -O0 do -O3 -march=native."

# -------- izvještaji compilera (vektorizacija) --------
# vec-missed : petlje koje NISU vektorizirane i ZAŠTO (npr. moguć aliasing)
# vec        : petlje koje JESU vektorizirane (i širina vektora u bajtovima)
report: $(SRC)
	@echo "===== PROPUŠTENE vektorizacije (-fopt-info-vec-missed) ====="
	-$(CC) $(CSTD) -O3 -march=native -fopt-info-vec-missed $< -o /dev/null 2>&1 \
	    | grep -iE "couldn't vectorize|aliasing" | head
	@echo
	@echo "===== USPJEŠNE vektorizacije (-fopt-info-vec) ====="
	-$(CC) $(CSTD) -O3 -march=native -fopt-info-vec $< -o /dev/null 2>&1 \
	    | grep -i "optimized: loop vectorized" | head
	@echo
	@echo "Objašnjenje: compute()   (bez restrict) -> compiler dodaje runtime"
	@echo "            provjeru preklapanja (loop versioning) ili odustane;"
	@echo "            compute_r() (sa  restrict) -> vektorizira bez provjere."

# -------- asembler (za znatiželjne: vidi SIMD instrukcije) --------
# U izlazu traži instrukcije poput vaddps/vmovups (AVX, rade na 8 float-ova).
asm: $(SRC)
	$(CC) $(CSTD) -O3 -march=native -S -o restrict_demo.s $<
	@echo "Asembler u restrict_demo.s (traži npr. vaddps, vmovups)."

clean:
	rm -f $(BINARIES) restrict_demo.s

.PHONY: all run report asm clean
