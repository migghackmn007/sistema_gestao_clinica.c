#include <stdio.h>
#include <string.h>
#define MAX_PACIENTES 200
#define MAX_ESPECIALIDADES 50
#define MAX_MEDICOS 100
#define MAX_CONSULTAS 1000
#define ARQUIVO "clinica.txt"
#define ARQ_TEMP "temp.txt"
#define ARQUIVO_ESP "especialidades.txt"
#define ARQ_TEMP_ESP "temp_esp.txt"
#define ARQUIVO_AGE "agendamentos.txt"
#define ARQ_TEMP_AGE "temp_age.txt"
#define DURACAO_CONSULTA 30   // minutos

// situação da consulta
#define AGENDADA   1
#define COMPARECEU 2
#define FALTOU     3
#define CANCELADA  4

// situação gravada no arquivo de agendamentos
#define ST_AGENDADA   "Agendada"
#define ST_COMPARECEU "Compareceu"
#define ST_FALTOU     "Faltou"
#define ST_CANCELADA  "Cancelada"


typedef struct {
	int id;
	char nome[100];
	char cpf[12];              // 11 dígitos + '\0'
	char telefone[20];
	char data_nascimento[11];  // dd/mm/aaaa
} Paciente;

typedef struct {
	int id_especialidade;
	char nome[50];
} Especialidade;

typedef struct {
	int id;
	char nome[100];
	int crm;
	int id_especialidade;      // liga à tabela de especialidades
	float valor_consulta;
	int disponivel;            // 1 = disponível, 0 = indisponível
} Medico;

typedef struct {
	int dia, mes, ano;
	int hora, minuto;
} DataHora;

typedef struct {
	int id;
	DataHora data_hora;
	int id_paciente;           // liga a Paciente
	int id_medico;             // liga a Medico
	int status;                // AGENDADA, COMPARECEU, FALTOU ou CANCELADA
} Consulta;

/* Registro do arquivo agendamentos.txt (parte do Miguel)
   Formato da linha: id;paciente;medico;especialidade;data;hora;status */
typedef struct {
	int id;
	char paciente[50];
	char medico[50];
	char especialidade[50];
	char data[11];     /* dd/mm/aaaa */
	char hora[6];      /* hh:mm */
	char status[15];   /* Agendada, Compareceu, Faltou, Cancelada */
} Agendamento;

Paciente pacientes[MAX_PACIENTES];
int quantidade_pacientes = 0;
int proximo_id_paciente = 1;
Medico medicos[MAX_MEDICOS];
int quantidade_medicos = 0;
int proximo_id_medico = 1;

