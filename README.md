# CRUD de Clientes em C

Este repositório contém um sistema simples de gerenciamento de clientes, desenvolvido em C, feito partes em sala de aula e a maior parte sozinho, com o objetivo de demonstrar a aplicação de conceitos de listas estáticas e manipulação de memória.

## Funcionalidades

O programa permite realizar as quatro operações básicas de um sistema de cadastro, conhecidas como **CRUD**:

* **C**reate (Cadastro): Adicionar novos clientes à lista.
* **R**ead (Consulta): Exibir os dados de um cliente específico.
* **U**pdate (Alteração): Modificar os dados de um cliente já cadastrado.
* **D**elete (Exclusão): Remover um cliente da lista, com a compactação automática da lista.

## Conceitos e Tecnologias

Este projeto foi uma oportunidade de aprofundar o conhecimento em conceitos fundamentais da programação em C:

* **`structs` e Ponteiros**: Utilizados para organizar os dados dos clientes e manipular a lista de forma eficiente.
* **Lista Estática**: Uma estrutura de dados simples baseada em um array de tamanho fixo, gerenciada por índices.
* **Gerenciamento de Memória**: O método `memset` foi empregado na função de exclusão para garantir que os dados antigos sejam completamente apagados da memória, evitando o "lixo" de dados.
* **Interface de Console**: A biblioteca `windows.h` é utilizada para criar uma interface visualmente organizada no console, com funções como `gotoxy`.
* **Boas Práticas**: O código é modular, dividido em funções com responsabilidades claras, facilitando a leitura e a manutenção.

## Como Compilar e Executar

Para rodar o programa, você precisará de um compilador C (como o GCC).

1.  Abra o terminal ou prompt de comando na pasta do projeto.
2.  Execute o comando de compilação:
    ```bash
    gcc CRUD-C.c -o CRUD-C
    ```
3.  Execute o arquivo gerado:
    ```bash
    ./CRUD-C.exe
    ```

## Atulizações 
  * **Nos proximos commits pretendo alterar algumas coisas como:
  * -Reultilizar código
  * -Aumentar a quantidade de clientes
  * -E limpar código

## Autor

**Felipe Daniel da Silva**


* (https://github.com/felps-daniel-dev)

---
