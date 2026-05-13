# Projeto_Integrado
Projeto integrado dos alunos Caio Augusto e Pedro Otávio da turma 34DS.
Segue link para o vídeo no YouTube: https://youtu.be/bAFoAWg2Zs0.

# Sobre o Projeto

Este projeto foi desenvolvido utilizando a placa STM32 e um display ST7735 com o objetivo de criar um sistema de controle de sala de aula.

O sistema realiza:
- Autenticação por senha
- Registro de presença
- Controle de quantidade de alunos
- Controle de saída temporária de alunos
- Encerramento da aula com relatório final

# Funcionamento do Sistema

Ao ligar a placa:
- O display mostra uma mensagem solicitando que um botão seja pressionado
- O sistema apresenta instruções de uso dos botões

O sistema gera automaticamente uma senha aleatória de 3 dígitos.

O usuário deve:
1. Alterar os números utilizando os botões
2. Navegar entre os dígitos
3. Confirmar a senha

- Após 3 erros consecutivos o sistema entra em bloqueio temporário
- Se a senha estiver correta o acesso é liberado

Após o login:
- O professor informa a quantidade total de alunos da turma
- O valor é digitado utilizando os botões

Esse valor é utilizado posteriormente para:
- Controle de presença
- Limite de alunos registrados
- Controle de saída

O sistema registra alunos através de matrícula.

Funcionalidades
- Evita matrícula duplicada
- Controla limite máximo de alunos
- Exibe mensagens no display
- Armazena as matrículas em vetor

Controle de Saída
O sistema controla alunos que saem temporariamente da sala.

Regras implementadas
- Máximo de 3 alunos fora simultaneamente
- Não permite saída sem alunos presentes
- Controle de retorno dos alunos

Encerramento da Aula
Ao encerrar:
- O sistema calcula:
  - Tempo total da aula
  - Quantidade de alunos registrados
  - Quantidade de saídas realizadas

Estrutura do Código

Principais Funções

ProcessarBotoes() | Controle da senha
ProcessarAlunos()| Cadastro da turma 
Presenca() | Registro de presença 
saida() | Controle de saída 
encerrar() | Relatório final 
AtualizarDisplay() | Atualização da senha no display 
AtualizarAlunos() | Atualização do número de alunos 

Controle por Botões

Toda a navegação foi feita utilizando apenas 4 botões físicos, simulando um sistema embarcado simples e funcional.

Componentes Utilizados

- STM32
- Display ST7735
- Botões
- LEDs
- Comunicação SPI

Regras Atendidas

O sistema atende os requisitos solicitados:
- Controle de presença
- Controle de saídas
- Autenticação
- Fluxo completo de início até encerramento
- Uso de STM32 e display
