#include <stdio.h>
#include <ctype.h>
#include <string.h>
#include <conio2.h>
#include <stdlib.h>
#include <windows.h>

#define TF 50

//Structs
struct TpClientes {
	char CPF[16], Nome[50], Telefone[15];
};

struct TpCarros {
	int Cod;
	char Modelo[20], Categoria[10];
	float PrecoDiaria;
};

struct TpLocacoes {
	int CodCarroL, QtdeDias;
	char CPFL[16];
	float ValorLocacao;
};

//Protótipos
void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF);
void Inicio(void);
void LimparTela(void);
void LimparTela2(int linha);
char MenuEscolha(void);
char MenuClientes(void);
char MenuCarros(void);
char MenuLocacoes(void);
char MenuRelatorios(void);
void InserirAutomatico(TpLocacoes TabLocacao[TF], TpCarros TabCarros[TF], TpClientes TabClientes[TF], int &TLLocacao, int &TLCarros, int &TLClientes);
int BuscaExaustiva(TpCarros TabCarros[TF], int TL, int Elem);
int BuscaExaustivaLocacao(TpLocacoes TabLocacao[TF], int TL, int Cod);
int BuscaClienteEcod(TpLocacoes TabLocacao[TF], int TL, char AuxCPF[16], int AuxCod);
int BuscaCodLocacao(TpLocacoes TabLocacao[TF], int TL, int Elem);
int SequencialIndexada(TpClientes TabClientes[TF], int TL, char Elem[16]);
int BuscaSentinela(TpCarros TabCarros[TF], int TL, int Elem);
int BuscaBinariaCod(TpCarros TabCarros[TF], int TL, int Cod);
int BuscaBinariaCPF(TpLocacoes TabLocacoes[TF], int TL, char CPF[16]);
int SequencialIndexadaLocacao(TpLocacoes TabLocacao[TF], int TL, char Elem[16]);
int BuscaBinariaCodLocacao(TpLocacoes TabLocacao[TF], int TL, int AuxCod);
void InserctionSort(TpClientes TabClientes[TF], int TL);
void SelectionSort(TpCarros TabCarros[TF], int TL);
void BubbleSort(TpCarros TabCarros[TF], int TL);
void InserctionSortLocacao(TpLocacoes TabLocacao[TF], int TL);
void CadCliente(TpClientes TabClientes[TF], int &TL);
void ExclusaoClientes(TpClientes TabClientes[TF], int &TL, TpLocacoes TabLocacao[TF], int TLLocacao);
void AlterarClientes(TpClientes TabClientes[TF], int TL);
void ListagemClientes(TpClientes TabClientes[TF], int TL);
void CadCarro(TpCarros TabCarros[TF], int &TL);
void ExclusaoCarros(TpCarros TabCarros[TF], int &TL, TpLocacoes TabLocacao[TF], int TLLocacao);
void AlterarCarros(TpCarros TabCarros[TF], int TL, TpLocacoes TabLocacao[TF], int TLLocacao);
void ListagemCarros(TpCarros TabCarros[TF], int TL);
void OrdenarCodSelection(TpCarros TabCarros[TF], int TL);
void OrdenarModeloBubble(TpCarros TabCarros[TF], int TL);
void CadLocacao(TpLocacoes TabLocacao[TF], TpCarros TabCarros[TF], TpClientes TabClientes[TF], int &TL, int TLCarros, int TLClientes);
void ExclusaoLocacao(TpLocacoes TabLocacao[TF], int &TL);
void AlterarLocacao(TpLocacoes TabLocacao[TF], int TL);
void ListagemLocacao(TpLocacoes TabLocacao[TF], int TL);
void RelaA(TpClientes TabClientes[TF], int TLClientes, TpLocacoes TabLocacao[TF], int TLLocacao);
void RelaB(TpCarros TabCarros[TF], int TL);
void RelaC(TpLocacoes TabLocacao[TF], int TL);
void RelaD(TpClientes TabClientes[TF], TpCarros TabCarros[TF], TpLocacoes TabLocacao[TF], int TLCliente, int TLCarro, int TLLocacao);

void Moldura(int CI, int LI, int CF, int LF, int CorT, int CorF)
{
	int i;
	textcolor(CorT);
	textbackground(CorF);
	gotoxy(CI,LI);
	printf("%c",201);
	gotoxy(CF,LI);
	printf("%c",187);
	gotoxy(CI,LF);
	printf("%c",200);
	gotoxy(CF,LF);
	printf("%c",188);
	
	for(i=CI+1; i<CF; i++)
	{
		gotoxy(i,LI);
		printf("%c",205);
		
		gotoxy(i,LF);
		printf("%c",205);
	}
	
	for(i=LI+1; i<LF; i++)
	{
		gotoxy(CI,i);
		printf("%c",186);
		
		gotoxy(CF,i);
		printf("%c",186);
	}
	textcolor(7);
	textbackground(0);
}

void Inicio(void)
{	
	gotoxy(31,3); printf("MANIPULACAO DE STRUCTS");
	Moldura(1,1,80,25,9,3);
	Moldura(2,2,79,4,3,7);
	Moldura(31,5,79,24,3,7);
	Moldura(2,5,30,24,3,7);
}

void LimparTela(void)
{
	int i;
	for(i=6;i<24;i++)
	{
		gotoxy(32,i);printf ("                                               ");
	}
	
}

void LimparTela2(int linha)
{
	int i;
	for(i=linha;i<24;i++)
	{
		gotoxy(32,i);printf ("                                               ");
	}
	
}

char MenuEscolha(void)
{
	LimparTela();
	gotoxy(46,13); printf("ESCOLHA UMA OPCAO!");
	gotoxy(10,7); printf("### MENU ###\n");
	gotoxy(4,9);  printf("[A] Menu Clientes\n");
	gotoxy(4,10);  printf("[B] Menu Carros\n");
	gotoxy(4,11); printf("[C] Menu Locacoes\n");
	gotoxy(8,13); printf("### RELATORIOS ###\n");
	gotoxy(4,15); printf("[D] Menu Relatorios\n");
	gotoxy(8,17); printf("### DADOS ###\n");
	gotoxy(4,19); printf("[E] Inserir dados aut.\n");
	gotoxy(4,21); printf("[ENTER] Finalizar\n");
	gotoxy(4,22); printf("Opcao: ");
	
	
	return toupper(getch());	
}

char MenuClientes(void)
{
	LimparTela();
	gotoxy(43,7); printf("# # # Menu Clientes # # #\n");
	gotoxy(34,9);  printf("[A] Cadastrar Cliente\n");
	gotoxy(34,10);  printf("[B] Excluir Cliente\n");
	gotoxy(34,11); printf("[C] Alterar Cliente\n");
	gotoxy(34,12); printf("[D] Listagem Cliente\n");
	gotoxy(34,20); printf("[ESC] Voltar\n");
	gotoxy(34,21); printf("Opcao: ");
	
	return toupper(getch());
}

char MenuCarros(void)
{
	LimparTela();
	gotoxy(43,7); printf("# # # Menu Carros # # #\n");
	gotoxy(34,9);  printf("[A] Cadastrar carro\n");
	gotoxy(34,10);  printf("[B] Excluir carro\n");
	gotoxy(34,11); printf("[C] Alterar carro\n");
	gotoxy(34,12); printf("[D] Listagem carro\n");
	gotoxy(34,13); printf("[E] Ordenar por codigo\n");
	gotoxy(34,14); printf("[F] Ordenar por modelo\n");
	gotoxy(34,20); printf("[ESC] Voltar\n");
	gotoxy(34,21); printf("Opcao: ");
	
	return toupper(getch());
}

char MenuLocacoes(void)
{	
	LimparTela();
	gotoxy(43,7); printf("# # # Menu Locacoes # # #\n");
	gotoxy(34,9);  printf("[A] Cadastrar locacao\n");
	gotoxy(34,10); printf("[B] Excluir locacao\n");
	gotoxy(34,11); printf("[C] Alterar locacao\n");
	gotoxy(34,12); printf("[D] Listagem locacoes\n");
	gotoxy(34,20); printf("[ESC] Voltar\n");
	gotoxy(34,21); printf("Opcao: ");
	
	return toupper(getch());
}

char MenuRelatorios(void)
{
	LimparTela();
	gotoxy(43,7); printf("# # # Menu Relatorios # # #\n");
	gotoxy(33,9);  printf("[A] Clientes que realizaram mais de 3 Locacoes\n");
	gotoxy(33,10);  printf("[B] Todos os carros de uma categoria\n");
	gotoxy(33,11); printf("[C] Locacoes que o valor e maior que o limite\n");
	gotoxy(33,12); printf("[D] Relatorio Completo\n");
	gotoxy(33,20); printf("[ESC] Voltar\n");
	gotoxy(34,21); printf("Opcao: ");
	
	return toupper(getch());
}

