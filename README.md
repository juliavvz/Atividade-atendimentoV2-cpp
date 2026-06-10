# Sistema de Atendimento v2.0

Sistema de gerenciamento de filas de atendimento com múltiplos guichês, desenvolvido em C++ utilizando ponteiros e estruturas de dados dinâmicas.

## Funcionalidades

- Gerar senha: Cria novas senhas e as insere na fila de espera
- Abrir guichê: Adiciona novos guichês para atendimento
- Realizar atendimento: Remove senha da fila e a associa ao guichê que a atendeu
- Listar senhas atendidas: Exibe todas as senhas já atendidas por um guichê específico

## Requisitos do Sistema

- Compilador C++ (g++, clang++, etc.)
- Sistema operacional Windows, Linux ou macOS

## Como Compilar

Linux/Mac:
g++ main.cpp -o atendimento
./atendimento

Windows:
g++ main.cpp -o atendimento.exe
atendimento.exe

## Como Usar

Ao executar o programa, você verá um menu com as seguintes opções:

0. Sair
1. Gerar senha
2. Abrir guichê
3. Realizar atendimento
4. Listar senhas atendidas

O menu também exibe:
- Quantidade de senhas aguardando atendimento
- Número de guichês abertos

Exemplo de Uso:

1. Gerar senha (opção 1)
   O programa gera automaticamente números sequenciais para as senhas

2. Abrir guichê (opção 2)
   Digite um ID numérico para o novo guichê

3. Realizar atendimento (opção 3)
   Digite o ID do guichê que irá atender
   O sistema chama a próxima senha da fila

4. Listar atendimentos (opção 4)
   Digite o ID do guichê
   O sistema mostra todas as senhas atendidas por ele

## Regras de Negócio

- O programa só pode ser encerrado quando não houver mais senhas na fila de espera
- Ao encerrar, o programa exibe o total de senhas atendidas
- Não é possível abrir dois guichês com o mesmo ID
- Não é possível realizar atendimento se não houver senhas na fila

## Estrutura de Dados

- Fila: Utilizada para armazenar senhas geradas (ponteiros encadeados)
- Lista: Utilizada para armazenar os guichês e suas respectivas filas de atendimento
- Todas as operações são implementadas com ponteiros e alocação dinâmica

## Limitações Conhecidas

- Não há persistência de dados (os dados são perdidos ao encerrar)
- IDs dos guichês são numéricos e devem ser inseridos manualmente
- Não há limite máximo de senhas ou guichês (limitado pela memória disponível)

## Autora

@Juliavvz (https://github.com/juliavvz)