void arquivo();
void cadastrar();
void listar();
void atualizar();
void excluir();
void cadastrar_medico();
void listar_medico();
void buscar_medico();
void excluir_medico();
void arquivo_especialidade();
void cadastrar_especialidade();
void listar_especialidades();
void atualizar_especialidade();
void excluir_especialidade();
void alterar_disponibilidade_medico();
int  dias_no_mes(int mes, int ano);
int  normalizar_data_hora(char *data, char *hora);
int  hora_em_minutos(const char *hora);
int  buscar_paciente_por_cpf(const char *cpf, char *nome_saida);
void buscar_nome_especialidade(int id, char *nome_saida);
int  proximo_id_agendamento();
int  horario_disponivel(const char *medico, const char *data, const char *hora);
void agendar_consulta();
void listar_consulta();
void situacao_consulta();
void comprovante_agendamento();
void relatorio_por_especialidade();
void relatorio_faturamento_por_periodo();
void arquivo() {
	Paciente pacientes;
	FILE *arq = fopen(ARQUIVO, "r");
	if (arq == NULL) {
		arq = fopen(ARQUIVO, "w");
		if (arq == NULL) {
			printf("Erro ao criar o arquivo %s\n", ARQUIVO);
			return;
		}
	}
	fclose(arq);
}
void cadastrar() {
	Paciente pacientes;
	FILE *arq = fopen(ARQUIVO, "a");
	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO);
		return;
	}
	pacientes.id = proximo_id_paciente++;
	quantidade_pacientes++;
	printf("Insira o nome do paciente: ");
	scanf(" %99[^\n]", pacientes.nome);
	printf("Insira o CPF do paciente: ");
	scanf(" %11[^\n]", pacientes.cpf);
	printf("Insira o telefone do paciente: ");
	scanf(" %19[^\n]", pacientes.telefone);
	printf("Insira a data de nascimento do paciente (dd/mm/aaaa): ");
	scanf(" %10[^\n]", pacientes.data_nascimento);
	printf("Paciente cadastrado com sucesso!\n");
	fprintf(arq, "%s;%s;%s;%s\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento);
	fclose(arq);
}
void listar() {
	Paciente pacientes;
	int total = 0;
	int achou = 0;
	FILE * arq = fopen(ARQUIVO, "r");
	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO);
		return;
	}
	printf("Nome\t\tCPF\t\tTelefone\tData de Nascimento\n");
	while (fscanf(arq, "%99[^;];%11[^;];%19[^;];%10[^\n]\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento) == 4) {
		fprintf(stdout, "%s\t%s\t%s\t%s\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento);
		achou = 1;
		total++;
	}
	if (!achou) {
		printf("Nenhum paciente cadastrado.\n");
	}
	printf("Total de pacientes cadastrados: %d\n", total);
	fclose(arq);
}
void atualizar() {
	Paciente pacientes;
	int encontrado = 0;
	char cpf_buscado[12];
	FILE *arq = fopen(ARQUIVO, "r");
	FILE *arq_temp = fopen(ARQ_TEMP, "w");
	if(arq == NULL || arq_temp == NULL) {
		printf("Erro ao abrir os arquivos.\n");
		if (arq) fclose(arq);
		if (arq_temp) fclose(arq_temp);
		return;
	}
	printf("Insira o CPF do paciente que deseja atualizar: ");
	if(scanf(" %11[^\n]", cpf_buscado) != 1) {
		scanf("%*[^\n]"); // Limpa o buffer de entrada
		printf("Valor invalido! Digite um numero.\n");
		fclose(arq);
		fclose(arq_temp);
		return;
	}
	while (fscanf(arq, "%99[^;];%11[^;];%19[^;];%10[^\n]\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento) == 4) {
		if (strcmp(pacientes.cpf, cpf_buscado) == 0) {
			encontrado = 1;
			printf("Insira o novo nome do paciente: ");
			scanf(" %99[^\n]", pacientes.nome);
			printf("Insira o novo telefone do paciente: ");
			scanf(" %19[^\n]", pacientes.telefone);
			printf("Insira a nova data de nascimento do paciente (dd/mm/aaaa): ");
			scanf(" %10[^\n]", pacientes.data_nascimento);
			encontrado = 1;
		}
		fprintf(arq_temp, "%s;%s;%s;%s\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento);
	}
	fclose(arq);
	fclose(arq_temp);
	if(encontrado) {
		remove(ARQUIVO);
		rename(ARQ_TEMP, ARQUIVO);
		printf("Paciente atualizado com sucesso!\n");
	} else {
		remove(ARQ_TEMP);
		printf("Paciente com CPF %s nao encontrado.\n", cpf_buscado);
	}
}
void excluir() {
	Paciente pacientes;
	char cpf_a_excluir[12];
	int encontrado = 0;
	FILE *arq = fopen(ARQUIVO, "r");
	FILE *arq_temp = fopen(ARQ_TEMP, "w");
	if(arq == NULL || arq_temp == NULL) {
		printf("Erro ao abrir os arquivos.\n");
		if (arq) fclose(arq);
		if (arq_temp) fclose(arq_temp);
		return;
	}
	printf("Insira o CPF do paciente que deseja excluir: ");
	if(scanf(" %11[^\n]", cpf_a_excluir) != 1) {
		scanf("%*[^\n]"); // Limpa o buffer de entrada
		printf("Valor invalido! Digite um numero.\n");
		fclose(arq);
		fclose(arq_temp);
		return;
	}
	while (fscanf(arq, "%99[^;];%11[^;];%19[^;];%10[^\n]\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento) == 4) {
		if (strcmp(pacientes.cpf, cpf_a_excluir) == 0) {
			encontrado = 1;
			printf("Paciente com CPF %s encontrado e excluido.\n", cpf_a_excluir);
			continue; // Pula a escrita no arquivo temporário
		}
		fprintf(arq_temp, "%s;%s;%s;%s\n", pacientes.nome, pacientes.cpf, pacientes.telefone, pacientes.data_nascimento);
	}
	fclose(arq);
	fclose(arq_temp);
	if(encontrado) {
		remove(ARQUIVO);
		rename(ARQ_TEMP, ARQUIVO);
		printf("Paciente excluido com sucesso!\n");
	} else {
		remove(ARQ_TEMP);
		printf("Paciente com CPF %s nao encontrado.\n", cpf_a_excluir);
	}
}

void cadastrar_medico() {


	if (quantidade_medicos >= MAX_MEDICOS) {
		printf("Limite de medicos atingido!\n");
		return;
	}

	printf("Insira o nome do medico: ");
	scanf(" %99[^\n]", medicos[quantidade_medicos].nome);
	while (getchar() != '\n');


	printf("Insira o CRM do medico: ");
	medicos[quantidade_medicos].crm = 0;
	scanf("%d", &medicos[quantidade_medicos].crm);
	while (getchar() != '\n');
	if (medicos[quantidade_medicos].crm <= 0) {
		printf("CRM invalido!\n");
		return;
	}

	for (int i = 0; i < quantidade_medicos; i++) {
		if (medicos[i].crm == medicos[quantidade_medicos].crm) {
			printf("CRM ja cadastrado!\n");
			return;
		}
	}

	printf("Insira o codigo da especialidade: ");
	medicos[quantidade_medicos].id_especialidade = 0;
	scanf("%d", &medicos[quantidade_medicos].id_especialidade);
	while (getchar() != '\n');
	if (medicos[quantidade_medicos].id_especialidade <= 0) {
		printf("Codigo de especialidade invalido!\n");
		return;
	}

	medicos[quantidade_medicos].valor_consulta = 0;
	while (medicos[quantidade_medicos].valor_consulta <= 0) {
		printf("Insira o valor da consulta: ");
		scanf("%f", &medicos[quantidade_medicos].valor_consulta);
		while (getchar() != '\n');
		if (medicos[quantidade_medicos].valor_consulta <= 0) {
			printf("Valor invalido! Digite um valor maior que zero.\n");
		}
	}

	medicos[quantidade_medicos].disponivel = 1;
	medicos[quantidade_medicos].id = proximo_id_medico;
	printf("Medico cadastrado com sucesso! Codigo: %d\n", medicos[quantidade_medicos].id);

	quantidade_medicos++;
	proximo_id_medico++;
}
void listar_medico() {
	for( int i=0; i< quantidade_medicos; i++) {
		printf("Nome do medico: %s\n",medicos[i].nome);
		printf("ID do medico:%d\n",medicos[i].id);
		printf("CRM do medico:%d\n",medicos[i].crm);
		printf("codigo da especialidade:%d\n",medicos[i].id_especialidade);
		printf("Valor da consulta:%.2f\n",medicos[i].valor_consulta);
		if(medicos[i].disponivel ==1) {
			printf("Medico Disponivel\n");
		}
		else {
			printf("Medico indisponivel\n");
		}
		printf("\n");
	}
	if(quantidade_medicos==0) {
		printf("Nenhum medico cadastrado\n");
	}
}
void buscar_medico() {
	int id_busca = 0;
	int encontrado = 0;
	printf("Insira o ID do medico que deseja buscar: ");
	scanf("%d", &id_busca);
	getchar(); // Limpa o buffer de entrada
	for(int i=0; i<quantidade_medicos; i++) {
		if(medicos[i].id == id_busca) {
			encontrado = 1;
			printf("Nome do medico: %s\n",medicos[i].nome);
			printf("ID do medico:%d\n",medicos[i].id);
			printf("CRM do medico:%d\n",medicos[i].crm);
			printf("codigo da especialidade:%d\n",medicos[i].id_especialidade);
			printf("Valor da consulta:%.2f\n",medicos[i].valor_consulta);
			if(medicos[i].disponivel ==1) {
				printf("Medico Disponivel\n");
			}
			else {
				printf("Medico indisponivel\n");
			}
			printf("\n");
			printf("Medico encontrado com sucesso!\n");
		}
	}
}

void excluir_medico() {
	int id_busca = 0;
	int encontrado = 0;
	printf("Insira o ID do medico que deseja excluir: ");
	scanf("%d", &id_busca);
	getchar(); // Limpa o buffer de entrada
	for(int i=0; i<quantidade_medicos; i++) {
		if(medicos[i].id == id_busca) {
			encontrado = 1;
			for(int j=i; j<quantidade_medicos-1; j++) {
				medicos[j] = medicos[j+1];
			}
			quantidade_medicos--;
			printf("Medico com ID %d excluido com sucesso.\n",id_busca);
		}
	}
	if(!encontrado) {
		printf("Medico com ID %d nao encontrado.\n",id_busca);
	}
}
void alterar_disponibilidade_medico() {
	int id_busca = 0;
	int encontrado = 0;
	printf("Insira o ID do medico que deseja alterar a disponibilidade: ");
	scanf("%d", &id_busca);
	getchar();
	for(int i=0; i<quantidade_medicos; i++) {
		if(medicos[i].id == id_busca) {
			encontrado = 1;
			medicos[i].disponivel = !medicos[i].disponivel;
			if(medicos[i].disponivel) {
				printf("Medico com ID %d agora esta disponivel.\n",id_busca);
			} else {
				printf("Medico com ID %d agora esta indisponivel.\n",id_busca);
			}
		}
	}

	if(!encontrado) {
		printf("Medico com ID %d nao encontrado.\n",id_busca);
	}
}
// ---------- ESPECIALIDADES (parte do Miguel) ----------

void arquivo_especialidade() {
	FILE *arq = fopen(ARQUIVO_ESP, "r");
	if (arq == NULL) {
		arq = fopen(ARQUIVO_ESP, "w");
		if (arq == NULL) {
			printf("Erro ao criar o arquivo %s\n", ARQUIVO_ESP);
			return;
		}
	}
	fclose(arq);
}

void cadastrar_especialidade() {
	Especialidade esp, outra;
	FILE *arq;
	int existe = 0;

	esp.id_especialidade = 0;
	printf("Insira o ID da especialidade: ");
	scanf("%d", &esp.id_especialidade);
	while (getchar() != '\n');
	if (esp.id_especialidade <= 0) {
		printf("ID invalido!\n");
		return;
	}

	arq = fopen(ARQUIVO_ESP, "r");
	if (arq != NULL) {
		while (fscanf(arq, "%d;%49[^\n]\n", &outra.id_especialidade, outra.nome) == 2) {
			if (outra.id_especialidade == esp.id_especialidade) {
				existe = 1;
			}
		}
		fclose(arq);
	}
	if (existe) {
		printf("Ja existe uma especialidade com esse ID!\n");
		return;
	}

	printf("Insira o nome da especialidade: ");
	scanf(" %49[^\n]", esp.nome);
	while (getchar() != '\n');

	arq = fopen(ARQUIVO_ESP, "a");
	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO_ESP);
		return;
	}
	fprintf(arq, "%d;%s\n", esp.id_especialidade, esp.nome);
	fclose(arq);
	printf("Especialidade cadastrada com sucesso!\n");
}

void listar_especialidades() {
	Especialidade esp;
	int total = 0;
	int achou = 0;
	FILE *arq = fopen(ARQUIVO_ESP, "r");
	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO_ESP);
		return;
	}

	printf("\nID\tNome da Especialidade\n");
	printf("-----------------------------\n");
	while (fscanf(arq, "%d;%49[^\n]\n", &esp.id_especialidade, esp.nome) == 2) {
		printf("%d\t%s\n", esp.id_especialidade, esp.nome);
		achou = 1;
		total++;
	}

	if (!achou) {
		printf("Nenhuma especialidade cadastrada.\n");
	}
	printf("Total de especialidades: %d\n", total);
	fclose(arq);
}