void InserirAutomatico(TpLocacoes TabLocacao[TF], TpCarros TabCarros[TF], TpClientes TabClientes[TF], int &TLLocacao, int &TLCarros, int &TLClientes)
{
	//CLIENTES
	strcpy(TabClientes[0].CPF, "111.111.111-11");
	strcpy(TabClientes[0].Nome, "Ana");
	strcpy(TabClientes[0].Telefone, "(11)91111-1111");
	
	strcpy(TabClientes[1].CPF, "222.222.222-22");
	strcpy(TabClientes[1].Nome, "Bruno");
	strcpy(TabClientes[1].Telefone, "(21)92222-2222");

	strcpy(TabClientes[2].CPF, "333.333.333-33");
	strcpy(TabClientes[2].Nome, "Carlos");
	strcpy(TabClientes[2].Telefone, "(31)93333-3333");

	strcpy(TabClientes[3].CPF, "444.444.444-44");
	strcpy(TabClientes[3].Nome, "Daniela");
	strcpy(TabClientes[3].Telefone, "(41)94444-4444");
	
	strcpy(TabClientes[4].CPF, "555.555.555-55");
	strcpy(TabClientes[4].Nome, "Eduardo");
	strcpy(TabClientes[4].Telefone, "(51)95555-5555");

	strcpy(TabClientes[5].CPF, "666.666.666-66");
	strcpy(TabClientes[5].Nome, "Fernanda");
	strcpy(TabClientes[5].Telefone, "(61)96666-6666");
	
	//CARROS
	TabCarros[0].Cod = 101;
	strcpy(TabCarros[0].Modelo, "Mobi");
	strcpy(TabCarros[0].Categoria, "Popular");
	TabCarros[0].PrecoDiaria = 95.00;
	
	TabCarros[1].Cod = 102;
	strcpy(TabCarros[1].Modelo, "Kwid");
	strcpy(TabCarros[1].Categoria, "Popular");
	TabCarros[1].PrecoDiaria = 99.00;
	
	TabCarros[2].Cod = 201;
	strcpy(TabCarros[2].Modelo, "Renegade");
	strcpy(TabCarros[2].Categoria, "SUV");
	TabCarros[2].PrecoDiaria = 180.00;

	TabCarros[3].Cod = 202;
	strcpy(TabCarros[3].Modelo, "Creta");
	strcpy(TabCarros[3].Categoria, "SUV");
	TabCarros[3].PrecoDiaria = 185.00;
	
	TabCarros[4].Cod = 301;
	strcpy(TabCarros[4].Modelo, "Corolla");
	strcpy(TabCarros[4].Categoria, "Sedan");
	TabCarros[4].PrecoDiaria = 210.00;

	TabCarros[5].Cod = 401;
	strcpy(TabCarros[5].Modelo, "Argo");
	strcpy(TabCarros[5].Categoria, "Hatch");
	TabCarros[5].PrecoDiaria = 120.00;
	
	//LOCAÇÕES
	strcpy(TabLocacao[0].CPFL, "111.111.111-11");
	TabLocacao[0].CodCarroL = 101;
	TabLocacao[0].QtdeDias = 5;
	TabLocacao[0].ValorLocacao = TabLocacao[0].QtdeDias * TabCarros[0].PrecoDiaria;

	strcpy(TabLocacao[1].CPFL, "111.111.111-11");
	TabLocacao[1].CodCarroL = 301;
	TabLocacao[1].QtdeDias = 10;
	TabLocacao[1].ValorLocacao = TabLocacao[1].QtdeDias * TabCarros[4].PrecoDiaria;
	
	strcpy(TabLocacao[2].CPFL, "111.111.111-11");
	TabLocacao[2].CodCarroL = 201;
	TabLocacao[2].QtdeDias = 2;
	TabLocacao[2].ValorLocacao = TabLocacao[2].QtdeDias * TabCarros[2].PrecoDiaria;

	strcpy(TabLocacao[3].CPFL, "111.111.111-11");
	TabLocacao[3].CodCarroL = 102;
	TabLocacao[3].QtdeDias = 4;
	TabLocacao[3].ValorLocacao = TabLocacao[3].QtdeDias * TabCarros[1].PrecoDiaria;

	strcpy(TabLocacao[4].CPFL, "222.222.222-22");
	TabLocacao[4].CodCarroL = 201;
	TabLocacao[4].QtdeDias = 3;
	TabLocacao[4].ValorLocacao = TabLocacao[4].QtdeDias * TabCarros[2].PrecoDiaria;

	strcpy(TabLocacao[5].CPFL, "222.222.222-22");
	TabLocacao[5].CodCarroL = 101;
	TabLocacao[5].QtdeDias = 8;
	TabLocacao[5].ValorLocacao = TabLocacao[5].QtdeDias * TabCarros[0].PrecoDiaria;

	strcpy(TabLocacao[6].CPFL, "222.222.222-22");
	TabLocacao[6].CodCarroL = 401;
	TabLocacao[6].QtdeDias = 12;
	TabLocacao[6].ValorLocacao = TabLocacao[6].QtdeDias * TabCarros[5].PrecoDiaria;

	strcpy(TabLocacao[7].CPFL, "222.222.222-22");
	TabLocacao[7].CodCarroL = 202;
	TabLocacao[7].QtdeDias = 1;
	TabLocacao[7].ValorLocacao = TabLocacao[7].QtdeDias * TabCarros[3].PrecoDiaria;

	strcpy(TabLocacao[8].CPFL, "333.333.333-33");
	TabLocacao[8].CodCarroL = 102;
	TabLocacao[8].QtdeDias = 7;
	TabLocacao[8].ValorLocacao = TabLocacao[8].QtdeDias * TabCarros[1].PrecoDiaria;
	
	strcpy(TabLocacao[9].CPFL, "555.555.555-55");
	TabLocacao[9].CodCarroL = 202;
	TabLocacao[9].QtdeDias = 2;
	TabLocacao[9].ValorLocacao = TabLocacao[9].QtdeDias * TabCarros[3].PrecoDiaria;

	TLClientes = 6;
	TLCarros = 6;
	TLLocacao = 10;
	
	LimparTela();
	gotoxy(36,9); printf("Dados automaticos inseridos com sucesso!");
	getch();
}

//-------------------------BUSCAS--------------------------
int BuscaExaustiva(TpCarros TabCarros[TF], int TL, int Elem)
{
	int pos=0;
	
	while (pos<TL && TabCarros[pos].Cod!= Elem)
		pos++;
		
	if(pos<TL)
		return pos; //Achou
	else
		return -1; //Não Achou
}

int BuscaExaustivaLocacao(TpLocacoes TabLocacao[TF], int TL, int Cod)
{
	int pos=0;
	
	while (pos<TL && TabLocacao[pos].CodCarroL!= Cod)
		pos++;
		
	if(pos<TL)
		return pos; //Achou
	else
		return -1; //Não Achou
}

int BuscaClienteEcod(TpLocacoes TabLocacao[TF], int TL, char AuxCPF[16], int AuxCod)
{
    int pos = 0;

    while (pos < TL)
    {
        if (stricmp(TabLocacao[pos].CPFL,AuxCPF) == 0 && TabLocacao[pos].CodCarroL == AuxCod)
            return pos; //Achou
        pos++;
    }

    return -1; //Não achou
}

int BuscaCodLocacao(TpLocacoes TabLocacao[TF], int TL, int Elem)
{
	int pos=0;
	
	while (pos<TL && TabLocacao[pos].CodCarroL != Elem)
		pos++;
		
	if(pos<TL)
		return pos; //Achou
	else
		return -1; //Não Achou
}

int SequencialIndexada(TpClientes TabClientes[TF], int TL, char Elem[16])
{	
	int pos=0;
	
	while(pos<TL && stricmp(TabClientes[pos].CPF,Elem) < 0)
		pos++;
	
	if (pos<TL && stricmp(TabClientes[pos].CPF,Elem)==0)
		return pos; //Achou
	else
		return -1; //Não Achou	
}


int BuscaSentinela(TpCarros TabCarros[TF], int TL, int Elem)
{
	int pos=0;
	
	TabCarros[TL].Cod = Elem;
	
	while(TabCarros[pos].Cod != Elem)	
		pos++;
	
	if(pos<TL)
		return pos; //Achou
	else
		return -1; //Não Achou
}



