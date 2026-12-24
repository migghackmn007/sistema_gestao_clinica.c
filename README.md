# sistema_gestao_clinica.c
Sistema de gerenciamento de clínica médica em C com persistência em arquivos, controle de agendamentos e emissão de comprovantes.

# 🏥 Sistema de Gestão de Clínica Médica em C

Projeto desenvolvido **em dupla** em linguagem C durante o curso no **SENAI**, focado no gerenciamento completo de uma clínica médica com persistência de dados em arquivos de texto (`.txt`).

## 👨‍💻 Minha Contribuição no Projeto

Neste trabalho colaborativo, fiquei responsável pelo desenvolvimento integral dos seguintes módulos:

* **Gestão de Especialidades:** CRUD completo (cadastro, listagem, atualização e exclusão) com validação de ID e bloqueio de exclusão caso existam médicos vinculados.
* **Agendamento de Consultas:** Marcação de consultas com busca de paciente por CPF, validação de data/hora (incluindo ano bissexto) e algoritmo de bloqueio de choque de horários (intervalos de 30 minutos).
* **Controle de Situação das Consultas:** Atualização de status (`Agendada`, `Compareceu`, `Faltou` ou `Cancelada`), liberando automaticamente o horário na agenda em caso de cancelamento.
* **Emissão de Comprovante:** Geração automática de arquivo individual (`comprovante_ID.txt`) formatado com os dados do paciente, médico, CRM, especialidade, valor e horário.

## ⚙️ Demais Funcionalidades do Sistema

* **Gestão de Pacientes:** Cadastro, listagem, atualização e exclusão de pacientes em arquivo (`clinica.txt`).
* **Gestão de Médicos:** Cadastro, busca, exclusão e controle de disponibilidade dos profissionais.
* **Relatórios Gerenciais:** Contagem de atendimentos por especialidade e cálculo de faturamento por período.

## 🛠️ Tecnologias e Conceitos Aplicados

* **Linguagem C** (`stdio.h`, `string.h`)
* **Trabalho Colaborativo e Integração de Código**
* **Manipulação de Arquivos (`FILE`):** Persistência, atualização e exclusão segura utilizando arquivos temporários.
* **Estruturas de Dados (`struct`):** Modelagem de Pacientes, Médicos, Especialidades e Agendamentos.

## 💻 Como Executar

1. Baixe o arquivo `sistema_gestao_clinica.c`.
2. Compile o código usando um compilador C (como o GCC) ou execute diretamente no [OnlineGDB](https://onlinegdb.com):
   ```bash
   gcc sistema_gestao_clinica.c -o clinica
   ./clinica
   ```
