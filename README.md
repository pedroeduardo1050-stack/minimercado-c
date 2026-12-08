🛒 MiniMercado
Sistema de Controle de Estoque e Caixa

<p align="center">
<strong>Um sistema desenvolvido em linguagem C (C99) para gerenciamento de produtos, controle de estoque e operações de caixa.</strong>
</p>

📌 Sobre o projeto

O MiniMercado é um sistema desenvolvido em linguagem C, com o objetivo de auxiliar no gerenciamento das operações básicas de um estabelecimento comercial.

O projeto contempla funcionalidades de controle de produtos, gerenciamento de estoque e operações de caixa, com foco em organização, segurança e boas práticas de programação.

⚙️ Tecnologias utilizadas
Linguagem: C (padrão C99)
Compilador: GCC
Testes: Scripts automatizados em Shell
Análise de memória: AddressSanitizer e UndefinedBehaviorSanitizer
Testes de robustez: Fuzzing com Python
🚀 Como executar
1. Compilação

Certifique-se de possuir o GCC instalado. Em seguida, execute:

bash
gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c

2. Inicialização

Após a compilação, execute o programa:

bash
./minimercado

3. Primeira execução

Na primeira inicialização, recomenda-se selecionar a opção 6 — Produtos de demonstração, para carregar os produtos utilizados como exemplo e facilitar a exploração do sistema.

🧪 Testes e validação

O projeto conta com ferramentas para verificar o funcionamento e a robustez do sistema.

Testes automatizados
bash
cd testes
./executar_testes.sh


Para executar os testes com AddressSanitizer e UndefinedBehaviorSanitizer, utilize:

bash
SAN=1 ./executar_testes.sh

Testes de Fuzzing

Para realizar testes de robustez utilizando entradas geradas automaticamente:

bash
python3 testes/fuzz.py ./minimercado 1000


O último argumento representa a quantidade de execuções do teste.

📁 Organização do projeto
text
MiniMercado/
│
├── main.c
│
├── testes/
│   ├── executar_testes.sh
│   └── fuzz.py
│
├── versoes_iniciais/
│   └── Versões iniciais dos módulos (v1)
│
├── capturas/
│   └── Registros visuais do projeto
│
└── docs/
    └── Fluxograma do sistema


Descrição dos diretórios:

versoes_iniciais/ — Armazena a primeira versão de cada módulo, incluindo implementações iniciais e falhas identificadas durante o desenvolvimento.
capturas/ — Contém capturas de tela e registros visuais do sistema.
docs/ — Reúne a documentação do projeto, incluindo o fluxograma de funcionamento.
testes/ — Contém os scripts de testes automatizados e de fuzzing.
👥 Equipe de desenvolvimento

Projeto desenvolvido em equipe por:

Integrante	Matrícula
Pedro Eduardo Ferreira Carvalho	5179926
Deivid Rodrigues Santos	5183163
Heitor Felix de Freitas	5178046
Raissa Ribeiro de Paiva	1231408

<p align="center">
<strong>MiniMercado — Controle, organização e eficiência.</strong>
<br>
Desenvolvido em C99.
</p>