int BuscaBinariaCod(TpCarros TabCarros[TF], int TL, int Cod)
{
	int inicio=0, meio, final=TL-1;
	meio = final/2;
	
	while(inicio < final && TabCarros[meio].Cod != Cod)
	{
		if(TabCarros[meio].Cod < Cod)
			inicio = meio+1;
		else
			final = meio-1;
			
		meio = (inicio + final)/2;
	}
	
	if (TabCarros[meio].Cod==Cod)
		return meio;
	else
		return -1;
}

int BuscaBinariaCPF(TpLocacoes TabLocacoes[TF], int TL, char CPF[16])
{
	int inicio=0, meio, final=TL-1;
	meio = final/2;
	
	while(inicio<TL && stricmp(TabLocacoes[meio].CPFL,CPF)!=0)
	{
		if(stricmp(TabLocacoes[meio].CPFL,CPF)<0)
			inicio = meio+1;
		else
			final = meio-1;
			
		meio = (inicio + final)/2;
	}
	
	if (stricmp(TabLocacoes[meio].CPFL,CPF)==0)
		return meio;
	else
		return -1;
}





//-------------------------CLIENTES--------------------------

void InserctionSort(TpClientes TabClientes[TF], int TL)
{
	TpClientes Aux;
	
	while(TL>0 && stricmp(TabClientes[TL].CPF,TabClientes[TL-1].CPF) < 0)
	{
		Aux = TabClientes[TL];
		TabClientes[TL] = TabClientes[TL-1];
		TabClientes[TL-1] = Aux;
		TL--;
	}

}



//CADASTRO
void CadCliente(TpClientes TabClientes[TF], int &TL)
{
	int pos;
	char AuxCPF[16], resp;
	
	LimparTela();
	
	gotoxy(41,7); printf ("* * * CADASTRAR CLIENTE * * *");
	gotoxy(34,9); printf ("CPF: ");
	gets(AuxCPF);
	fflush(stdin);
	
	while(TL<TF && AuxCPF[0] != '\0')
	{
		pos = SequencialIndexada(TabClientes,TL,AuxCPF);
		if(pos == -1)
		{
			
			strcpy(TabClientes[TL].CPF,AuxCPF);
		
			gotoxy(34,10); printf ("Nome: ");
			gets(TabClientes[TL].Nome);
			fflush(stdin);
			
			if(TabClientes[TL].Nome[0] == '\0')
			{
				gotoxy(40,10); printf ("Nao Cad!");
				strcpy(TabClientes[TL].Nome, "Nao Cad!");
			}
		
			gotoxy(34,11);printf ("Telefone: ");
			gets(TabClientes[TL].Telefone);
			fflush(stdin);
			
			if(TabClientes[TL].Telefone[0] == '\0')
			{
				gotoxy(44,11); printf ("Nao Cad!");
				strcpy(TabClientes[TL].Telefone, "Nao Cad!");
			}
			
			InserctionSort(TabClientes,TL);
			TL++;
			
			fflush(stdin);
			gotoxy(47,17); printf ("Cliente Cadastrado!");
			getch();
			fflush(stdin);
			
			LimparTela();
			gotoxy(34,7); printf ("Cadastrar novo cliente? [S/N]");
			resp = toupper(getch());
			
			if(resp == 'S')
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * CADASTRAR CLIENTE * * *");
				gotoxy(34,9); printf ("CPF: ");
				gets(AuxCPF);
				fflush(stdin);
			}
			else
				AuxCPF[0] = '\0';

		}
		else
		{
			gotoxy(34,9); printf ("Esse CPF ja esta cadastrado!");
			getch();
			
			LimparTela();
			
			gotoxy(34,7); printf ("Cadastrar novo cliente? [S/N]");
			resp = toupper(getch());
			
			if(resp == 'S')
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * CADASTRAR CLIENTE * * *");
				gotoxy(34,9); printf ("CPF: ");
				gets(AuxCPF);
				fflush(stdin);
			}
			else
				AuxCPF[0] = '\0';
		}
	}
	
	if(TL==TF)
	{
		gotoxy(47,17); printf ("Ja cadastrou o maximo de clientes!");
	}
}

//EXCLUSÂO
void ExclusaoClientes(TpClientes TabClientes[TF], int &TL, TpLocacoes TabLocacao[TF], int TLLocacao)
{	
	int pos, posCPF;
	char AuxCPF[16], resp;
	
	LimparTela();
	
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * EXCLUIR CLIENTE * * *");
		gotoxy(34,9); printf ("CPF: ");
		gets(AuxCPF);
		fflush(stdin);
		
		while(TL<TF && AuxCPF[0] != '\0')
		{	
			pos = SequencialIndexada(TabClientes,TLLocacao,AuxCPF);
			
			if(pos>=0)
			{
				posCPF = SequencialIndexadaLocacao(TabLocacao,TLLocacao,AuxCPF);
				
				if(posCPF == -1)
				{
					gotoxy(34,11); printf ("Nome: %s", TabClientes[pos].Nome);
					gotoxy(34,12); printf ("Telefone: %s", TabClientes[pos].Telefone);
						
					gotoxy(34,14); printf ("Deseja exluir? [S/N]");
					resp = toupper(getch());
						
					if(resp=='S')
					{
						for (pos=pos;pos<TL-1;pos++)
							TabClientes[pos] = TabClientes[pos+1];
						TL--;
						
						gotoxy(47,17); printf ("Cliente Exluido!");
						getch();
					}
				}
				else
				{
					gotoxy(34,9); printf ("Exclua a Locacao do cliente para prosseguir!");
					getch();
				}

			}
			else
			{
				gotoxy(34,9); printf ("Nao ha clientes cadastrado com esse CPF!");
				getch();
			}
			
			LimparTela();
			gotoxy(34,7);printf ("Excluir outro cliente? [S/N]");
			resp = toupper(getch());
			
			if(resp == 'S')
			{
				LimparTela();
				if(TL==0)
				{
					gotoxy(41,7); printf ("* * * EXCLUIR CLIENTE * * *");
					gotoxy(41,9); printf ("Nao ha clientes cadastrados!");
					AuxCPF[0] = '\0';
					getch();
				}
				else
				{
					fflush(stdin);
					gotoxy(41,7); printf ("* * * EXCLUIR CLIENTE * * *");
					gotoxy(34,9); printf ("CPF: ");
					gets(AuxCPF);
					fflush(stdin);
				}
			}
			else
				AuxCPF[0] = '\0';
			
		}
	}
	else
	{
		gotoxy(41,7); printf ("* * * EXCLUIR CLIENTE * * *");
		gotoxy(41,9); printf ("Nao ha clientes cadastrados!");
		getch();
	}
	
}

//ALTERAR
void AlterarClientes(TpClientes TabClientes[TF], int TL)
{
	int pos;
	char AuxCPF[16], op, resp;
	
	LimparTela();
	
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * ALTERAR CLIENTE * * *");
		gotoxy(34,9); printf ("Digite o CPF de quem deseja alterar: ");
		gets(AuxCPF);
		fflush(stdin);
		
		pos = SequencialIndexada(TabClientes, TL, AuxCPF);
		
		if(pos==-1)
		{
			gotoxy(34,9); printf ("Nao ha clientes cadastrado com esse CPF!");
			getch();
		}
		else
		{
			while (AuxCPF[0] != '\0')
			{
				gotoxy(34,11); printf ("Nome: %s", TabClientes[pos].Nome);
				gotoxy(34,12); printf ("Telefone: %s", TabClientes[pos].Telefone);
					
				gotoxy(34,14); printf ("O que deseja alterar?");
				gotoxy(34,15); printf ("[A] CPF");
				gotoxy(34,16); printf ("[B] NOME");
				gotoxy(34,17); printf ("[C] TELEFONE");
				op = toupper(getch());
				
				LimparTela();
				
				switch(op)
				{
					case 'A':gotoxy(41,7); printf ("* * * ALTERAR CLIENTE * * *");
							gotoxy(34,10);printf ("Exclua o cliente e insira com o novo CPF!");
							getch();
							break;
					
					case 'B':gotoxy(43,7); printf ("* * * ALTERAR NOME * * *");
							gotoxy(34,9); printf ("Digite o novo Nome: ");
							gets(TabClientes[pos].Nome);
							gotoxy(47,12); printf ("Nome Alterado!");
							getch();
							break;
					
					case 'C':gotoxy(41,7); printf ("* * * ALTERAR TELEFONE * * *");
							gotoxy(34,9); printf ("Digite o novo telefone: ");
							gets(TabClientes[pos].Telefone);
							gotoxy(47,12); printf ("Telefone Alterado!");
							getch();
							break;
				}
				
				LimparTela();
				fflush(stdin);
				gotoxy(34,7);printf ("Alterar outro cliente? [S/N]");
				resp = toupper(getch());
				
				if(resp=='S')
				{
					LimparTela();
					gotoxy(41,7); printf ("* * * ALTERAR CLIENTE * * *");
					gotoxy(34,9); printf ("Digite o CPF de quem deseja alterar: ");
					gets(AuxCPF);
					fflush(stdin);
				}
				else
					AuxCPF[0] = '\0';
			}
		}			
	}
	else
	{	
		gotoxy(41,7); printf ("* * * ALTERAR CLIENTE * * *");
		gotoxy(41,9); printf ("Nao ha clientes cadastrados!");
		getch();
	}
}

