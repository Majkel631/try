#!/bin/bash

# sprawdz czy podano argument
if [ $# -ne 1 ]; then
    echo "Uzycie: $0 sciezka_do_katalogu"
    exit 1
fi

DIR="$1"
LOG="report.log"

# sprawdz czy katalog istnieje
if [ ! -d "$DIR" ]; then
    echo "To nie jest katalog!"
    exit 1
fi

while true
do
    # liczba plikow (bez katalogow)
    COUNT=$(find "$DIR" -maxdepth 1 -type f | wc -l)

    if [ "$COUNT" -gt 5 ]; then
        # znajdz najstarszy plik
        OLDEST=$(ls -lt "$DIR" | grep "^-" | tail -1 | awk '{print $9}')

        # usun plik
        rm "$DIR/$OLDEST"

        # zapisz do loga
        echo "|$(date '+%Y-%m-%d %H:%M:%S')| Usunieto $OLDEST" >> "$LOG"
    fi

    sleep 2
done
