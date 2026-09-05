<div align="center">

# 🗳️ Console Voting System

**A voting system whose ballot log is chained with hashes, so tampering with any record breaks the chain.**
*Sistema de votación cuyo registro de votos va encadenado por hashes: alterar un registro rompe la cadena.*

![C++](https://img.shields.io/badge/C++-00599C?style=flat-square&logo=cplusplus&logoColor=white)

</div>

---

## 🌟 The idea

Each `Voto` stores the hash of the previous one, so the ballot log behaves like a miniature blockchain: you can verify integrity by re-walking the chain, and editing any past vote invalidates every hash after it.

Hashing uses **djb2** (`hash * 33 + c`), rendered as a 16-digit hex string. It's a teaching hash, not a cryptographic one — the point is the *chaining property*, not collision resistance.

---

## 🚀 Build & run

```bash
g++ -std=c++17 -o tarea5 tarea5.cpp
./tarea5
```

---

## 🇪🇸 En español

Cada `Voto` guarda el hash del anterior, así el registro se comporta como una mini-blockchain: la integridad se verifica recorriendo la cadena y modificar cualquier voto pasado invalida todos los hashes posteriores.

El hash es **djb2** (`hash * 33 + c`) formateado como hexadecimal de 16 dígitos. Es un hash didáctico, no criptográfico: lo interesante aquí es la *propiedad de encadenamiento*, no la resistencia a colisiones.

> 📌 Trabajo del curso **Programación III (UTEC)**. Repositorio archivado como referencia.

---

<div align="center">

[**Osmar Vilchez Aguirre**](https://github.com/Osomar1705) · UTEC 🇵🇪

</div>