//LISTAGEM
void ListagemClientes(TpClientes TabClientes[TF], int TL)
{
	int i, linha;
	LimparTela();
	
	if (TL>0)
	{
		
		gotoxy(41,7); printf ("* * * LISTAR CLIENTES * * *");
		gotoxy(39,9); printf ("CPF:");
		gotoxy(52,9); printf ("Nome:");
		gotoxy(67,9); printf ("Telefone:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,10); printf("%c",196);
	    }
		
		for (i=0,linha=11;i<TL;i++,linha++)
		{
			if(linha!=22)
			{
				gotoxy(34,linha); printf ("%s", TabClientes[i].CPF);
				gotoxy(52,linha); printf ("%s", TabClientes[i].Nome);
				gotoxy(64,linha); printf ("%s", TabClientes[i].Telefone);
			}
			else
			{
				char op;
				
				gotoxy(61,23); printf("[P]Proxima Pagina");
				op = toupper(getch());
				fflush(stdin);
				
				if(op=='P')
				{
					LimparTela2(11);
					gotoxy(34,11); printf ("%s", TabClientes[i].CPF);
					gotoxy(52,11); printf ("%s", TabClientes[i].Nome);
					gotoxy(64,11); printf ("%s", TabClientes[i].Telefone);
				}
				else
					i=TF;
					
				linha = 10;
			}
		}
		getch();
	}
	else
	{
		gotoxy(41,7); printf ("* * * LISTAR CLIENTES * * *");
		gotoxy(41,9); printf ("Nao ha clientes cadastrados!");
		getch();
	}

}

//-------------------------CARROS--------------------------

 
void SelectionSort(TpCarros TabCarros[TF], int TL)
{
	TpCarros aux;
	
	int maior, pos;
	
	while(TL>0)
	{
		pos=0;
		maior = TabCarros[0].Cod;
		
		for(int i=0;i<TL;i++)
			if(maior<TabCarros[i].Cod)
			{
				maior = TabCarros[i].Cod;
				pos = i;
			}
		
		if(pos<TL-1)
		{
			aux = TabCarros[pos];
			TabCarros[pos] = TabCarros[TL-1];
			TabCarros[TL-1] = aux;
		}
		 TL--;
	}
}

void BubbleSort(TpCarros TabCarros[TF], int TL)
{
	TpCarros Aux;
	
	while(TL>1)
	{
		for(int i=0;i<TL-1;i++)
			if(stricmp(TabCarros[i].Modelo,TabCarros[i+1].Modelo)>0)
			{
				Aux = TabCarros[i];
				TabCarros[i] = TabCarros[i+1];
				TabCarros[i+1] = Aux;
			}
			TL--;
	}
}

 
//CADASTRO
void CadCarro(TpCarros TabCarros[TF], int &TL)
{
	int CodCarro, pos;
	char resp;
	LimparTela();
	
	gotoxy(41,7); printf ("* * * CADASTRAR CARRO * * *");
	gotoxy(34,9); printf ("Codigo Carro: ");
	scanf ("%d", &CodCarro);
	fflush(stdin);
	
	while(TL<TF && CodCarro > 0)
	{
		pos = BuscaSentinela(TabCarros,TL,CodCarro);
		
		if(pos == -1)
		{
			
			TabCarros[TL].Cod = CodCarro;
		
			gotoxy(34,10); printf ("Modelo: ");
			gets(TabCarros[TL].Modelo);
			fflush(stdin);
			
			if(TabCarros[TL].Modelo[0] == '\0')
			{
				gotoxy(42,10); printf ("Nao Cad!");
				strcpy(TabCarros[TL].Modelo, "Nao Cad!");
			}
		
			gotoxy(34,11);printf ("Categoria: ");
			gets(TabCarros[TL].Categoria);
			fflush(stdin);
			
			if(TabCarros[TL].Categoria[0] == '\0')
			{
				gotoxy(45,11); printf ("Nao Cad!");
				strcpy(TabCarros[TL].Categoria, "Nao Cad!");
			}
			
			gotoxy(34,12);printf ("Valor Diaria: ");
			scanf ("%f", &TabCarros[TL].PrecoDiaria);
			fflush(stdin);
			
			while(TabCarros[TL].PrecoDiaria < 0)
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * CADASTRAR CARRO * * *");
				gotoxy(34,9); printf ("Digite um valor maior ou igual a 0! ");
				gotoxy(34,10);printf ("Valor Diaria: ");
				scanf ("%f", &TabCarros[TL].PrecoDiaria);
			}
			
			TL++;
			
			fflush(stdin);
			gotoxy(47,17); printf ("Carro Cadastrado!");
			getch();
			fflush(stdin);
			
			
			LimparTela();
			gotoxy(34,7); printf ("Cadastrar novo carro? [S/N]");
			resp = toupper(getch());
			
			if(resp == 'S')
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * CADASTRAR CARRO * * *");
				gotoxy(34,9); printf ("Codigo Carro: ");
				scanf ("%d", &CodCarro);
				fflush(stdin);
			}
			else
				CodCarro = 0;
							
		}
		else
		{
			gotoxy(34,9); printf ("Esse codigo ja esta cadastrado!");
			getch();
			
			LimparTela();
			
			gotoxy(34,7); printf ("Cadastrar novo carro? [S/N]");
			resp = toupper(getch());
			
			if(resp == 'S')
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * CADASTRAR CARRO * * *");
				gotoxy(34,9); printf ("Codigo Carro: ");
				scanf ("%d", &CodCarro);
				fflush(stdin);
			}
			else
				CodCarro = 0;
		}
	}
	if(TL==TF)
	{
		gotoxy(47,17); printf ("Ja cadastrou o maximo de carros!");
	}
	
	SelectionSort(TabCarros, TL);
}

//Exclusão
void ExclusaoCarros(TpCarros TabCarros[TF], int &TL, TpLocacoes TabLocacao[TF], int TLLocacao)
{
	int pos, posLocacao, CodCarro;
	char resp;
	
	LimparTela();
	
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * EXCLUIR CARRO * * *");
		gotoxy(34,9); printf ("Codigo Carro: ");
		scanf("%d", &CodCarro);
		fflush(stdin);
		
		while(CodCarro > 0)
		{	
			pos = BuscaBinariaCod(TabCarros,TL,CodCarro);
			
			if(pos>=0)
			{

				posLocacao = BuscaCodLocacao(TabLocacao,TLLocacao,CodCarro);
				
				if(posLocacao == -1)
				{
					gotoxy(34,11); printf ("Modelo: %s", TabCarros[pos].Modelo);
					gotoxy(34,12); printf ("Categoria: %s", TabCarros[pos].Categoria);
					gotoxy(34,13); printf ("Valor Diaria: R$ %.2f", TabCarros[pos].PrecoDiaria);
					
					gotoxy(34,15); printf ("Deseja exluir? [S/N]");
					resp = toupper(getch());
					
					if(resp=='S')
					{
						for (pos=pos;pos<TL-1;pos++)
							TabCarros[pos] = TabCarros[pos+1];
						TL--;
					
						gotoxy(47,17); printf ("Carro Exluido!");
						getch();
					}
				}
				else
				{
					gotoxy(34,9); printf ("Exclua a Locacao do carro para prosseguir!");
					getch();
				}
			}
			else
			{
				gotoxy(34,9); printf ("Nao ha carros cadastrado com esse codigo!");
				getch();
			}
			
		
			
			LimparTela();
			gotoxy(34,7);printf ("Excluir outro carro? [S/N]");
			resp = toupper(getch());
			
			
			if(resp == 'S')
			{
				LimparTela();
				if(TL==0)
				{
					gotoxy(41,7); printf ("* * * EXCLUIR CARRO * * *");
					gotoxy(41,9); printf ("Nao ha carros cadastrados!");
					CodCarro = 0;
					getch();
				}
				else
				{
					fflush(stdin);
					gotoxy(41,7); printf ("* * * EXCLUIR CARRO * * *");
					gotoxy(34,9); printf ("Codigo Carro: ");
					scanf("%d", &CodCarro);
					fflush(stdin);
				}
			}
			else
				CodCarro = 0;
		}
	}
	else
	{
		gotoxy(41,7); printf ("* * * EXCLUIR CARRO * * *");
		gotoxy(41,9); printf ("Nao ha carros cadastrados!");
		getch();
	}
	
}

