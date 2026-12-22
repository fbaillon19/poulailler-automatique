#!/usr/bin/env python3
"""Barrière de cohérence du projet (issue du modèle de projet).

Applique contexte/METHODE.md et .gitignore (binaires).
Bibliothèque standard seulement ; à lancer depuis la racine du dépôt :

    python3 tools/coherence.py                 # les six règles ; code 1 si signalement
    python3 tools/coherence.py --calibrer      # nombre de doublons pour N = 8, 12, 16
    python3 tools/coherence.py --n 12          # seuil de la règle des doublons

Règles : liens, plan, doublons, binaires, valeurs interdites, fichiers interdits.
Les fichiers examinés sont les fichiers suivis par Git (à défaut de Git, tout
l'arbre hors .git).
"""

import argparse
import fnmatch
import re
import subprocess
import sys
from pathlib import Path

RACINE = Path.cwd()

# Seuil par défaut de la règle des doublons, en mots. Voir --calibrer.
N_DEFAUT = 12

# Binaires : taille maximale, et exceptions déclarées (chemins relatifs à la
# racine). Toute exception se justifie ici, une ligne chacune.
TAILLE_MAX = 512 * 1024
EXCEPTIONS_BINAIRES = set()

# Dossiers dont les .md sont hors de la règle des doublons : archives de
# retours d'exécution.
DOUBLONS_HORS = ("retours/",)

# Fichiers qui ne sont jamais suivis, quel que soit leur dossier : motifs
# fnmatch appliqués au nom du fichier. Un gabarit « .template » passe. Toute
# entrée ajoutée se justifie ici, une ligne chacune.
FICHIERS_INTERDITS = (
    ".env",          # variables d'environnement locales, secrets
    "*.secrets",     # secrets
    "*.gdoc", "*.gsheet", "*.gslides", "*.gdraw",  # pointeurs Google Drive
)

IPV4 = re.compile(r"(?<![\d.])(\d{1,3})\.(\d{1,3})\.(\d{1,3})\.(\d{1,3})(?![\d.]|\w)")
COURRIEL = re.compile(r"[\w.+-]{1,64}@([\w-]+(?:\.[\w-]+)+)")
LIEN = re.compile(r"\[[^\]]*\]\(([^)\s]+)(?:\s+\"[^\"]*\")?\)")
MOT = re.compile(r"\w+")


def fichiers_suivis():
    try:
        sortie = subprocess.run(
            ["git", "ls-files", "-z"], cwd=RACINE, check=True,
            stdout=subprocess.PIPE, stderr=subprocess.DEVNULL,
        ).stdout.decode("utf-8")
        return sorted(p for p in sortie.split("\0") if p)
    except (OSError, subprocess.CalledProcessError):
        return sorted(
            str(p.relative_to(RACINE)) for p in RACINE.rglob("*")
            if p.is_file() and ".git" not in p.relative_to(RACINE).parts
        )


def lire_texte(chemin):
    """Le texte UTF-8 du fichier, ou None s'il n'en est pas."""
    try:
        octets = (RACINE / chemin).read_bytes()
        if b"\0" in octets:
            return None
        return octets.decode("utf-8")
    except (OSError, UnicodeDecodeError):
        return None


def lignes_hors_code(texte):
    """(numéro, ligne) des lignes Markdown hors blocs de code délimités."""
    dedans = None
    for i, ligne in enumerate(texte.splitlines(), 1):
        m = re.match(r"\s*(`{3,}|~{3,})", ligne)
        if m:
            if dedans is None:
                dedans = m.group(1)[0]
            elif m.group(1)[0] == dedans:
                dedans = None
            continue
        if dedans is None:
            yield i, ligne


# --- Liens ---------------------------------------------------------------

def regle_liens(suivis):
    for chemin in suivis:
        if not chemin.endswith(".md"):
            continue
        texte = lire_texte(chemin)
        if texte is None:
            continue
        for i, ligne in lignes_hors_code(texte):
            ligne = re.sub(r"`[^`]*`", "", ligne)
            for m in LIEN.finditer(ligne):
                cible = m.group(1)
                if re.match(r"[a-z][a-z0-9+.-]*:", cible, re.I) or cible.startswith("#"):
                    continue
                cible = cible.split("#")[0].split("?")[0]
                if not cible:
                    continue
                if not (RACINE / chemin).parent.joinpath(cible).exists():
                    yield f"liens: {chemin}:{i}: lien vers un fichier absent : {m.group(1)}"


# --- Plan ----------------------------------------------------------------

def regle_plan(suivis):
    for chemin in suivis:
        if not chemin.endswith(".md"):
            continue
        texte = lire_texte(chemin)
        if texte is None:
            continue
        dedans = False
        pile = []  # noms de dossiers ouverts, par profondeur
        for i, ligne in enumerate(texte.splitlines(), 1):
            if re.match(r"\s*```tree\s*$", ligne):
                dedans, pile = True, []
                continue
            if dedans and re.match(r"\s*```\s*$", ligne):
                dedans = False
                continue
            if not dedans:
                continue
            m = re.match(r"^((?:[│ ]   |    )*)(?:[├└]── )?(\S+)", ligne)
            if not m:
                continue
            if not re.search(r"[├└]── ", ligne):
                pile = [None]  # racine du plan : « <nom>/ »
                continue
            profondeur = len(m.group(1)) // 4 + 1
            nom = m.group(2)
            parts = [p for p in pile[1:profondeur] if p]
            cible = RACINE.joinpath(*parts, nom.rstrip("/"))
            if not cible.exists():
                yield f"plan: {chemin}:{i}: entrée du plan absente : {'/'.join(parts + [nom])}"
            del pile[profondeur:]
            while len(pile) < profondeur:
                pile.append(None)
            if nom.endswith("/"):
                pile.append(nom.rstrip("/"))


