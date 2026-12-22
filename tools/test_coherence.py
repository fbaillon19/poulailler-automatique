"""Cas construits de la barrière de cohérence : chaque règle signale son cas,
et seulement lui. Lancer depuis la racine :

    python3 -m unittest tools.test_coherence
"""

import os
import subprocess
import sys
import tempfile
import unittest
from pathlib import Path

OUTIL = Path(__file__).resolve().parent / "coherence.py"
PNG = bytes.fromhex("89504e470d0a1a0a0000000d49484452")


def mots(prefixe, n):
    return " ".join(f"{prefixe}{i}" for i in range(n))


class Depot:
    """Un dépôt Git jetable où poser des fichiers, puis lancer la barrière."""

    def __enter__(self):
        self._tmp = tempfile.TemporaryDirectory()
        self.racine = Path(self._tmp.name)
        subprocess.run(["git", "init", "-q", "-b", "main"], cwd=self.racine, check=True)
        return self

    def __exit__(self, *exc):
        self._tmp.cleanup()

    def ecrire(self, chemin, contenu):
        f = self.racine / chemin
        f.parent.mkdir(parents=True, exist_ok=True)
        f.write_bytes(contenu if isinstance(contenu, bytes) else contenu.encode("utf-8"))

    def lancer(self, *args):
        subprocess.run(["git", "add", "-A"], cwd=self.racine, check=True)
        r = subprocess.run([sys.executable, str(OUTIL), *args], cwd=self.racine,
                           stdout=subprocess.PIPE, universal_newlines=True)
        return [l for l in r.stdout.splitlines() if ":" in l and not l.endswith("N = 12")
                and "signalement(s)" not in l]


class TestRegles(unittest.TestCase):
    def test_liens(self):
        with Depot() as d:
            d.ecrire("a.md", "[ok](b.md) [web](https://x.org) [ancre](#a) [cassé](absent.md)\n")
            d.ecrire("b.md", "texte\n")
            s = d.lancer()
            self.assertEqual(len(s), 1)
            self.assertTrue(s[0].startswith("liens: a.md:1") and "absent.md" in s[0])

    def test_plan(self):
        with Depot() as d:
            d.ecrire("README.md", "```tree\nracine/\n├── a.md   note\n├── dossier/\n│   ├── b.md\n│   └── fantome.md\n└── c.md\n```\n")
            d.ecrire("a.md", "x\n")
            d.ecrire("dossier/b.md", "x\n")
            d.ecrire("c.md", "x\n")
            s = d.lancer()
            self.assertEqual(len(s), 1)
            self.assertIn("dossier/fantome.md", s[0])

    def test_doublons_n_et_n_moins_un(self):
        commun = mots("m", 12)
        with Depot() as d:
            d.ecrire("a.md", f"un {commun} fin\n")
            d.ecrire("b.md", f"autre {commun} bout\n")
            self.assertEqual(len(d.lancer("--n", "12")), 1)   # N mots : signalé
            self.assertEqual(len(d.lancer("--n", "13")), 0)   # N - 1 mots en commun : non
        with Depot() as d:
            d.ecrire("a.md", f"un {commun} fin\n")
            d.ecrire("retours/r.md", f"autre {commun} bout\n")
            self.assertEqual(d.lancer("--n", "12"), [])        # retours/ exclu
        with Depot() as d:
            d.ecrire("a.md", f"un\n```\n{commun}\n```\n")
            d.ecrire("b.md", f"{commun}\n")
            self.assertEqual(d.lancer("--n", "12"), [])        # bloc de code exclu

    def test_binaires(self):
        with Depot() as d:
            d.ecrire("image.png", PNG)
            d.ecrire("gros.txt", "a" * (600 * 1024))
            d.ecrire("ok.txt", "petit texte\n")
            s = d.lancer()
            self.assertEqual(len(s), 2)
            self.assertTrue(any(x.startswith("binaires: image.png") for x in s))
            self.assertTrue(any(x.startswith("binaires: gros.txt") for x in s))

    def test_valeurs(self):
        with Depot() as d:
            d.ecrire("ok.md", "192.168.1.5 127.0.0.1 0.0.0.0 version 1.15.5 a@example.org\n")
            self.assertEqual(d.lancer(), [])
        with Depot() as d:
            # Construits par morceaux : la barrière lit aussi ce fichier.
            ip, mail = ".".join(["10", "0", "0", "7"]), "jean@" + "gmail.com"
            d.ecrire("mal.md", f"ip {ip} et {'.'.join(['8'] * 4)}\nmail {mail}\n")
            s = d.lancer()
            self.assertEqual(len(s), 3)

    def test_interdits(self):
        with Depot() as d:
            d.ecrire(".env", "CLE=fictive\n")
            d.ecrire("sous/acces.secrets", "fictif\n")
            s = d.lancer()
            self.assertEqual(len(s), 2)
            self.assertTrue(all(x.startswith("interdits: ") for x in s))
        with Depot() as d:
            d.ecrire("sous/acces.secrets.template", "fictif\n")
            d.ecrire("environnement.md", "x\n")
            self.assertEqual(d.lancer(), [])


if __name__ == "__main__":
    unittest.main()