//ALTERAR
void AlterarCarros(TpCarros TabCarros[TF], int TL, TpLocacoes TabLocacao[TF], int TLLocacao)
{
	int pos, CodCarro;
	float AuxValor;
	char op, resp;
	
	LimparTela();
	
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * ALTERAR CARRO * * *");
		gotoxy(34,9); printf ("Digite o cod do carro que deseja alterar: ");
		scanf("%d", &CodCarro);
		fflush(stdin);
		
		pos = BuscaSentinela(TabCarros, TL, CodCarro);
		
		if(pos==-1)
		{
			LimparTela();
			gotoxy(41,7); printf ("* * * ALTERAR CODIGO * * *");
			gotoxy(34,9); printf ("Nao ha carros cadastrado com esse codigo!");
			getch();
		}
		else
		{
			while (CodCarro > 0)
			{
				gotoxy(34,11); printf ("Modelo: %s", TabCarros[pos].Modelo);
				gotoxy(34,12); printf ("Categoria: %s", TabCarros[pos].Categoria);
				gotoxy(34,13); printf ("Preco Diaria: R$ %.2f", TabCarros[pos].PrecoDiaria);
					
				gotoxy(34,15); printf ("O que deseja alterar?");
				gotoxy(34,16); printf ("[A] CODIGO");
				gotoxy(34,17); printf ("[B] MODELO");
				gotoxy(34,18); printf ("[C] CATEGORIA");
				gotoxy(34,19); printf ("[D] PRECO DIARIA");
				op = toupper(getch());
				
				LimparTela();
				
				switch(op)
				{
					case 'A':gotoxy(41,7); printf ("* * * ALTERAR CODIGO * * *");
							gotoxy(34,10);printf ("Exclua o carro e insira com o novo codigo!");
							getch();
							break;
					
					case 'B':gotoxy(43,7); printf ("* * * ALTERAR MODELO * * *");
							gotoxy(34,9); printf ("Digite o novo Modelo: ");
							gets(TabCarros[pos].Modelo);
							gotoxy(47,12); printf ("Modelo Alterado!");
							getch();
							break;
					
					case 'C':gotoxy(41,7); printf ("* * * ALTERAR CATEGORIA * * *");
							gotoxy(34,9); printf ("Digite a nova categoria: ");
							gets(TabCarros[pos].Categoria);
							gotoxy(47,12); printf ("Categoria Alterada!");
							getch();
							break;
							
					case 'D':gotoxy(41,7); printf ("* * * ALTERAR DIARIA * * *");
							gotoxy(34,9); printf ("Digite o novo Preco da Diaria: ");
							scanf("%f", &AuxValor);
							
							TabCarros[pos].PrecoDiaria = AuxValor;
							
							while(TabCarros[pos].PrecoDiaria < 0)
							{
								LimparTela();
								gotoxy(41,7); printf ("* * * ALTERAR DIARIA * * *");
								gotoxy(34,10); printf ("Digite um valor maior ou igual a 0! ");
								gotoxy(34,11);printf ("Valor Diaria: ");
								scanf("%f", &AuxValor);
								
								TabCarros[pos].PrecoDiaria = AuxValor;
							}
							
							for(int i=0;i<TL;i++)
								if(TabLocacao[i].CodCarroL == CodCarro)
									TabLocacao[i].ValorLocacao = AuxValor*TabLocacao[i].QtdeDias;
							
							gotoxy(47,13); printf ("Valor Alterado!");
							getch();
							break;
				}
				
				LimparTela();
				fflush(stdin);
				gotoxy(34,7);printf ("Alterar outro carro? [S/N]");
				resp = toupper(getch());
				
				if(resp=='S')
				{
					LimparTela();
					gotoxy(41,7); printf ("* * * ALTERAR CARRO * * *");
					gotoxy(34,9); printf ("Digite o cod do carro que deseja alterar: ");
					scanf("%d", &CodCarro);
					fflush(stdin);
				}
				else
					CodCarro = 0;
			}
		}			
	}
	else
	{	
		gotoxy(41,7); printf ("* * * ALTERAR CARRO * * *");
		gotoxy(41,9); printf ("Nao ha carros cadastrados!");
		getch();
	}
}

//Listagem
void ListagemCarros(TpCarros TabCarros[TF], int TL)
{
	int i, linha;
	LimparTela();
	
	if (TL>0)
	{
		
		gotoxy(41,7); printf ("* * * LISTAR CARROS * * *");
		gotoxy(33,9); printf ("Codigo:");
		gotoxy(41,9); printf ("Modelo:");
		gotoxy(52,9); printf ("Categoria:");
		gotoxy(65,9); printf ("Preco Diaria:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,10); printf("%c",196);
	    }
		
		for (i=0,linha=11;i<TL;i++,linha++)
		{
			if(linha!=22)
			{
				gotoxy(34,linha); printf ("%d", TabCarros[i].Cod);
				gotoxy(41,linha); printf ("%s", TabCarros[i].Modelo);
				gotoxy(52,linha); printf ("%s", TabCarros[i].Categoria);
				gotoxy(68,linha); printf ("R$ %.2f", TabCarros[i].PrecoDiaria);
			}
			else
			{
				char op;
				
				gotoxy(61,23); printf("[P]Proxima Pagina");
				op = toupper(getch());
				fflush(stdin);
				
				if(op=='P')
				{
					LimparTela2(11);
					gotoxy(34,11); printf ("%d", TabCarros[i].Cod);
					gotoxy(41,11); printf ("%s", TabCarros[i].Modelo);
					gotoxy(52,11); printf ("%s", TabCarros[i].Categoria);
					gotoxy(68,11); printf ("R$ %.2f", TabCarros[i].PrecoDiaria);
				}
				else
					i=TF;
					
				linha = 10;
			
			}
		}
		getch();
	}
	else
	{
		gotoxy(41,7); printf ("* * * LISTAR CARROS * * *");
		gotoxy(41,9); printf ("Nao ha carros cadastrados!");
		getch();
	}

}

void OrdenarCodSelection(TpCarros TabCarros[TF], int TL)
{
	LimparTela();
	if(TL>0)
	{
		SelectionSort(TabCarros, TL);
		
		gotoxy(41,7); printf ("* * * ORDENAR CODIGO * * *");
		gotoxy(41,9); printf ("Lista Ordenada por Codigo!");
		getch();
	}
	else
	{
		gotoxy(41,7); printf ("* * * ORDENAR CODIGO * * *");
		gotoxy(41,9); printf ("Nao ha carros cadastrados!");
		getch();
	}
}


//ORDENAR MODELO - BUBBLE SORT
void OrdenarModeloBubble(TpCarros TabCarros[TF], int TL)
{
	LimparTela();
	if(TL>0)
	{
		BubbleSort(TabCarros, TL);
		
		gotoxy(41,7); printf ("* * * ORDENAR MODELO * * *");
		gotoxy(41,9); printf ("Lista Ordenada por Modelo!");
		getch();
	}
	else
	{
		gotoxy(41,7); printf ("* * * ORDENAR MODELO * * *");
		gotoxy(41,9); printf ("Nao ha carros cadastrados!");
		getch();
	}
}

//-------------------------LOCAÇÃO--------------------------

void InserctionSortLocacao(TpLocacoes TabLocacao[TF], int TL)
{
	TpLocacoes Aux;
	
	while(TL>0 && stricmp(TabLocacao[TL].CPFL,TabLocacao[TL-1].CPFL) < 0)
	{
		Aux = TabLocacao[TL];
		TabLocacao[TL] = TabLocacao[TL-1];
		TabLocacao[TL-1] = Aux;
		TL--;
	}

}

