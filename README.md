# Gestor de Qualidade do Ar

Sistema em linguagem C para recolha, persistência e análise estatística de dados de qualidade do ar.

---

## Arquitetura Modular

O projeto segue uma arquitetura modular dividida em quatro camadas independentes:

| Módulo         | Ficheiro(s)                        | Responsabilidade                                              |
|----------------|------------------------------------|---------------------------------------------------------------|
| **Domínio**    | `include/dominio.h` / `src/dominio.c`         | Definição das estruturas de dados e regras de negócio        |
| **Persistência** | `include/persistencia.h` / `src/persistencia.c` | Leitura e escrita de dados em ficheiros (pasta `dados/`)     |
| **Estatística** | `include/estatistica.h` / `src/estatistica.c`  | Cálculos estatísticos sobre os dados recolhidos               |
| **Interface**  | `include/interface.h` / `src/interface.c`      | Interação com o utilizador (menus, leitura de inputs)         |

```
projeto-qualidade-ar/
├── .gitignore
├── README.md
├── Makefile
├── dados/          ← ficheiros de dados (CSV, binários, etc.)
├── include/        ← cabeçalhos públicos de cada módulo
└── src/            ← implementação dos módulos + main.c
```

---

## Como Compilar

```bash
make
```

O executável gerado chama-se **`gestor_ar`**.

```bash
./gestor_ar
```

Para limpar os artefactos de compilação:

```bash
make clean
```

---

## Requisitos

- GCC ≥ 9 com suporte a C17
- Sistema operativo: Linux / macOS / Windows (WSL ou MinGW)

---

## Licença

MIT