# --- Doublons ------------------------------------------------------------

def mots_du_fichier(chemin):
    texte = lire_texte(chemin)
    if texte is None:
        return []
    corps = "\n".join(ligne for _, ligne in lignes_hors_code(texte))
    corps = re.sub(r"\]\([^)]*\)", "]", corps)  # l'adresse d'un lien n'est pas du texte
    return MOT.findall(corps.lower())


def doublons(suivis, n):
    """[(fichier_a, fichier_b, ligne_a_debut..., longueur_en_mots, extrait)]"""
    textes = {}
    for chemin in suivis:
        if chemin.endswith(".md") and not chemin.startswith(DOUBLONS_HORS):
            mots = mots_du_fichier(chemin)
            if len(mots) >= n:
                textes[chemin] = mots
    index = {}
    for chemin, mots in textes.items():
        for p in range(len(mots) - n + 1):
            index.setdefault(tuple(mots[p:p + n]), []).append((chemin, p))
    paires = {}
    for gramme, lieux in index.items():
        fichiers = sorted({c for c, _ in lieux})
        for a in fichiers:
            for b in fichiers:
                if a < b:
                    paires.setdefault((a, b), set()).update(p for c, p in lieux if c == a)
    resultats = []
    for (a, b), positions in sorted(paires.items()):
        positions = sorted(positions)
        debut = precedent = positions[0]
        for p in positions[1:] + [None]:
            if p is not None and p == precedent + 1:
                precedent = p
                continue
            longueur = precedent - debut + n
            extrait = " ".join(textes[a][debut:debut + min(longueur, 14)])
            resultats.append((a, b, longueur, extrait))
            if p is not None:
                debut = precedent = p
    return resultats


def regle_doublons(suivis, n):
    for a, b, longueur, extrait in doublons(suivis, n):
        yield f"doublons: {a} / {b}: {longueur} mots communs : « {extrait}… »"


# --- Binaires ------------------------------------------------------------

def regle_binaires(suivis):
    for chemin in suivis:
        if chemin in EXCEPTIONS_BINAIRES:
            continue
        fichier = RACINE / chemin
        if not fichier.is_file():
            continue
        if fichier.stat().st_size > TAILLE_MAX:
            yield f"binaires: {chemin}: {fichier.stat().st_size} octets, plus de {TAILLE_MAX}"
        elif lire_texte(chemin) is None:
            yield f"binaires: {chemin}: n'est pas du texte UTF-8"


# --- Valeurs interdites --------------------------------------------------

def adresse_permise(octets):
    return octets[:2] == (192, 168) or octets in ((127, 0, 0, 1), (0, 0, 0, 0))


def regle_valeurs(suivis):
    for chemin in suivis:
        if (RACINE / chemin).stat().st_size > TAILLE_MAX:
            continue  # déjà refusé par la règle des binaires
        texte = lire_texte(chemin)
        if texte is None:
            continue
        for i, ligne in enumerate(texte.splitlines(), 1):
            for m in IPV4.finditer(ligne):
                octets = tuple(int(g) for g in m.groups())
                if max(octets) <= 255 and not adresse_permise(octets):
                    yield f"valeurs: {chemin}:{i}: adresse IPv4 interdite : {m.group(0)}"
            for m in COURRIEL.finditer(ligne):
                if m.group(1).lower() != "example.org":
                    yield f"valeurs: {chemin}:{i}: adresse électronique hors example.org : {m.group(0)}"


# --- Fichiers interdits --------------------------------------------------

def regle_interdits(suivis):
    """Aucun fichier dont le nom répond à FICHIERS_INTERDITS n'est suivi —
    contexte/METHODE.md §4. Le .gitignore les refuse déjà ; ceci est le filet
    pour un ajout forcé."""
    for chemin in suivis:
        nom = chemin.rsplit("/", 1)[-1]
        if nom.endswith(".template"):
            continue
        if any(fnmatch.fnmatch(nom, motif) for motif in FICHIERS_INTERDITS):
            yield f"interdits: {chemin}: ce fichier n'est jamais suivi"


# --- Programme -----------------------------------------------------------

def main():
    ap = argparse.ArgumentParser(description=__doc__.split("\n")[0])
    ap.add_argument("--n", type=int, default=N_DEFAUT, help="seuil des doublons, en mots")
    ap.add_argument("--calibrer", action="store_true", help="compter les doublons pour N = 8, 12, 16")
    args = ap.parse_args()
    suivis = fichiers_suivis()

    if args.calibrer:
        for n in (8, 12, 16):
            print(f"N = {n:2d} : {len(doublons(suivis, n))} doublons")
        return 0

    signalements = []
    for regle in (regle_liens, regle_plan, regle_binaires, regle_valeurs,
                  regle_interdits):
        signalements.extend(regle(suivis))
    signalements.extend(regle_doublons(suivis, args.n))
    for s in signalements:
        print(s)
    print(f"{len(signalements)} signalement(s), {len(suivis)} fichiers suivis, N = {args.n}")
    return 1 if signalements else 0


if __name__ == "__main__":
    sys.exit(main())