int SequencialIndexadaLocacao(TpLocacoes TabLocacao[TF], int TL, char Elem[16])
{
	int pos=0;
	
	while(pos<TL && stricmp(TabLocacao[pos].CPFL,Elem) < 0)
		pos++;
	
	if (pos<TL && stricmp(TabLocacao[pos].CPFL,Elem)==0)
		return pos; //Achou
	else
		return -1; //Não Achou	
}

int BuscaBinariaCodLocacao(TpLocacoes TabLocacao[TF], int TL, int AuxCod)
{
	int inicio=0, meio, fim = TL-1;
	meio = fim/2;
	
	while(inicio<fim && TabLocacao[meio].CodCarroL != AuxCod)
	{
		if(TabLocacao[meio].CodCarroL<AuxCod)
			inicio = meio+1;
		else
			fim = meio-1;
		
		meio = (inicio+fim)/2;
	}
	if(TabLocacao[meio].CodCarroL == AuxCod)
		return meio;
	else
		return -1;
}

//CADASTRO
void CadLocacao(TpLocacoes TabLocacao[TF], TpCarros TabCarros[TF], TpClientes TabClientes[TF], int &TL, int TLCarros, int TLClientes)
{
	int AuxCod, pos;
	char AuxCPF[16], resp;
	
	LimparTela();
	gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
	gotoxy(34,9); printf ("CPF: ");
	gets(AuxCPF);
	fflush(stdin);
	
	while(TL<TF && AuxCPF[0] != '\0')
	{
		if(SequencialIndexada(TabClientes, TLClientes, AuxCPF)>=0)
		{
			gotoxy(34,10); printf ("Codigo Carro: ");
			scanf ("%d", &AuxCod);
			
			while(AuxCod>0)
			{
				
				pos = BuscaBinariaCod(TabCarros, TLCarros, AuxCod);
					
				if(pos>=0)
				{
						
					if(BuscaClienteEcod(TabLocacao, TL, AuxCPF, AuxCod) == -1)
					{
						strcpy(TabLocacao[TL].CPFL,AuxCPF);
						TabLocacao[TL].CodCarroL = AuxCod;
						
						gotoxy(34,11); printf ("Quantidade de dias: ");
						scanf ("%d", &TabLocacao[TL].QtdeDias);
							
						while (TabLocacao[TL].QtdeDias<=0)
						{
							gotoxy(34,11); printf ("Digite uma quantidade maior que 0!");
							scanf ("%d", &TabLocacao[TL].QtdeDias);
						}
							
						TabLocacao[TL].ValorLocacao = TabCarros[pos].PrecoDiaria * TabLocacao[TL].QtdeDias;
						gotoxy(34,12); printf ("Valor da Locacao: R$ %.2f", TabLocacao[TL].ValorLocacao);
						
						gotoxy(47,17); printf ("Locacao Cadastrada!");
						getch();
						fflush(stdin);
						
						InserctionSortLocacao(TabLocacao,TL);
						TL++;
						
						LimparTela();
						gotoxy(34,7); printf ("Cadastrar nova Locacao? [S/N]");
						resp = toupper(getch());
						
						if(resp == 'S')
						{
							LimparTela();
							gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
							gotoxy(34,9); printf ("CPF: ");
							gets(AuxCPF);
							fflush(stdin);
							AuxCod = 0;
						}
						else
							AuxCPF[0] = '\0';
							
							
						AuxCod = 0;
					}
					else
					{
						LimparTela();
						gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
						gotoxy(41,9); printf ("Essa Locacao Ja Existe!");
						getch();
						fflush(stdin);
						
						LimparTela();
						gotoxy(34,7); printf ("Cadastrar nova Locacao? [S/N]");
						resp = toupper(getch());
						
						if(resp == 'S')
						{
							LimparTela();
							gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
							gotoxy(34,9); printf ("CPF: ");
							gets(AuxCPF);
							fflush(stdin);
							AuxCod = 0;
						}
						else
							AuxCPF[0] = '\0';
						
							
						AuxCod = 0;
					}
							
				}
				else
				{
					LimparTela();
					gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
					gotoxy(41,9); printf ("O Carro nao esta cadastrado!");
					getch();
					fflush(stdin);
					
					AuxCod = 0;
					AuxCPF[0] = '\0';
					LimparTela();

				}
			}
		}
		else
		{
			LimparTela();
			gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
			gotoxy(41,9); printf ("O Cliente nao esta cadastrado!");
			getch();
			AuxCPF[0] = '\0';
		}
	}
	if(TL==TF)
	{
		gotoxy(47,17); printf ("Ja cadastrou o maximo de Locacoes!");
	}
	
}


//EXCLUSÃO
void ExclusaoLocacao(TpLocacoes TabLocacao[TF], int &TL)
{
	int AuxCod, pos;
	char AuxCPF[16], resp;
	
	LimparTela();
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
		gotoxy(34,9); printf ("CPF: ");
		gets(AuxCPF);
		fflush(stdin);
		
		while (AuxCPF[0] != '\0')
		{
			pos = BuscaBinariaCPF(TabLocacao, TL, AuxCPF);
			
			if(pos>=0)
			{
				gotoxy(34,10); printf ("Codigo Carro: ");
				scanf ("%d", &AuxCod);
				
				while(AuxCod>0)
				{
											
					if(BuscaExaustivaLocacao(TabLocacao, TL, AuxCod) >= 0)
					{
						pos = BuscaClienteEcod(TabLocacao, TL, AuxCPF, AuxCod);
						
						if(pos >= 0)
						{
							gotoxy(34,11); printf ("Quantidade de dias: %d", TabLocacao[pos].QtdeDias);
							gotoxy(34,12); printf ("Valor da Locacao: R$ %.2f", TabLocacao[pos].ValorLocacao);
							
							gotoxy(34,14); printf ("Deseja exluir? [S/N]");
							resp = toupper(getch());
				
							if(resp=='S')
							{
								for (pos=pos;pos<TL-1;pos++)
									TabLocacao[pos] = TabLocacao[pos+1];
								TL--;
							
								gotoxy(47,17); printf ("Locacao Exluida!");
								getch();
							}
							
							
							LimparTela();
							gotoxy(34,7);printf ("Excluir outra Locacao? [S/N]");
							resp = toupper(getch());
							
							if(resp == 'S')
							{
								LimparTela();
								if(TL==0)
								{
									gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
									gotoxy(41,9); printf ("Nao ha Locacoes cadastradas!");
									AuxCPF[0] = '\0';
									getch();
								}
								else
								{
									fflush(stdin);
									gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
									gotoxy(34,9); printf ("CPF: ");
									gets(AuxCPF);
									fflush(stdin);
								}

							}
							else
								AuxCPF[0] = '\0';
							

								
							AuxCod = 0;
						}
						else
						{
							LimparTela();
							gotoxy(41,7); printf ("* * * CADASTRAR LOCACOES * * *");
							gotoxy(41,9); printf ("Essa Locacao nao esta cadastrada!");
							getch();
							fflush(stdin);
							
							LimparTela();
							gotoxy(34,7);printf ("Excluir outra Locacao? [S/N]");
							resp = toupper(getch());
							
							if(resp == 'S')
							{
								LimparTela();
								if(TL==0)
								{
									gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
									gotoxy(41,9); printf ("Nao ha Locacoes cadastradas!");
									AuxCPF[0] = '\0';
									getch();
								}
								else
								{
									fflush(stdin);
									gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
									gotoxy(34,9); printf ("CPF: ");
									gets(AuxCPF);
									fflush(stdin);
								}
							}
							else
								AuxCPF[0] = '\0';
				
								
							AuxCod = 0;
						}
								
					}
					else
					{
						LimparTela();
						gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
						gotoxy(34,9); printf ("Nao ha Locacoes cadastradas com esse codigo!");
						getch();
						fflush(stdin);
						
						AuxCPF[0] = '\0';
						AuxCod = 0;
					}
				}
			}
			else
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
				gotoxy(34,9); printf ("Nao ha Locacoes cadastradas com esse CPF!");
				getch();
				AuxCPF[0] = '\0';
	
			}
		}	
	}
	else
	{
		gotoxy(41,7); printf ("* * * EXCLUIR LOCACOES * * *");
		gotoxy(41,9); printf ("Nao ha Locacoes cadastradas!");
		getch();
	}	
	
}

