#!/usr/bin/env python3
"""Écrit bascules.h : les jours de changement d'heure à Paris, de 2025 à 2099,
d'après la base de fuseaux de Python, et non d'après le programme.

    python3 bascules.py > bascules.h
"""
from datetime import date, datetime, timedelta, timezone
from zoneinfo import ZoneInfo

PARIS = ZoneInfo("Europe/Paris")


def bascule(annee, mois):
    """Le jour du mois où le décalage change, vérifié à 2 h en heure d'hiver."""
    for jour in range(1, 32):
        # 2 h en heure d'hiver (UTC + 1), c'est 1 h UTC
        t = datetime(annee, mois, jour, 1, tzinfo=timezone.utc)
        avant = (t - timedelta(minutes=1)).astimezone(PARIS).utcoffset()
        apres = t.astimezone(PARIS).utcoffset()
        if avant != apres:
            return jour
    raise SystemExit(f"pas de bascule : {mois}/{annee}")


print("// Produit par bascules.py : ne pas modifier à la main.")
print("// Année, jour de mars et jour d'octobre du changement d'heure à Paris.")
print("#pragma once")
print("struct Bascule { int annee, mars, octobre; };")
print("const Bascule BASCULES[] = {")
for a in range(2025, 2100):
    print(f"  {{{a}, {bascule(a, 3)}, {bascule(a, 10)}}},")
print("};")