void atualizar_especialidade() {
	Especialidade esp;
	int id_busca = 0, encontrado = 0;
	FILE *arq = fopen(ARQUIVO_ESP, "r");
	FILE *arq_temp = fopen(ARQ_TEMP_ESP, "w");

	if (arq == NULL || arq_temp == NULL) {
		printf("Erro ao abrir os arquivos.\n");
		if (arq) fclose(arq);
		if (arq_temp) fclose(arq_temp);
		return;
	}

	printf("Insira o ID da especialidade que deseja atualizar: ");
	scanf("%d", &id_busca);
	while (getchar() != '\n');

	while (fscanf(arq, "%d;%49[^\n]\n", &esp.id_especialidade, esp.nome) == 2) {
		if (esp.id_especialidade == id_busca) {
			encontrado = 1;
			printf("Insira o novo nome para a especialidade: ");
			scanf(" %49[^\n]", esp.nome);
			while (getchar() != '\n');
		}
		fprintf(arq_temp, "%d;%s\n", esp.id_especialidade, esp.nome);
	}
	fclose(arq);
	fclose(arq_temp);

	if (encontrado) {
		remove(ARQUIVO_ESP);
		rename(ARQ_TEMP_ESP, ARQUIVO_ESP);
		printf("Especialidade atualizada com sucesso!\n");
	} else {
		remove(ARQ_TEMP_ESP);
		printf("Especialidade com ID %d nao encontrada.\n", id_busca);
	}
}