//ALTERAR
void AlterarLocacao(TpLocacoes TabLocacao[TF], int TL)
{
	int pos, AuxCod;
	char AuxCPF[16], op, resp;
	
	LimparTela();
	
	if(TL>0)
	{
		gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
		gotoxy(34,9); printf ("Digite o CPF: ");
		gets(AuxCPF);
		fflush(stdin);
		
		while (AuxCPF[0] != '\0')
		{	
			pos = SequencialIndexadaLocacao(TabLocacao, TL, AuxCPF);
			
			if(pos>=0)
			{
				gotoxy(34,10); printf ("Codigo Carro: ");
				scanf ("%d", &AuxCod);
				
				while(AuxCod > 0)
				{
					if(BuscaExaustivaLocacao(TabLocacao, TL, AuxCod) >= 0)
					{
						pos = BuscaClienteEcod(TabLocacao, TL, AuxCPF, AuxCod);
						
						if(pos >= 0)
						{
							gotoxy(34,11); printf ("QUANT. DIAS: %d", TabLocacao[pos].QtdeDias);
							gotoxy(34,12); printf ("VALOR LOCACAO: R$ %.2f", TabLocacao[pos].ValorLocacao);
									
							gotoxy(34,14); printf ("O que deseja alterar?");
							gotoxy(34,15); printf ("[A] CPF");
							gotoxy(34,16); printf ("[B] CODIGO CARRO");
							gotoxy(34,17); printf ("[C] QUANT. DIAS");
							gotoxy(34,18); printf ("[D] VALOR LOCACAO");
							op = toupper(getch());
								
							LimparTela();
								
							switch(op)
							{
								case 'A':gotoxy(41,7); printf ("* * * ALTERAR CLIENTE * * *");
										gotoxy(34,10);printf ("Exclua a Locacao e insira com o novo CPF!");
										getch();
										break;
								
								case 'B':gotoxy(43,7); printf ("* * * ALTERAR CODIGO * * *");
										gotoxy(34,10);printf ("Exclua a Locacao e insira com o novo Codigo!");
										getch();
										break;
										
									
								case 'C':gotoxy(41,7); printf ("* * * ALTERAR DIAS * * *");
										gotoxy(34,9); printf ("Digite a nova quant. de dias: ");
										scanf("%d", &TabLocacao[pos].QtdeDias);
										gotoxy(47,12); printf ("Qtde de dias alterado!");
										getch();
										break;
										
								case 'D':gotoxy(41,7); printf ("* * * ALTERAR VALOR * * *");
										gotoxy(34,10);printf ("Altere o Preco da Diaria do Carro!");
										getch();
										break;
							}
								
							LimparTela();
							fflush(stdin);
							gotoxy(34,7);printf ("Alterar outra Locacao? [S/N]");
							resp = toupper(getch());
								
							if(resp=='S')
							{
								LimparTela();
								gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
								gotoxy(34,9); printf ("Digite o CPF de quem deseja alterar: ");
								gotoxy(34,10); gets(AuxCPF);
								fflush(stdin);
							}
							else
								AuxCPF[0] = '\0';
							
							AuxCod =0;
						}
						else
						{
							LimparTela();
							gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
							gotoxy(41,9); printf ("Essa Locacao nao esta cadastrada!");
							getch();
							fflush(stdin);
							
							LimparTela();
							gotoxy(34,7);printf ("Alterar outra Locacao? [S/N]");
							resp = toupper(getch());
							
							if(resp == 'S')
							{
								LimparTela();
								fflush(stdin);
								gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
								gotoxy(34,9); printf ("CPF: ");
								gets(AuxCPF);
								fflush(stdin);
							}
							else
								AuxCPF[0] = '\0';
				
							AuxCod = 0;
						}
					}
					else
					{
						LimparTela();
						gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
						gotoxy(34,9); printf ("Nao ha Locacoes com esse CPF e Codigo!");
						getch();
						fflush(stdin);
						
						AuxCPF[0] = '\0';
						AuxCod = 0;
					}
				}
			}
			else
			{
				LimparTela();
				gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
				gotoxy(34,9); printf ("Nao ha Locacoes cadastradas com esse CPF!");
				getch();
				AuxCPF[0] = '\0';
			}	
		}
	}

	else
	{	
		gotoxy(41,7); printf ("* * * ALTERAR LOCACOES * * *");
		gotoxy(41,9); printf ("Nao ha Locacoes cadastradas!");
		getch();
	}
}


//LISTAGEM
void ListagemLocacao(TpLocacoes TabLocacao[TF], int TL)
{
	int i, linha;
	LimparTela();
	
	if (TL>0)
	{
		
		gotoxy(41,7); printf ("* * * LISTAR LOCACOES * * *");
		gotoxy(39,9); printf ("CPF:");
		gotoxy(51,9); printf ("Cod:");
		gotoxy(57,9); printf ("Qtde Dias:");
		gotoxy(70,9); printf ("Valor:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,10); printf("%c",196);
	    }
		
		for (i=0,linha=11;i<TL;i++,linha++)
		{
			if(linha!=22)
			{
				gotoxy(34,linha); printf ("%s", TabLocacao[i].CPFL);
				gotoxy(51,linha); printf ("%d", TabLocacao[i].CodCarroL);
				gotoxy(60,linha); printf ("%d", TabLocacao[i].QtdeDias);
				gotoxy(68,linha); printf ("R$ %.2f", TabLocacao[i].ValorLocacao);
			}
			else
			{
				char op;
				
				gotoxy(61,23); printf("[P]Proxima Pagina");
				op = toupper(getch());
				fflush(stdin);
				
				if(op=='P')
				{
					LimparTela2(11);
					gotoxy(34,linha); printf ("%s", TabLocacao[i].CPFL);
					gotoxy(51,linha); printf ("%d", TabLocacao[i].CodCarroL);
					gotoxy(60,linha); printf ("%d", TabLocacao[i].QtdeDias);
					gotoxy(68,linha); printf ("R$ %.2f", TabLocacao[i].ValorLocacao);
				}
				else
					i=TF;
					
				linha = 10;
			}
		}
		getch();
	}
	else
	{
		gotoxy(41,7); printf ("* * * LISTAR LOCACOES * * *");
		gotoxy(41,9); printf ("Nao ha Locacoes cadastradas!");
		getch();
	}
}

//-------------------------RELATÓRIOS--------------------------

void RelaA(TpClientes TabClientes[TF], int TLClientes, TpLocacoes TabLocacao[TF], int TLLocacao)
{
    LimparTela();
    
	if(TLClientes > 0 && TLLocacao > 0)
	{
	    gotoxy(35, 7); printf("* * * CLIENTES COM MAIS DE 3 LOCACOES * * *");
	
	    gotoxy(39,9); printf("CPF:");
	    gotoxy(52,9); printf("Nome:");
	    gotoxy(67,9); printf("Telefone:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,10); printf("%c",196);
	    }
	
		int linha=11, achou=0;
		char op;
		
		for(int i=0;i<TLClientes;i++)
		{
			int cont = 0;
			for(int j=0;j<TLLocacao;j++)
				if(stricmp(TabClientes[i].CPF,TabLocacao[j].CPFL)==0) 
					cont++;
			
			if(cont>3)
			{
				if(linha!=22)
				{
					gotoxy(34, linha); printf("%s", TabClientes[i].CPF);
			        gotoxy(52, linha); printf("%s", TabClientes[i].Nome);
			        gotoxy(64, linha); printf("%s", TabClientes[i].Telefone);
			        linha++;
			        achou++;
				}
				else
				{
					gotoxy(61,23); printf("[P]Proxima Pagina");
					op = toupper(getch());
					fflush(stdin);
					
					if(op == 'P')
					{
						LimparTela2(11);
						linha=11;
						gotoxy(34, linha); printf("%s", TabClientes[i].CPF);
				        gotoxy(52, linha); printf("%s", TabClientes[i].Nome);
				        gotoxy(64, linha); printf("%s", TabClientes[i].Telefone);
				        linha++;
				        achou++;
					}
				}
			}
		}
		if(achou==0)
		{
			gotoxy(39, 12); printf("Nenhum cliente encontrado!");
		}

	    getch();
	}
	else
	{
		LimparTela();
		gotoxy(37, 12); printf("Nao ha dados suficientes para exibir");
		getch();
	}
}

