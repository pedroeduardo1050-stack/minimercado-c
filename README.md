🛒 MiniMercado
Sistema de Controle de Estoque e Caixa — C99

<p align="center">
<img src="https://img.shields.io/badge/Linguagem-C99-blue?style=for-the-badge&logo=c" />
<img src="https://img.shields.io/badge/Compilador-GCC-red?style=for-the-badge&logo=gnu" />
<img src="https://img.shields.io/badge/Status-Desenvolvido-success?style=for-the-badge" />
</p>

📖 Sobre o projeto

O MiniMercado é um sistema desenvolvido em linguagem C (C99), voltado ao gerenciamento de estoque e operações de caixa de um estabelecimento comercial.

O projeto busca aplicar conceitos fundamentais de programação, organização modular, validação de dados e testes de software, proporcionando uma solução funcional para o controle das operações de um minimercado.

🛠️ Tecnologias e ferramentas
Tecnologia	Aplicação
C (C99)	Desenvolvimento do sistema
GCC	Compilação
Shell Script	Automação dos testes
Python 3	Testes de Fuzzing
AddressSanitizer	Detecção de erros de memória
UndefinedBehaviorSanitizer	Detecção de comportamentos indefinidos
🚀 Instalação e execução
Pré-requisitos
GCC instalado;
Python 3 (para execução do Fuzzer);
Ambiente Linux ou compatível com os comandos utilizados.
1. Clone o repositório
bash
git clone <URL_DO_REPOSITORIO>

2. Acesse a pasta do projeto
bash
cd MiniMercado

3. Compile o programa
bash
gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c

4. Execute
bash
./minimercado

💡 Primeira execução: utilize a opção 6 no menu para carregar os produtos de demonstração.
🧪 Testes

O projeto possui scripts para testes automatizados e verificação de robustez.

Testes automatizados
bash
cd testes
./executar_testes.sh

Testes com sanitizadores

Para executar os testes com AddressSanitizer e UndefinedBehaviorSanitizer:

bash
SAN=1 ./executar_testes.sh

Testes de Fuzzing

Para executar 1000 iterações de testes com entradas geradas automaticamente:

bash
python3 testes/fuzz.py ./minimercado 1000

📂 Estrutura do projeto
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
│   └── Capturas de tela do sistema
│
└── docs/
    └── Fluxograma do sistema

Organização dos diretórios
testes/ — Scripts de testes automatizados e Fuzzing.
versoes_iniciais/ — Primeiras versões dos módulos, incluindo falhas identificadas durante o desenvolvimento.
capturas/ — Registros visuais do sistema.
docs/ — Documentação e fluxograma do projeto.
👨‍💻 Equipe de desenvolvimento
Integrante	Matrícula
Pedro Eduardo Ferreira Carvalho	5179926
Deivid Rodrigues Santos	5183163
Heitor Felix de Freitas	5178046
Raissa Ribeiro de Paiva	1231408

<p align="center">
<strong>🛒 MiniMercado</strong>
<br>
Sistema de Controle de Estoque e Caixa
<br><br>
Desenvolvido em C99.
</p>