void excluir_especialidade() {
	Especialidade esp;
	int i, id_busca = 0, encontrado = 0;
	FILE *arq = fopen(ARQUIVO_ESP, "r");
	FILE *arq_temp = fopen(ARQ_TEMP_ESP, "w");

	if (arq == NULL || arq_temp == NULL) {
		printf("Erro ao abrir os arquivos.\n");
		if (arq) fclose(arq);
		if (arq_temp) fclose(arq_temp);
		return;
	}

	printf("Insira o ID da especialidade que deseja excluir: ");
	scanf("%d", &id_busca);
	while (getchar() != '\n');

	for (i = 0; i < quantidade_medicos; i++) {
		if (medicos[i].id_especialidade == id_busca) {
			printf("Nao e possivel excluir: existem medicos nessa especialidade.\n");
			fclose(arq);
			fclose(arq_temp);
			remove(ARQ_TEMP_ESP);
			return;
		}
	}

	while (fscanf(arq, "%d;%49[^\n]\n", &esp.id_especialidade, esp.nome) == 2) {
		if (esp.id_especialidade == id_busca) {
			encontrado = 1;
			printf("Especialidade '%s' excluida.\n", esp.nome);
			continue; // Pula o registro para deletá-lo
		}
		fprintf(arq_temp, "%d;%s\n", esp.id_especialidade, esp.nome);
	}
	fclose(arq);
	fclose(arq_temp);

	if (encontrado) {
		remove(ARQUIVO_ESP);
		rename(ARQ_TEMP_ESP, ARQUIVO_ESP);
		printf("Operacao de exclusao concluida.\n");
	} else {
		remove(ARQ_TEMP_ESP);
		printf("Especialidade com ID %d nao encontrada.\n", id_busca);
	}
}