void RelaB(TpCarros TabCarros[TF], int TL)
{
	int achou=0,linha=13;
    char categoria[20], op;

    LimparTela();
    gotoxy(38,7); printf("* * * CARROS POR CATEGORIA * * *");

    gotoxy(34,9); printf("Digite a categoria que deseja buscar: ");
    gets(categoria);
    fflush(stdin);
    
	while(categoria[0]!='\0')
	{
	    gotoxy(33,11); printf("Codigo:");
	    gotoxy(50,11); printf("Modelo:");
	    gotoxy(65,11); printf("Preco Diaria:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,12); printf("%c",196);
	    }
	
	    for (int i=0;i<TL;i++)
	        if (stricmp(TabCarros[i].Categoria,categoria) == 0)
	        {
	        	if(linha!=22)
	        	{
		            gotoxy(34, linha); printf("%d", TabCarros[i].Cod);
		            gotoxy(50, linha); printf("%s", TabCarros[i].Modelo);
		            gotoxy(68, linha); printf("R$ %.2f", TabCarros[i].PrecoDiaria);
		            linha++;
		            achou++;
	        	}
	        	else
	        	{
	        		gotoxy(61,23); printf("[P]Proxima Pagina");
					op = toupper(getch());
					fflush(stdin);
					
					if(op == 'P')
					{
						LimparTela2(13);
						linha=13;
			            gotoxy(34, linha); printf("%d", TabCarros[i].Cod);
			            gotoxy(50, linha); printf("%s", TabCarros[i].Modelo);
			            gotoxy(68, linha); printf("R$ %.2f", TabCarros[i].PrecoDiaria);
			            linha++;
			            achou++;
		      		}
	        	}
	        }
	    
	    if (achou == 0)
	    {
	        gotoxy(34,14); printf("Nenhum carro encontrado para esta categoria!");
	    }
	
	    getch();
	    categoria[0] = '\0';
	}
}

void RelaC(TpLocacoes TabLocacao[TF], int TL)
{
	int achou=0, linha=13;
	float valor;
	char op;
	
	LimparTela();
    gotoxy(38,7); printf("* * * LOCACOES POR LIMITE * * *");
    gotoxy(34,9); printf("Digite o valor limite: ");
    scanf("%f", &valor);
    
    while(valor>0)
    {
    	gotoxy(38,11); printf("CPF:");
		gotoxy(49,11); printf("Codigo:");
		gotoxy(58,11); printf("Dias:");
		gotoxy(65,11); printf("Preco Diaria:");
	    for(int col=33;col<78;col++)
	    {
	    	gotoxy(col,12); printf("%c",196);
	    }
		
    	for(int i=0;i<TL;i++)
    		if(TabLocacao[i].ValorLocacao>valor)
    		{
    			if(linha!=22)
    			{
    				gotoxy(33, linha); printf("%s", TabLocacao[i].CPFL);
		            gotoxy(51, linha); printf("%d", TabLocacao[i].CodCarroL);
		            gotoxy(59, linha); printf("%d", TabLocacao[i].QtdeDias);
		            gotoxy(68, linha); printf("R$ %.2f", TabLocacao[i].ValorLocacao);
		            achou++;
		            linha++;
    			}
				else
				{
					gotoxy(61,23); printf("[P]Proxima Pagina");
					op = toupper(getch());
					fflush(stdin);
					
					if(op == 'P')
					{
						LimparTela2(13);
						linha=13;
						gotoxy(33, linha); printf("%s", TabLocacao[i].CPFL);
			            gotoxy(51, linha); printf("%d", TabLocacao[i].CodCarroL);
			            gotoxy(59, linha); printf("%d", TabLocacao[i].QtdeDias);
			            gotoxy(68, linha); printf("R$ %.2f", TabLocacao[i].ValorLocacao);
			            achou++;
			            linha++;
					}
				}
    		}
    		
    	if(achou==0)
    	{
    		gotoxy(34,14); printf("Nenhuma Locacao tem um valor maior!");
    	}
    	
    	getch();
    	valor=0;
    }
}

void RelaD(TpClientes TabClientes[TF], TpCarros TabCarros[TF], TpLocacoes TabLocacao[TF], int TLCliente, int TLCarro, int TLLocacao)
{
	LimparTela();
	gotoxy(41, 7); printf("* * * Relatorio Geral * * *");
	for(int col=33;col<78;col++)
	{
	    gotoxy(col,9); printf("%c",196);
	}
	
	char resp;

	for(int j=0;j<TLLocacao;j++)
	{
		int posCod, posCPF;
			
		posCPF = SequencialIndexada(TabClientes,TLCliente,TabLocacao[j].CPFL);
			
		gotoxy(33,10); printf("Nome: %s",TabClientes[posCPF].Nome);
		gotoxy(33,11); printf("CPF: %s",TabLocacao[j].CPFL);
		gotoxy(54,11); printf("Telefone: %s",TabClientes[posCPF].Telefone);
			
		gotoxy(33,13); printf("Cod Carro: %d",TabLocacao[j].CodCarroL);
			
		posCod = BuscaExaustiva(TabCarros,TLCarro,TabLocacao[j].CodCarroL);
			
		gotoxy(33,14); printf("Modelo: %s", TabCarros[posCod].Modelo);
		gotoxy(50,14); printf("Categoria: %s", TabCarros[posCod].Categoria);
		gotoxy(69,14); printf("R$:%.2f", TabCarros[posCod].PrecoDiaria);
		
		gotoxy(33,16); printf("Quant. de Dias: %d", TabLocacao[j].QtdeDias);
		gotoxy(53,16); printf("Valor Locacao: R$ %.2f", TabLocacao[j].ValorLocacao);
		gotoxy(61,22); printf("[P]Proxima Pagina");
			
			
		resp = toupper(getch());
		fflush(stdin);
			
		if(resp == 'P')
			LimparTela2(10);
		else
			j=TLLocacao;
	}
	gotoxy(44,13); printf("Relatorio Finalizado!");
	gotoxy(38,15); printf("Pressione qualquer tecla para sair.");
	getch();
}

int main (void)
{
	TpClientes TabClientes[TF];
	TpCarros TabCarros[TF];
	TpLocacoes TabLocacoes[TF];
	
	int TLCliente=0,TLCarro=0,TLLocacao=0;
	char op;
	
	Inicio();
	
	do
	{
		op = MenuEscolha();
		
		switch(op)
		{
		 	case 'A':
		 		do
		 		{
		 			op = MenuClientes();
		 			
		 			switch(op)
		 			{
		 				case 'A':CadCliente(TabClientes, TLCliente);
								 break;
							
						case 'B':ExclusaoClientes(TabClientes, TLCliente, TabLocacoes, TLLocacao);
								break;
						
						case 'C':AlterarClientes(TabClientes, TLCliente);
								break;
							
						case 'D':ListagemClientes(TabClientes, TLCliente);
								break;
		 			}
		 			
		 		}while(op!=27);
		 		break;
					
			case 'B':
				do{
				
					op = MenuCarros();
					
					switch(op)
					{
		 				case 'A':CadCarro(TabCarros, TLCarro);
								 break;
							
						case 'B':ExclusaoCarros(TabCarros, TLCarro, TabLocacoes, TLLocacao);
								break;
						
						case 'C':AlterarCarros(TabCarros, TLCarro, TabLocacoes, TLLocacao);
								break;
							
						case 'D':ListagemCarros(TabCarros, TLCarro);
								break;
								
		 				case 'E':OrdenarCodSelection(TabCarros, TLCarro);
								 break;
								 
		 				case 'F':OrdenarModeloBubble(TabCarros, TLCarro);
								 break;
					}
					
				}while(op!=27);
					break;
					
			case 'C':
					do
					{
						op = MenuLocacoes();
		 			
			 			switch(op)
			 			{
			 				case 'A':CadLocacao(TabLocacoes, TabCarros, TabClientes, TLLocacao, TLCarro, TLCliente);
									 break;
								
							case 'B':ExclusaoLocacao(TabLocacoes, TLLocacao);
									break;
							
							case 'C':AlterarLocacao(TabLocacoes, TLLocacao);
									break;
								
							case 'D':ListagemLocacao(TabLocacoes, TLLocacao);
									break;
			 			}
					}while(op!=27);
		 			break;
		 			
		 	case 'D':
					do
					{
						op = MenuRelatorios();
		 			
			 			switch(op)
			 			{
			 				case 'A':RelaA(TabClientes,TLCliente,TabLocacoes,TLLocacao);
									 break;
								
							case 'B':RelaB(TabCarros, TLCarro);
									break;
							
							case 'C':RelaC(TabLocacoes, TLLocacao);
									break;
								
							case 'D':RelaD(TabClientes, TabCarros, TabLocacoes,TLCliente,TLCarro,TLLocacao);
									break;
			 			}
					}while(op!=27);
		 			break;
		 		
		 	case 'E':
			 		InserirAutomatico(TabLocacoes, TabCarros, TabClientes, TLLocacao, TLCarro, TLCliente);
		 			break;
		 		
		}
	}while(op!=13);

		
	

	
	return 0;
}
