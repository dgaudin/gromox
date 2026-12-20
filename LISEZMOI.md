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