// ---------- AGENDAMENTOS (parte do Miguel) ----------

// numero de dias do mes (considera ano bissexto)
int dias_no_mes(int mes, int ano) {
	int dias[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
	if (mes == 2 && ((ano % 4 == 0 && ano % 100 != 0) || ano % 400 == 0)) {
		return 29;
	}
	return dias[mes - 1];
}

// confere a data (dd/mm/aaaa) e a hora (hh:mm) e reescreve os dois no formato padrao.
// devolve 1 se forem validos, 0 se nao.
int normalizar_data_hora(char *data, char *hora) {
	int d, m, a, h, min;
	if (sscanf(data, "%d/%d/%d", &d, &m, &a) != 3) return 0;
	if (sscanf(hora, "%d:%d", &h, &min) != 2) return 0;
	if (a < 2000 || a > 2100) return 0;
	if (m < 1 || m > 12) return 0;
	if (d < 1 || d > dias_no_mes(m, a)) return 0;
	if (h < 0 || h > 23 || min < 0 || min > 59) return 0;
	sprintf(data, "%02d/%02d/%04d", d, m, a);
	sprintf(hora, "%02d:%02d", h, min);
	return 1;
}

// converte "hh:mm" em minutos desde meia-noite
int hora_em_minutos(const char *hora) {
	int h = 0, m = 0;
	sscanf(hora, "%d:%d", &h, &m);
	return h * 60 + m;
}

// procura o paciente pelo CPF no arquivo de pacientes; devolve 1 se achou
int buscar_paciente_por_cpf(const char *cpf, char *nome_saida) {
	Paciente p;
	FILE *arq = fopen(ARQUIVO, "r");
	if (arq == NULL) {
		return 0;
	}
	while (fscanf(arq, "%99[^;];%11[^;];%19[^;];%10[^\n]\n", p.nome, p.cpf, p.telefone, p.data_nascimento) == 4) {
		if (strcmp(p.cpf, cpf) == 0) {
			snprintf(nome_saida, 50, "%s", p.nome);
			fclose(arq);
			return 1;
		}
	}
	fclose(arq);
	return 0;
}

// procura o nome da especialidade pelo codigo no arquivo de especialidades
void buscar_nome_especialidade(int id, char *nome_saida) {
	Especialidade e;
	FILE *arq = fopen(ARQUIVO_ESP, "r");
	snprintf(nome_saida, 50, "Sem especialidade");
	if (arq == NULL) {
		return;
	}
	while (fscanf(arq, "%d;%49[^\n]\n", &e.id_especialidade, e.nome) == 2) {
		if (e.id_especialidade == id) {
			snprintf(nome_saida, 50, "%s", e.nome);
			break;
		}
	}
	fclose(arq);
}

// proximo codigo de agendamento = maior codigo do arquivo + 1
int proximo_id_agendamento() {
	Agendamento age;
	int maior = 0;
	FILE *arq = fopen(ARQUIVO_AGE, "r");
	if (arq == NULL) {
		return 1;
	}
	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]\n",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {
		if (age.id > maior) {
			maior = age.id;
		}
	}
	fclose(arq);
	return maior + 1;
}

/* Retorna 1 se o horario esta livre, 0 se ocupado.
   Cada consulta ocupa DURACAO_CONSULTA minutos.
   Consultas canceladas nao ocupam horario. */
int horario_disponivel(const char *medico, const char *data, const char *hora) {
	Agendamento age;
	int novo = hora_em_minutos(hora);
	int existente, diferenca;
	FILE *arq = fopen(ARQUIVO_AGE, "r");
	if (arq == NULL) {
		return 1;
	}

	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]\n",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {
		if (strcmp(age.medico, medico) == 0 &&
		        strcmp(age.data, data) == 0 &&
		        strcmp(age.status, ST_CANCELADA) != 0) {
			existente = hora_em_minutos(age.hora);
			diferenca = novo - existente;
			if (diferenca < 0) {
				diferenca = -diferenca;
			}
			if (diferenca < DURACAO_CONSULTA) {
				fclose(arq);
				return 0;
			}
		}
	}
	fclose(arq);
	return 1;
}

