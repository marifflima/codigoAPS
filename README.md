# Sistema Imobiliária Aatena

## Arquivos do Projeto:

 - main.cpp: Menu e interface com o usuário
 - Managers.cpp: DAOManager e managers
 - DAOs.cpp: Classes DAO
 - atributos.cpp: Classes de domínio
 
 Observação: deve-se compilar SOMENTE o arquivo main.cpp

 ## Requisitos
 - Compilador C++ com suporte a C++20 (usa std::chrono::year_month_day)
     * GCC 11 ou superior (g++)
 - Não há ferramenta de build (CMake, Ant, Maven). A compilação é manual

## Como compilar 
 - Linux / macOS / Windows (g++)
 
     Abra o terminal na pasta do projeto e execute:
 
         g++ -std=c++20 main.cpp -o imobiliaria
 
 - Visual Studio Code
 
     Se usar o botao "Run" do VS Code, ele pode compilar todos os .cpp da
     pasta e gerar erro. Nesse caso, compile pelo terminal com o comando
     acima, ou ajuste o "args" do tasks.json para compilar apenas
     o main.cpp com "-std=c++20".

## Como executar
 
  - Linux / macOS:        `./imobiliaria`
  - Windows (cmd):        `imobiliaria.exe`
  - Windows (PowerShell): `.\imobiliaria.exe`
