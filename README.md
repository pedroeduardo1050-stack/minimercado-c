<div align="center">

# 🛒 MiniMercado
### Sistema de Controle de Estoque e Caixa
*Desenvolvido em linguagem C — Padrão C99*

<br>

![C99](https://shields.io)
![GCC](https://shields.io)
![Tests](https://shields.io)
![Platform](https://shields.io)

</div>

---

## 📌 Visão Geral

O **MiniMercado** é um sistema de gerenciamento comercial via terminal desenvolvido em C, com foco no controle de estoque e nas operações de frente de caixa. O projeto aplica conceitos fundamentais de programação estruturada, modularização, validação rigorosa de entradas, testes automatizados e análise de memória.

---

## ✨ Funcionalidades

* **Gestão de Estoque:** Cadastro, consulta, atualização e remoção de produtos.
* **Frente de Caixa:** Registro de vendas com cálculo automático de totais e baixa no estoque.
* **Carga de Demonstração:** Populamento rápido do sistema com itens pré-cadastrados para testes.
* **Resiliência:** Tratamento de entradas inválidas e proteção contra estouro de buffer.

---

## ⚙️ Tecnologias Utilizadas

| Tecnologia | Finalidade |
| :--- | :--- |
| **C (C99)** | Linguagem principal de desenvolvimento |
| **GCC** | Compilação com flags de alerta rigorosas |
| **Shell Script** | Automação da suíte de testes de integração |
| **Python 3** | Execução de testes de *Fuzzing* (entradas aleatórias) |
| **ASan / UBSan** | Detecção de vazamentos de memória e comportamento indefinido |

---

## 🚀 Como Executar

### 1. Clone o repositório
```bash
git clone <URL_DO_REPOSITORIO>
cd MiniMercado
```

### 2. Compile o código-fonte
```bash
gcc -Wall -Wextra -pedantic -std=c99 -o minimercado main.c
```

### 3. Execute o programa
```bash
./minimercado
```

> **💡 Dica para a primeira execução:** No menu principal, selecione a **opção 6** para carregar automaticamente os produtos de demonstração no estoque.

---

## 🧪 Testes e Qualidade de Código

O projeto conta com uma suíte de testes para garantir a estabilidade e a segurança da memória:

### Testes automatizados
```bash
cd testes
chmod +x executar_testes.sh
./executar_testes.sh
```

### Análise com Sanitizadores (AddressSanitizer & UBSan)
```bash
SAN=1 ./executar_testes.sh
```

### Fuzzing (1.000 iterações)
```bash
python3 testes/fuzz.py ./minimercado 1000
```

---

## 📁 Estrutura do Projeto

```text
MiniMercado/
├── main.c                  # Código-fonte principal do sistema
├── testes/                 # Suíte de testes automatizados e fuzzing
│   ├── executar_testes.sh  # Script de execução dos testes
│   └── fuzz.py             # Gerador de entradas aleatórias
├── versoes_iniciais/       # Histórico e protótipos iniciais dos módulos
├── capturas/               # Screenshots do sistema em funcionamento
└── docs/                   # Documentação técnica e fluxogramas
```

---

## 👥 Desenvolvedores

| Nome | Matrícula |
| :--- | :--- |
| **Pedro Eduardo Ferreira Carvalho** | `5179926` |
| **Deivid Rodrigues Santos** | `5183163` |
| **Heitor Felix de Freitas** | `5178046` |
| **Raissa Ribeiro de Paiva** | `1231408` |

---

<div align="center">

**🛒 MiniMercado**  
*Organização, controle e eficiência.*

</div>