void agendar_consulta() {
	Agendamento age;
	char cpf[12];
	int id_medico = 0, pos = -1;
	FILE *arq;

	printf("Insira o CPF do paciente: ");
	scanf(" %11[^\n]", cpf);
	while (getchar() != '\n');
	if (!buscar_paciente_por_cpf(cpf, age.paciente)) {
		printf("Paciente com CPF %s nao encontrado.\n", cpf);
		return;
	}

	printf("Insira o ID do medico: ");
	scanf("%d", &id_medico);
	while (getchar() != '\n');
	for (int i = 0; i < quantidade_medicos; i++) {
		if (medicos[i].id == id_medico) {
			pos = i;
			break;
		}
	}
	if (pos == -1) {
		printf("Medico com ID %d nao encontrado.\n", id_medico);
		return;
	}
	if (medicos[pos].disponivel != 1) {
		printf("Medico indisponivel. Nao e possivel agendar.\n");
		return;
	}
	snprintf(age.medico, 50, "%s", medicos[pos].nome);

	printf("Insira a data da consulta (dd/mm/aaaa): ");
	scanf(" %10[^\n]", age.data);
	while (getchar() != '\n');
	printf("Insira a hora da consulta (hh:mm): ");
	scanf(" %5[^\n]", age.hora);
	while (getchar() != '\n');
	if (!normalizar_data_hora(age.data, age.hora)) {
		printf("Data ou hora invalida!\n");
		return;
	}

	if (!horario_disponivel(age.medico, age.data, age.hora)) {
		printf("Horario ocupado para este medico. Escolha outro horario.\n");
		return;
	}

	buscar_nome_especialidade(medicos[pos].id_especialidade, age.especialidade);
	age.id = proximo_id_agendamento();

	arq = fopen(ARQUIVO_AGE, "a");
	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO_AGE);
		return;
	}
	fprintf(arq, "%d;%s;%s;%s;%s;%s;%s\n", age.id, age.paciente, age.medico,
	        age.especialidade, age.data, age.hora, ST_AGENDADA);
	fclose(arq);
	printf("Consulta agendada com sucesso! Codigo da consulta: %d\n", age.id);
}

void listar_consulta() {
	Agendamento age;
	int total = 0;
	FILE *arq = fopen(ARQUIVO_AGE, "r");
	if (arq == NULL) {
		printf("Nenhuma consulta cadastrada.\n");
		return;
	}

	printf("ID\tPaciente\tMedico\tEspecialidade\tData\tHora\tSituacao\n");
	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]\n",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {
		printf("%d\t%s\t%s\t%s\t%s\t%s\t%s\n", age.id, age.paciente, age.medico,
		       age.especialidade, age.data, age.hora, age.status);
		total++;
	}
	if (total == 0) {
		printf("Nenhuma consulta cadastrada.\n");
	}
	fclose(arq);
}

// ---------- SITUACAO DA CONSULTA (parte do Miguel) ----------

void situacao_consulta() {
	Agendamento age;
	int id_busca = 0, opcao = 0, encontrado = 0, alterado = 0;
	char novo_status[15];
	FILE *arq = fopen(ARQUIVO_AGE, "r");
	FILE *arq_temp = fopen(ARQ_TEMP_AGE, "w");

	if (arq == NULL || arq_temp == NULL) {
		printf("Erro ao abrir os arquivos.\n");
		if (arq) fclose(arq);
		if (arq_temp) fclose(arq_temp);
		return;
	}

	printf("Insira o ID da consulta: ");
	scanf("%d", &id_busca);
	while (getchar() != '\n');

	printf("\n1 - Registrar comparecimento\n");
	printf("2 - Registrar falta\n");
	printf("3 - Cancelar consulta\n");
	printf("Escolha: ");
	scanf("%d", &opcao);
	while (getchar() != '\n');

	if (opcao == 1)      strcpy(novo_status, ST_COMPARECEU);
	else if (opcao == 2) strcpy(novo_status, ST_FALTOU);
	else if (opcao == 3) strcpy(novo_status, ST_CANCELADA);
	else {
		printf("Opcao invalida.\n");
		fclose(arq);
		fclose(arq_temp);
		remove(ARQ_TEMP_AGE);
		return;
	}

	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]\n",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {
		if (age.id == id_busca) {
			encontrado = 1;
			if (strcmp(age.status, ST_AGENDADA) != 0) {
				printf("Somente consultas agendadas podem ser alteradas (situacao atual: %s).\n", age.status);
			} else {
				strcpy(age.status, novo_status);
				alterado = 1;
			}
		}
		fprintf(arq_temp, "%d;%s;%s;%s;%s;%s;%s\n",
		        age.id, age.paciente, age.medico,
		        age.especialidade, age.data, age.hora, age.status);
	}
	fclose(arq);
	fclose(arq_temp);

	if (alterado) {
		remove(ARQUIVO_AGE);
		rename(ARQ_TEMP_AGE, ARQUIVO_AGE);
		printf("Situacao atualizada para '%s'.\n", novo_status);
		if (opcao == 3) {
			printf("Horario liberado para novos agendamentos.\n");
		}
	} else {
		remove(ARQ_TEMP_AGE);
		if (!encontrado) {
			printf("Consulta com ID %d nao encontrada.\n", id_busca);
		}
	}
}

// ---------- COMPROVANTE DE AGENDAMENTO (parte do Miguel) ----------

