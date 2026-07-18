#!/usr/bin/env python3
import sys
 
MIN_DLUGOSC = 30  
 
 
def usun_krotkie_linie(plik_wejsciowy: str, plik_wyjsciowy: str, min_dlugosc: int) -> int:
    with open(plik_wejsciowy, "r", encoding="utf-8") as f:
        linie = f.readlines()
 
    linie_dlugie = [linia for linia in linie if len(linia.rstrip("\n")) >= min_dlugosc]
 
    with open(plik_wyjsciowy, "w", encoding="utf-8") as f:
        f.writelines(linie_dlugie)
 
    return len(linie_dlugie)
 
 
if __name__ == "__main__":
    if len(sys.argv) < 2:
        print("Użycie: python usun_krotkie.py plik_wejsciowy.txt [plik_wyjsciowy.txt]")
        sys.exit(1)
 
    plik_wejsciowy = sys.argv[1]
    plik_wyjsciowy = sys.argv[2] if len(sys.argv) > 2 else plik_wejsciowy
 
    ile = usun_krotkie_linie(plik_wejsciowy, plik_wyjsciowy, MIN_DLUGOSC)
    print(f"Zostało {ile} linii o długości >= {MIN_DLUGOSC} znaków, zapisano do: {plik_wyjsciowy}")