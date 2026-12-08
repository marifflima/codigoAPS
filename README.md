# Sistema Imobiliária Aatena

## Arquivos do Projeto

- `main.cpp`: Menu e interface com o usuário
- `Managers.cpp`: `DAOManager` e managers
- `DAOs.cpp`: Classes DAO
- `atributos.cpp`: Classes de domínio
- `Makefile`: Automação de compilação, execução e limpeza

> Observação: o projeto inclui os arquivos a partir de `main.cpp`, portanto deve-se compilar somente `main.cpp` (o `Makefile` já faz isso automaticamente).

## Requisitos

- Compilador C++ com suporte a C++20 (usa `std::chrono::year_month_day`)
  - GCC 11 ou superior (`g++`)
- GNU Make (para usar o `Makefile`)
  - Windows (MinGW): `mingw32-make`
  - Linux / macOS / MSYS2: `make`

## Como rodar com Makefile

Abra o terminal na pasta do projeto e execute:

### Windows (MinGW - PowerShell ou CMD)

- Compilar:
  ```bash
  mingw32-make
  ```
- Compilar e executar:
  ```bash
  mingw32-make run
  ```
- Remover o executável gerado:
  ```bash
  mingw32-make clean
  ```

### Linux / macOS / MSYS2

- Compilar:
  ```bash
  make
  ```
- Compilar e executar:
  ```bash
  make run
  ```
- Remover o executável gerado:
  ```bash
  make clean
  ```

## Compilação manual (sem Makefile)

Caso prefira compilar diretamente com o `g++`:

```bash
g++ -std=c++20 main.cpp -o imobiliaria
```

E para executar o binário diretamente:

- Linux / macOS: `./imobiliaria`
- Windows (CMD): `imobiliaria.exe`
- Windows (PowerShell): `.\imobiliaria.exe`