void comprovante_agendamento() {
	Agendamento age;
	int id_busca = 0, encontrado = 0;
	char nome_comprovante[40];
	FILE *arq = fopen(ARQUIVO_AGE, "r");

	if (arq == NULL) {
		printf("Erro ao abrir o arquivo %s\n", ARQUIVO_AGE);
		return;
	}

	printf("Insira o ID da consulta: ");
	scanf("%d", &id_busca);
	while (getchar() != '\n');

	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]\n",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {
		if (age.id == id_busca) {
			encontrado = 1;
			break;
		}
	}
	fclose(arq);

	if (!encontrado) {
		printf("Consulta com ID %d nao encontrada.\n", id_busca);
		return;
	}

	sprintf(nome_comprovante, "comprovante_%d.txt", age.id);
	FILE *comp = fopen(nome_comprovante, "w");
	if (comp == NULL) {
		printf("Erro ao criar o arquivo %s\n", nome_comprovante);
		return;
	}

	fprintf(comp, "=============================\n");
	fprintf(comp, "  COMPROVANTE DE AGENDAMENTO\n");
	fprintf(comp, "=============================\n");
	fprintf(comp, "Codigo da consulta: %d\n", age.id);
	fprintf(comp, "Paciente          : %s\n", age.paciente);
	fprintf(comp, "Medico            : %s\n", age.medico);
	for (int i = 0; i < quantidade_medicos; i++) {
		if (strncmp(medicos[i].nome, age.medico, 49) == 0) {
			fprintf(comp, "CRM               : %d\n", medicos[i].crm);
			break;
		}
	}
	fprintf(comp, "Especialidade     : %s\n", age.especialidade);
	fprintf(comp, "Data              : %s\n", age.data);
	fprintf(comp, "Hora              : %s\n", age.hora);
	for (int i = 0; i < quantidade_medicos; i++) {
		if (strncmp(medicos[i].nome, age.medico, 49) == 0) {
			fprintf(comp, "Valor da consulta : R$ %.2f\n", medicos[i].valor_consulta);
			break;
		}
	}
	fprintf(comp, "Situacao          : %s\n", age.status);
	fprintf(comp, "=============================\n");

	fclose(comp);
	printf("Comprovante gerado com sucesso: %s\n", nome_comprovante);
}
void relatorio_especialidade() {
	Agendamento age;
	int total = 0;

	FILE *arq = fopen(ARQUIVO_AGE, "r");

	if (arq == NULL) {
		printf("Nenhuma consulta cadastrada.\n");
		return;
	}

	printf("\nRELATORIO DE CONSULTAS\n");

	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {

		if (strcmp(age.status, ST_CANCELADA) != 0) {
			printf("Especialidade: %s\n", age.especialidade);
			total++;
		}
	}

	printf("Total de consultas: %d\n", total);
	fclose(arq);
}
int data_numero(char *data) {
	int dia, mes, ano;
	sscanf(data, "%d/%d/%d", &dia, &mes, &ano);
	return ano * 10000 + mes * 100 + dia;
}
void relatorio_faturamento_periodo() {
	Agendamento age;
	char inicio[11], fim[11];
	char hora[6] = "00:00";
	float total = 0;
	int encontrou = 0;

	printf("Data inicial (dd/mm/aaaa): ");
	scanf(" %10[^\n]", inicio);

	printf("Data final (dd/mm/aaaa): ");
	scanf(" %10[^\n]", fim);

	if (!normalizar_data_hora(inicio, hora) ||
	        !normalizar_data_hora(fim, hora) ||
	        data_numero(inicio) == 0 ||
	        data_numero(fim) == 0 ||
	        data_numero(inicio) > data_numero(fim)) {
		printf("Periodo invalido!\n");
		return;
	}

	FILE *arq = fopen(ARQUIVO_AGE, "r");

	if (arq == NULL) {
		printf("Nenhuma consulta cadastrada.\n");
		return;
	}

	while (fscanf(arq, "%d;%49[^;];%49[^;];%49[^;];%10[^;];%5[^;];%14[^\n]",
	              &age.id, age.paciente, age.medico,
	              age.especialidade, age.data, age.hora, age.status) == 7) {

		if (strcmp(age.status, ST_COMPARECEU) == 0 &&
		        data_numero(age.data) >= data_numero(inicio) &&
		        data_numero(age.data) <= data_numero(fim)) {

			for (int i = 0; i < quantidade_medicos; i++) {
				if (strcmp(medicos[i].nome, age.medico) == 0) {
					total += medicos[i].valor_consulta;
					encontrou = 1;
					break;
				}
			}
		}
	}

	fclose(arq);

	if (!encontrou) {
		printf("Nenhum faturamento encontrado no periodo.\n");
	} else {
		printf("Faturamento total: R$ %.2f\n", total);
	}
}
int main() {
	int  opcao = 0,opcaopaciente=0,opcoespecialidade=0,opcaomedico=0,opcaoagendamento=0,opcaostatus=0,opcaorelatorio=0;

	arquivo_especialidade();

	while (1) {
		printf("--------------MENU--------------\n");
		printf("1 - PACIENTES\n");                          // CRUD
		printf("2 - ESPECIALIDADES\n");                     // CRUD
		printf("3 - MEDICOS\n");                            // CADASTRO E DISPONIBILIDADE
		printf("4 - AGENDAMENTOS\n");                       // AGENDAR, REAGENDAR E LISTAR
		printf("5 - REGISTRAR STATUS DE CONSULTA\n");       // COMPARECIMENTO, CANCELAMENTO E FALTA
		printf("6 - COMPROVANTE DE AGENDAMENTO\n");
		printf("7 - RELATORIOS\n");                         // POR ESPECIALIDADE, FATURAMENTO POR PERIODO
		printf("8 - SAIR\n");
		printf("Escolha uma opcao: ");
		opcao = 0;
		scanf("%d", &opcao);
		while (getchar() != '\n');
		switch (opcao) {
		case 1:
			printf("PACIENTES\n");
			printf("1 - CADASTRAR PACIENTE\n");
			printf("2 - LISTAR PACIENTES\n");
			printf("3 - ATUALIZAR PACIENTE\n");
			printf("4 - EXCLUIR PACIENTE\n");
			printf("Escolha uma opcao: ");
			opcaopaciente = 0;
			scanf("%d", &opcaopaciente);
			while (getchar() != '\n');
			switch (opcaopaciente) {
			case 1:
				cadastrar();
				break;
			case 2:
				listar();
				break;
			case 3:
				atualizar();
				break;
			case 4:
				excluir();
				break;
			default:
				printf("Opcao invalida!\n");
				break;
			}
			break;
		case 2:
			printf("ESPECIALIDADES\n");
			printf("1 - CADASTRAR ESPECIALIDADE\n");
			printf("2 - LISTAR ESPECIALIDADES\n");
			printf("3 - ATUALIZAR ESPECIALIDADE\n");
			printf("4 - EXCLUIR ESPECIALIDADE\n");
			printf("Escolha uma opcao: ");
			opcoespecialidade = 0;
			scanf("%d", &opcoespecialidade);
			while (getchar() != '\n');
			switch (opcoespecialidade) {
			case 1:
				cadastrar_especialidade();
				break;
			case 2:
				listar_especialidades();
				break;
			case 3:
				atualizar_especialidade();
				break;
			case 4:
				excluir_especialidade();
				break;
			default:
				printf("Opcao invalida!\n");
				break;
			}
			break;
		case 3:
			printf("MEDICOS\n");
			printf("1-cadastrar MEDICO\n");
			printf("2-listar MEDICOS\n");
			printf("3-Buscar MEDICO\n");
			printf("4-Excluir MEDICO\n");
			printf("5-Alterar disponibilidade do MEDICO\n");
			printf("Escolha uma opcao: ");
			opcaomedico=0;
			scanf("%d", &opcaomedico);
			while (getchar() != '\n');
			switch (opcaomedico) {
			case 1:
				cadastrar_medico();
				break;

			case 2:
				listar_medico();
				break;
			case 3:
				buscar_medico();
				break;
			case 4:
				excluir_medico();
				break;
			case 5:
				alterar_disponibilidade_medico();
				break;
			default:
				printf("Opcao invalida!\n");
				break;
			}
			break;
		case 4:
			printf("AGENDAMENTOS\n");
			printf("1 - AGENDAR CONSULTA\n");
			printf("2 - LISTAR CONSULTAS\n");
			printf("Escolha uma opcao: ");
			opcaoagendamento = 0;
			scanf("%d", &opcaoagendamento);
			while (getchar() != '\n');
			switch (opcaoagendamento) {
			case 1:
				agendar_consulta();
				break;
			case 2:
				listar_consulta();
				break;
			default:
				printf("Opcao invalida!\n");
				break;
			}
			break;
		case 5:
			printf("REGISTRAR STATUS DE CONSULTA\n");
			situacao_consulta();
			break;
		case 6:
			printf("COMPROVANTE DE AGENDAMENTO\n");
			comprovante_agendamento();
			break;
		case 7:
			printf("RELATORIOS\n");
			printf("1 - RELATORIO POR ESPECIALIDADE\n");
			printf("2 - RELATORIO DE FATURAMENTO POR PERIODO\n");
			printf("Escolha uma opcao: ");
			opcaorelatorio = 0;
			scanf("%d", &opcaorelatorio);
			while (getchar() != '\n');
			switch (opcaorelatorio) {
			case 1:
				relatorio_especialidade();
				break;
			case 2:
				relatorio_faturamento_periodo();
			}
			break;
		case 8:
			printf("SAIR\n");
			return 0;
		default:
			printf("Opcao invalida!\n");
			break;

		}
	}
	return 0;

}
