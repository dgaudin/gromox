# Paquets RPM gromox .dgaudin

Cette branche ne contient que la recette des paquets `gromox-<version>-<N>.dgaudin.el10`
installés sur le serveur grommunio. Elle ne partage pas d'historique avec le code : les
sources viennent de la branche `master` du fork.

## Origine du spec

`gromox-dgaudin.spec` est extrait de `gromox-3.14-15.dgaudin.el10.src.rpm`
(sha256 `36b0c5862f90c4dcc5002b5c93880be32ad4e6af69435d23c8c5bc4e18295979`),
le dernier SRPM gromox resté sur le serveur. C'est le spec OBS de grommunio,
dont seule la ligne `Release` change (`N.dgaudin%{?dist}`). Le spec de la 3.14-18
n'a pas été conservé.

`gromox.keyring` et `gromox-rpmlintrc` sont vides, comme dans le SRPM : le spec
les cite en `Source8` et `Source9`.

## Construire

Sur la machine de build (`%_topdir` = `~/rpmbuild`, voir `~/.rpmmacros`) :

```
v=<version>            # par exemple 3.15
c=<commit du fork>     # le commit de master à empaqueter
git archive --format=tar --prefix=gromox-$v/ $c | xz -T0 -9 > ~/rpmbuild/SOURCES/gromox-$v.tar.xz
git show packaging:gromox.keyring > ~/rpmbuild/SOURCES/gromox.keyring
git show packaging:gromox-rpmlintrc > ~/rpmbuild/SOURCES/gromox-rpmlintrc
git show packaging:gromox-dgaudin.spec > ~/rpmbuild/SPECS/gromox-dgaudin.spec
rpmbuild -ba ~/rpmbuild/SPECS/gromox-dgaudin.spec
```

Avant chaque build, mettre à jour `Version` et `Release` dans le spec, et committer
le spec effectivement utilisé sur cette branche.

`%build` relance `autoreconf -fi` : une archive `git archive` suffit, sans
`configure` généré. `%check` lance `make check`.

## À savoir pour l'installation

- Sur une mise à jour, le `%postun` redémarre tous les services gromox à la fin de
  la transaction.
- Un changement de version majeure peut migrer le schéma SQLite des boîtes au
  chargement : sauvegarder `/var/lib/gromox/user` hors du serveur avant.
- Le perl de `%install` ajoute `Restart=on-failure` après `Type=simple` ; le fork
  l'ajoute déjà à `gromox-http.service`, d'où une ligne en double, sans effet.
- Le spec officiel plus récent active `gromox-istore` en `%post`, celui-ci non : sur
  le serveur, le service est déjà activé.

## Historique

- 3.14-15.dgaudin : spec récupéré du SRPM (voir « Origine du spec »).
- 3.15-1.dgaudin (2026-12-20) : `Version` 3.15, `Release` 1.dgaudin, et
  `BuildRequires: pkgconfig(icu-uc)`, nouvelle dépendance de la 3.15. Sources :
  `git archive` de `d56309c2d` (fusion de gromox-3.15-19 dans le fork), archive
  sha256 `d17d4ec7adde1f9b55d9130d1b88487fd1a26bec73fbb4e30502520cc176d006`.
  RPM `gromox-3.15-1.dgaudin.el10.x86_64.rpm` sha256
  `e86cc98c621c727d7fe88c3411896d79921d80baf2419481deab4b835d410742`. `%check` : 17/17.
- 3.15-2.dgaudin (2026-12-21) : seule la ligne `Release` change (2.dgaudin). Sources :
  `git archive` de `2741960df` (`master`, avec les corrections issues de la relecture
  de la fusion 3.15), archive sha256
  `ff7e5f614782ec9bb9ab5179546881e4e824a38d73da6e37f2646e10559ea906`.
  RPM `gromox-3.15-2.dgaudin.el10.x86_64.rpm` sha256
  `4b082b9565c69b07189ce8c2b8b4b63c21fcd9c766485a02bbcee49fe1e45d06`. `%check` : 17/17.
- 3.15-3.dgaudin (2026-12-21) : seule la ligne `Release` change (3.dgaudin). Sources :
  `git archive` de `31908a9be` (branche `fixes-3.15-3`, correctifs des défauts vus avec
  Quatrelle : réponse à une seule occurrence, GetMailTips, ImAddress2/3, récurrences à
  intervalle ou compte nul), archive sha256
  `ee71ee355a055dd4bd8a59b38cbe70bc0c3163d63a49ec660139ee00f90b8489`.
  RPM `gromox-3.15-3.dgaudin.el10.x86_64.rpm` sha256
  `5a1bbfbe542a28bd05c677cbe8921e1dab3430215b1806c507c2bbd1d24cdcf1`. `%check` : 18/18.
- 3.15-4.dgaudin (2026-12-21) : seule la ligne `Release` change (4.dgaudin). Sources :
  `git archive` de `d7a12c32c` (`master`, branche `fixes-3.15-4` : réponses par
  occurrence visibles dans EWS, plafond de GetMailTips, séries finissant avant leur
  début ou à l'ouest d'UTC, restriction sur CalendarItemType), archive sha256
  `8489639f90dff13b1086052ea3b23e0060c7d28994161c700f9f030259a469a2`.
  RPM `gromox-3.15-4.dgaudin.el10.x86_64.rpm` sha256
  `018d721587d60d2eb40b7dc0bca604d8731b440e49b646f1125fb283e26a5c05`. `%check` : 18/18.
- 3.15-5.dgaudin (2026-12-21) : seule la ligne `Release` change (5.dgaudin). Sources :
  `git archive` de `04d10c864` (fusion de gromox-3.15-66 dans le fork, branche
  `merge-3.15-66` ; `master` est à `724d65093`, qui n'y ajoute que deux commentaires
  de copyright), archive sha256
  `a131c1e8d4a62aef084d2ead428b320729390e712936197527e5cd428bdb3898`.
  RPM `gromox-3.15-5.dgaudin.el10.x86_64.rpm` sha256
  `19d03b50c4997f48c0df4d0d00062e87360f4eced3b0b71f63125725a5a809a0`. `%check` : 18/18.
