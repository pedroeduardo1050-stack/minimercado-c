<div align="center">

🛒 MiniMercado
Sistema de Controle de Estoque e Caixa

Desenvolvido em linguagem C — Padrão C99

<br>

!C99 ![GCC](https://img.shields.io/badge/Compiler-GCC- red?style=flat-square&logo=gnu) !Tests !Platform

</div>

📌 Visão geral

O MiniMercado é um sistema de gerenciamento comercial desenvolvido em C, com foco no controle de estoque e nas operações de caixa.

O projeto foi desenvolvido com o objetivo de aplicar conceitos de programação estruturada, organização de código, validação de dados e testes de software.

⚙️ Tecnologias
Tecnologia	Finalidade
C99	Linguagem de programação
GCC	Compilação
Shell Script	Automação de testes
Python 3	Fuzzing
ASan / UBSan	Análise de erros e memória
🚀 Executando o projeto

1. Clone o repositório

bash
git clone <URL_DO_REPOSITORIO>
cd MiniMercado


2. Compile

bash
gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c


3. Execute

bash
./minimercado

💡 Primeira execução: selecione a opção 6 para carregar os produtos de demonstração.
🧪 Testes

Testes automatizados

bash
cd testes
./executar_testes.sh


Sanitizadores (AddressSanitizer / UBSan)

bash
SAN=1 ./executar_testes.sh


Fuzzing — 1000 iterações

bash
python3 testes/fuzz.py ./minimercado 1000

📁 Estrutura do projeto
text
MiniMercado/
├── main.c
├── testes/
│   ├── executar_testes.sh
│   └── fuzz.py
├── versoes_iniciais/
├── capturas/
└── docs/

Diretório	Descrição
testes/	Testes automatizados e Fuzzing
versoes_iniciais/	Primeiras versões dos módulos
capturas/	Registros visuais do sistema
docs/	Documentação e fluxograma
👥 Desenvolvedores
Nome	Matrícula
Pedro Eduardo Ferreira Carvalho	5179926
Deivid Rodrigues Santos	5183163
Heitor Felix de Freitas	5178046
Raissa Ribeiro de Paiva	1231408

<div align="center">

🛒 MiniMercado

Organização, controle e eficiência.

Projeto desenvolvido em C99.

</div>
