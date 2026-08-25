//	JOAO GABRIEL PEREGO;
//	MATHEUS HENRIQUE APARECIDO MARTINS;
// 	PAULO TARSO SMERDELL TOFANELI;
//	VICTOR DE SOUZA MONTEIRO;

#include <stdio.h>
#include <conio2.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include<windows.h>

struct TPPESSOA{      //struct
 char nome[50],objetivo[50];
 float peso,altura;
 int idpessoa,status,idade;
};

struct TPATIVIDADE{			//struct
	char nomeexer[50],grupomuscular[20],aparelho[25];
	int idatividade,status;	
};

struct TPTREINO{		//struct;
 char divisaotreino;
 int idtreino,idpessoa,idatividade, status,series,repeticoes;
};
struct TPTABELA_INDICE {//struct busca indexada;
    int chave_id;
    int posicao_byte;
};


void MolduraInsta(int CI, int LI, int CF, int LF, int CorT, int CorF) // funcao de moldura; BY-VMOM
{
	int i;
	textcolor(CorT); // BLACK [0..10..14..15] WHITE 
	textbackground(CorF);   // 0..7
	gotoxy(CI,LI);
	printf("%c",201);
	
	gotoxy(CF,LI);
	printf("%c",187);
	
	gotoxy(CI,LF);
	printf("%c",200);
	
	gotoxy(CF,LF);
	printf("%c",188);
	
	//Linhas Horizontais
	for(i=CI+1; i<CF; i++)
	{
		gotoxy(i,LI);
		printf("%c",205);
		gotoxy(i,LF);
		printf("%c",205);
	}
	//Linhas Verticais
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


int BuscaExaustiva(FILE * PtrArq, int chave) //UMA BUSCA EXAUSIVA CLASSICA ;BY-VMOM
{
	TPATIVIDADE Atividade;
	
	rewind(PtrArq);
	
	fread(&Atividade, sizeof(TPATIVIDADE), 1, PtrArq);
	while( !feof(PtrArq) && (chave != Atividade.idatividade))
		fread(&Atividade, sizeof(TPATIVIDADE), 1, PtrArq);
	
	if( !feof(PtrArq))
		return ftell(PtrArq) - sizeof(TPATIVIDADE);
	else
		return -1;
}


void verifiarq(char nomearq[100]){		// VERIFICA SE O ARQUIVO JA EXISTE SE NAO CRIA ELE ;POR - JOAO GABRIEL PEREGO
	
	FILE*ArqPessoa;	
	
	ArqPessoa=fopen(nomearq,"rb");	
	if(ArqPessoa==NULL){
		
	  ArqPessoa=fopen(nomearq,"wb");
	  printf("ARQUIVO CRIADO \n");
	  fclose(ArqPessoa);
	 
	  Sleep(1000);
	}
}


void menu(char &op){			// isso aqui é o MENU INICIAL; POR - JOAO GABRIEL PEREGO
	
	MolduraInsta(25,1,76,3,7,0);
	gotoxy(31,2);
	printf("------ ACADEMIA DEUSES DO OLIMPO ------");

	MolduraInsta(20,4,80,25,7,0);

	gotoxy(37,9);
	printf("[A] - PARA ALUNOS");

	gotoxy(37,11);
	printf("[B] - PARA ATIVIDADES");

	gotoxy(37,13);
	printf("[C] - PARA TREINOS");

	gotoxy(37,15);
	printf("[ESC] - PARA SAIR");

	gotoxy(37,20);
	printf("OPCAO: ");

	op=toupper(getche());
	system("cls");
}


int buscabin(FILE*ArqPessoa,int IDpessoa){		// busca binaria para achar ID na struct TPPESSOA; POR - JOAO GABRIEL PEREGO
	TPPESSOA aux;
	
	int inicio=0,meio,fim,tamanho,total; 
	
	fseek(ArqPessoa,0,SEEK_END);
	tamanho=ftell(ArqPessoa);
	total=tamanho/sizeof(TPPESSOA);
	fim=total-1;
	meio=fim/2;
	
	int achou = 0; 


while (inicio <= fim && achou == 0) {
    
    meio = inicio + (fim - inicio) / 2;
    fseek(ArqPessoa, meio * sizeof(TPPESSOA), SEEK_SET);
    
    fread(&aux, sizeof(TPPESSOA), 1, ArqPessoa);
    
    
    if (aux.idpessoa == IDpessoa) {
        achou = 1; 
    } 
    else if (aux.idpessoa < IDpessoa) {
        inicio = meio + 1; 
    } 
    else {
        fim = meio - 1;    
    }
}

if (achou == 1) {
    return meio; 
} else {
    return -1;   
}
	
}


void inserirordenado(FILE*ArqPessoa){		//isso aqui é uma ordenação da struct TPPESSOA, pra ja inserir ordenado; POR - JOAO GABRIEL PEREGO
	
	TPPESSOA aux1,aux2;
	int final;
	
	fseek(ArqPessoa,0,SEEK_END);
	
	final=ftell(ArqPessoa)-sizeof(TPPESSOA);
	
	if(final<=0){
		return;
	}
	fseek(ArqPessoa,final,SEEK_SET);
	fread(&aux1,sizeof(TPPESSOA),1,ArqPessoa);
	fseek(ArqPessoa,final-sizeof(TPPESSOA),SEEK_SET);
	fread(&aux2,sizeof(TPPESSOA),1,ArqPessoa);
	
	while(final>0 &&  aux1.idpessoa<aux2.idpessoa){
		
		fseek(ArqPessoa,final-sizeof(TPPESSOA),SEEK_SET);
	    fwrite(&aux1,sizeof(TPPESSOA),1,ArqPessoa);
	    fseek(ArqPessoa,final,SEEK_SET);
	    fwrite(&aux2,sizeof(TPPESSOA),1,ArqPessoa);
	    final-=sizeof(TPPESSOA);
	    
	    if(final>0){
			fseek(ArqPessoa,final,SEEK_SET);
        	fread(&aux1,sizeof(TPPESSOA),1,ArqPessoa);
        	fseek(ArqPessoa,final-sizeof(TPPESSOA),SEEK_SET);
        	fread(&aux2,sizeof(TPPESSOA),1,ArqPessoa);
        }
	}
} 


void cadpessoas(){		//cadastro basiquinho de pesssoas; POR - JOAO GABRIEL PEREGO
	TPPESSOA auxp;
	
	int pos;
	
	char op;
	
	FILE*ArqPessoa=fopen("pessoas.DAT","rb+");
	
	do{

		system("cls");

		MolduraInsta(15,2,105,30,7,0);

		gotoxy(42,4);
		printf("CADASTRO DE ALUNOS");

		gotoxy(20,7);
		printf("DIGITE O NUMERO DE ID DA PESSOA (0 PARA SAIR): ");
		scanf("%d",&auxp.idpessoa);

       if(auxp.idpessoa>0){
       
		pos=buscabin(ArqPessoa,auxp.idpessoa);
	
		if(pos==-1){

			gotoxy(20,9);
			printf("DIGITE O NOME DO ALUNO(A): ");
			fflush(stdin);
			gets(auxp.nome);

			gotoxy(20,11);
			printf("DIGITE A IDADE DO ALUNO(A): ");
			scanf("%d",&auxp.idade);

			while(auxp.idade<5 || auxp.idade>115){
				
				gotoxy(20,13);
				printf("DIGITE UMA IDADE VALIDA:          ");
				gotoxy(46,13);
			    scanf("%d",&auxp.idade);
			}
			
			gotoxy(20,15);
			printf("DIGITE A ALTURA DO ALUNO: ");
			scanf("%f",&auxp.altura);

			while(auxp.altura<0.50 || auxp.altura>2.80){
				
				gotoxy(20,17);
				printf("DIGITE UMA ALTURA VALIDA:         ");
				gotoxy(47,17);
			    scanf("%f",&auxp.altura);
			}

			gotoxy(20,19);
			printf("DIGITE O PESO DO ALUNO(A): ");
			scanf("%f",&auxp.peso);

			while(auxp.peso<10 || auxp.peso>800){
				
				gotoxy(20,21);
				printf("DIGITE UM PESO VALIDO:            ");
				gotoxy(44,21);
			    scanf("%f",&auxp.peso);
			}

			gotoxy(20,23);
			printf("DIGITE QUAL O OBJETIVO DO ALUNO(A): ");
			fflush(stdin);
			gets(auxp.objetivo);

			auxp.status=1;

			gotoxy(20,25);
			printf("CONFIRMA O CADASTRO? [S/N] ");

			if(toupper(getche())=='S'){
				
				fseek(ArqPessoa,0,SEEK_END);
			 
				fwrite(&auxp,sizeof(TPPESSOA),1,ArqPessoa);
			 
				inserirordenado(ArqPessoa);

				gotoxy(20,27);
			 	printf("CADASTRO REALIZADO COM SUCESSO!");
			 
		    }else{

		    	gotoxy(20,27);
		       	printf("CADASTRO CANCELADO!");
		    }

		}else{

			gotoxy(20,13);
		 	printf("ESSE NUMERO DE ID JA ESTA CADASTRADO!");
		}
		 
		Sleep(1000);

		gotoxy(20,29);
     	printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");

	 	op=getche();
	 	
     }
     
	}while(auxp.idpessoa!=0 && op!=27);
	
	fclose(ArqPessoa);

	system("cls");
}


void exclusaologica(FILE*ArqPessoa,TPPESSOA aux,int pos){		//exclusão logica de pessoas; POR - JOAO GABRIEL PEREGO

	system("cls");

	MolduraInsta(20,5,100,22,7,0);

	gotoxy(42,7);
	printf("EXCLUSAO DE ALUNO");

	gotoxy(28,10);
	printf("ID: %d",aux.idpessoa);

	gotoxy(28,12);
	printf("NOME: %s",aux.nome);

	gotoxy(28,15);
	printf("CONFIRMA A EXCLUSAO? [S/N] ");

	if(toupper(getche())=='S'){

		aux.status=0;

		fseek(ArqPessoa,pos*sizeof(TPPESSOA),SEEK_SET);

		fwrite(&aux,sizeof(TPPESSOA),1,ArqPessoa);

		gotoxy(35,18);
		printf("ALUNO DESLIGADO COM SUCESSO!");

	}else{

	  	gotoxy(38,18);
	  	printf("EXCLUSAO CANCELADA!");
	}

	gotoxy(35,20);
	printf("PRESSIONE QUALQUER TECLA");

	getche();
}


void alterar(FILE*ArqPessoa,TPPESSOA aux,int pos){		// POR - JOAO GABRIEL PEREGO
	
	int cont=0;
	char op;

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	if(pos==-1){

		gotoxy(35,15);
     	printf("ALUNO NAO ENCONTRADO");

	}else{
	
		do{

			system("cls");

			MolduraInsta(15,2,105,30,7,0);

			gotoxy(44,4);
			printf("ALTERAR ALUNO");

			gotoxy(20,7);
			printf("ID: %d",aux.idpessoa);

		    gotoxy(20,9);
		    printf("NOME: %s",aux.nome);

		    gotoxy(20,11);
		    printf("IDADE: %d",aux.idade);

		    gotoxy(20,13);
		    printf("ALTURA: %.2f",aux.altura);

	        gotoxy(20,15);
	        printf("PESO: %.2f",aux.peso);

	        gotoxy(20,17);
	        printf("OBJETIVO: %s",aux.objetivo);

	        gotoxy(20,19);
	        printf("STATUS: %d",aux.status);

			gotoxy(60,7);
			printf("[A] ALTERAR NOME");

			gotoxy(60,9);
			printf("[B] ALTERAR IDADE");

			gotoxy(60,11);
			printf("[C] ALTERAR ALTURA");

			gotoxy(60,13);
			printf("[D] ALTERAR PESO");

			gotoxy(60,15);
			printf("[E] ALTERAR OBJETIVO");

			gotoxy(60,20);
			printf("OPCAO: ");

			op=toupper(getche());

			switch(op){

				case 'A':

					gotoxy(20,22);
					printf("DIGITE O NOVO NOME:                    ");

					gotoxy(43,22);
					fflush(stdin);
					gets(aux.nome);

					cont++;
				break;

				case 'B':

					gotoxy(20,22);
					printf("DIGITE A NOVA IDADE: ");

					scanf("%d",&aux.idade);

				  	while(aux.idade<5 || aux.idade>115){
				
			         	gotoxy(20,24);
			         	printf("DIGITE UMA IDADE VALIDA:              ");

			         	gotoxy(47,24);
			            scanf("%d",&aux.idade);
			        }

					cont++;
				break;

				case 'C':

				 	gotoxy(20,22);
				 	printf("DIGITE A NOVA ALTURA: ");

				 	scanf("%f",&aux.altura);

				 	while(aux.altura<0.50 || aux.altura>2.80){
				
				      	gotoxy(20,24);
				      	printf("DIGITE UMA ALTURA VALIDA:             ");

			          	gotoxy(48,24);
			          	scanf("%f",&aux.altura);
			       }

				 	cont++;
				break;

				case 'D':

				 	gotoxy(20,22);
				 	printf("DIGITE O NOVO PESO: ");

				 	scanf("%f",&aux.peso);

				 	while(aux.peso<10 || aux.peso>800){
				
			           	gotoxy(20,24);
			           	printf("DIGITE UM PESO VALIDO:                ");

			           	gotoxy(45,24);
			           	scanf("%f",&aux.peso);
			        }

				 	cont++;
				break;

				case 'E':

				 	gotoxy(20,22);
				 	printf("DIGITE O NOVO OBJETIVO:               ");

				 	gotoxy(47,22);

				 	fflush(stdin);
					gets(aux.objetivo);

					cont++;
				break;

				default:

				 	gotoxy(20,24);
				 	printf("NENHUMA DAS OPCOES FOI SELECIONADA");
				break;
			}

			gotoxy(20,27);
			printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");

			op=toupper(getche());

		}while(op!=27);

		if(cont>0){

			system("cls");

			MolduraInsta(15,2,105,30,7,0);

			gotoxy(42,4);
			printf("DADOS ALTERADOS");

			gotoxy(20,7);
			printf("ID: %d",aux.idpessoa);

			gotoxy(20,9);
			printf("NOME: %s",aux.nome);

			gotoxy(20,11);
			printf("IDADE: %d",aux.idade);

			gotoxy(20,13);
			printf("ALTURA: %.2f",aux.altura);

	    	gotoxy(20,15);
	    	printf("PESO: %.2f",aux.peso);

	    	gotoxy(20,17);
	    	printf("OBJETIVO: %s",aux.objetivo);

	    	gotoxy(20,19);
	    	printf("STATUS: %d",aux.status);

			gotoxy(20,23);
			printf("VOCE CONFIRMA AS ALTERACOES? [S/N] ");

			if(toupper(getche())=='S'){

				fseek(ArqPessoa,pos*sizeof(TPPESSOA),SEEK_SET);

				fwrite(&aux,sizeof(TPPESSOA),1,ArqPessoa);

				gotoxy(20,25);
				printf("ALTERACOES FEITAS COM SUCESSO!");

			}else{

		  		gotoxy(20,25);
		  		printf("ALTERACOES CANCELADAS!");
			}
     	}
	}
}


void lerexibir(int op){		//função ler e exibir, ela mostra umas paradas; POR - JOAO GABRIEL PEREGO
	
	TPPESSOA aux;
	
	int pos;
	
	FILE*ArqPessoa;
	
	ArqPessoa=fopen("pessoas.DAT","rb+");

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	gotoxy(36,5);
	printf("BUSCA DE ALUNOS");

	gotoxy(20,9);
	printf("DIGITE O ID DO ALUNO QUE DESEJA BUSCAR: ");

	fflush(stdin);
	scanf("%d",&aux.idpessoa);
	
	pos=buscabin(ArqPessoa,aux.idpessoa);
	
	if(pos==-1){

		gotoxy(35,15);
		printf("ALUNO NAO ENCONTRADO");

	}else{

		fseek(ArqPessoa,pos*sizeof(TPPESSOA),SEEK_SET);

		fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

		if(aux.status==1){

			gotoxy(20,13);
			printf("ID: %d",aux.idpessoa);

			gotoxy(20,15);
			printf("NOME: %s",aux.nome);

			gotoxy(20,17);
			printf("IDADE: %d",aux.idade);

			gotoxy(20,19);
			printf("ALTURA: %.2f",aux.altura);

	    	gotoxy(20,21);
	    	printf("PESO: %.2f",aux.peso);

	    	gotoxy(20,23);
	    	printf("OBJETIVO: %s",aux.objetivo);

	    	gotoxy(20,25);
	    	printf("STATUS: %d",aux.status);

	    }else{

	    	gotoxy(38,17);
	      	printf("ALUNO EXCLUIDO");
	    }
	    
		if(op==2){

	    	exclusaologica(ArqPessoa,aux,pos);

	    }else if(op==3 && aux.status==1){

	    	alterar(ArqPessoa,aux,pos);
	    }
	}

	gotoxy(35,28);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	fclose(ArqPessoa);

	system("cls");	
}


void relatorioal(){			//relatorio basiquinho de alunos naquele pique cachorro belga; POR - JOAO GABRIEL PEREGO

	TPPESSOA aux;

	int linha;

	FILE*ArqPessoa=fopen("pessoas.DAT","rb");

	system("cls");

	MolduraInsta(2,1,118,29,7,0);

	gotoxy(45,3);
	printf("RELATORIO DE ALUNOS");

	linha=6;

	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

	while(!feof(ArqPessoa)){

		if(aux.status==1){

			gotoxy(4,linha);
			printf("ID:%d",aux.idpessoa);

			gotoxy(15,linha);
			printf("NOME:%s",aux.nome);

			gotoxy(45,linha);
			printf("IDADE:%d",aux.idade);

			gotoxy(60,linha);
			printf("ALTURA:%.2f",aux.altura);

	    	gotoxy(80,linha);
	    	printf("PESO:%.2f",aux.peso);

	    	gotoxy(98,linha);
	    	printf("STATUS:%d",aux.status);

	    	linha++;

	    	gotoxy(15,linha);
	    	printf("OBJETIVO:%s",aux.objetivo);

	    	linha+=2;

	    	if(linha>=25){

	    		gotoxy(40,27);
	    		printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");

	    		getche();

	    		system("cls");

	    		MolduraInsta(2,1,118,29,7,0);

	    		gotoxy(45,3);
	    		printf("RELATORIO DE ALUNOS");

	    		linha=6;
			}
		}

	    fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);	
	}

	gotoxy(40,27);
	printf("FIM DO RELATORIO - PRESSIONE QUALQUER TECLA");

	getche();

	fclose(ArqPessoa);

	system("cls");	
}


void ativar(){		//ativar apenas  POR - JOAO GABRIEL PEREGO

	TPPESSOA AUX;
	
	int pos;
	
	FILE*ArqPessoa=fopen("pessoas.DAT","rb+");

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	gotoxy(43,4);
	printf("ATIVAR ALUNO");

	gotoxy(20,8);
	printf("DIGITE O ID DO ALUNO EXCLUIDO: ");

	scanf("%d",&AUX.idpessoa);
	
	pos=buscabin(ArqPessoa,AUX.idpessoa);

	if(pos==-1){

		gotoxy(35,15);
		printf("ALUNO NAO ENCONTRADO");

	}else{

		gotoxy(35,10);
		printf("ALUNO ENCONTRADO");

		fseek(ArqPessoa,pos*sizeof(TPPESSOA),SEEK_SET);

		fread(&AUX,sizeof(TPPESSOA),1,ArqPessoa);

		if(AUX.status==0){

			gotoxy(20,13);
			printf("ID: %d",AUX.idpessoa);

			gotoxy(20,15);
			printf("NOME: %s",AUX.nome);

			gotoxy(20,17);
			printf("IDADE: %d",AUX.idade);

			gotoxy(20,19);
			printf("ALTURA: %.2f",AUX.altura);

	    	gotoxy(20,21);
	    	printf("PESO: %.2f",AUX.peso);

	    	gotoxy(20,23);
	    	printf("OBJETIVO: %s",AUX.objetivo);

	    	gotoxy(20,25);
	    	printf("STATUS: %d",AUX.status);

	    	gotoxy(20,27);
	    	printf("DESEJA ATIVAR ESSE CADASTRO? [S/N] ");

         	if(toupper(getche())=='S'){

        	 	AUX.status=1;

        	 	fseek(ArqPessoa,pos*sizeof(TPPESSOA),SEEK_SET);

		     	fwrite(&AUX,sizeof(TPPESSOA),1,ArqPessoa);

		     	gotoxy(65,27);
		     	printf("CADASTRO ATIVADO!");

         	}else{

           		gotoxy(65,27);
           		printf("OPERACAO CANCELADA!");
			}

	  	}else{

	     	gotoxy(30,18);
	     	printf("ESSE ALUNO JA ESTA ATIVADO");
		}
	}

	gotoxy(38,29);
	printf("PRESSIONE QUALQUER TECLA");

	getche();
	 
	fclose(ArqPessoa);

	system("cls");	
}


void relatorioimc(){		//relatorio dos alunos por IMC; POR - JOAO GABRIEL PEREGO

	TPPESSOA aux;
	
	float imc;

	int linha;
	
	FILE*ArqPessoa=fopen("pessoas.DAT","rb");
	
	if(ArqPessoa==NULL){

		system("cls");

		MolduraInsta(20,5,100,15,7,0);

		gotoxy(40,10);
        printf("ERRO AO ABRIR ARQUIVO");

        getche();

        return;
    }

	//================ FAIXA 1 =================

	system("cls");

	MolduraInsta(2,1,118,29,7,0);

	gotoxy(35,3);
	printf("FAIXA 1 - ABAIXO DO PESO (IMC < 18.5)");

	linha=6;

	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

	while(!feof(ArqPessoa)){

		if(aux.status==1){

			imc=aux.peso/(aux.altura*aux.altura);

			if(imc<18.5){

				gotoxy(4,linha);
				printf("ID:%d",aux.idpessoa);

				gotoxy(15,linha);
				printf("NOME:%s",aux.nome);

				gotoxy(50,linha);
				printf("PESO:%.2f",aux.peso);

				gotoxy(68,linha);
				printf("ALTURA:%.2f",aux.altura);

				gotoxy(90,linha);
				printf("IMC:%.2f",imc);

				linha++;
			}
		}

	 	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);		
	}

	gotoxy(40,27);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	//================ FAIXA 2 =================

	system("cls");

	MolduraInsta(2,1,118,29,7,0);

	gotoxy(32,3);
	printf("FAIXA 2 - PESO NORMAL (18.5 A 24.9)");

	linha=6;

	rewind(ArqPessoa);

	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

	while(!feof(ArqPessoa)){

		if(aux.status==1){

			imc=aux.peso/(aux.altura*aux.altura);

			if(imc>=18.5 && imc<=24.9){

				gotoxy(4,linha);
				printf("ID:%d",aux.idpessoa);

				gotoxy(15,linha);
				printf("NOME:%s",aux.nome);

				gotoxy(50,linha);
				printf("PESO:%.2f",aux.peso);

				gotoxy(68,linha);
				printf("ALTURA:%.2f",aux.altura);

				gotoxy(90,linha);
				printf("IMC:%.2f",imc);

				linha++;
			}
		}

		fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);	
	}

	gotoxy(40,27);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	//================ FAIXA 3 =================

	system("cls");

	MolduraInsta(2,1,118,29,7,0);

	gotoxy(32,3);
	printf("FAIXA 3 - SOBREPESO (25.0 A 29.9)");

	linha=6;

	rewind(ArqPessoa);

	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

	while(!feof(ArqPessoa)){

		if(aux.status==1){

			imc=aux.peso/(aux.altura*aux.altura);

			if(imc>=25.0 && imc<=29.9){

				gotoxy(4,linha);
				printf("ID:%d",aux.idpessoa);

				gotoxy(15,linha);
				printf("NOME:%s",aux.nome);

				gotoxy(50,linha);
				printf("PESO:%.2f",aux.peso);

				gotoxy(68,linha);
				printf("ALTURA:%.2f",aux.altura);

				gotoxy(90,linha);
				printf("IMC:%.2f",imc);

				linha++;
			}
		}

		fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);	
	}

	gotoxy(40,27);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	//================ FAIXA 4 =================

	system("cls");

	MolduraInsta(2,1,118,29,7,0);

	gotoxy(38,3);
	printf("FAIXA 4 - OBESIDADE (IMC >= 30)");

	linha=6;

	rewind(ArqPessoa);

	fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);

	while(!feof(ArqPessoa)){

		if(aux.status==1){

			imc=aux.peso/(aux.altura*aux.altura);

			if(imc>=30.0){

				gotoxy(4,linha);
				printf("ID:%d",aux.idpessoa);

				gotoxy(15,linha);
				printf("NOME:%s",aux.nome);

				gotoxy(50,linha);
				printf("PESO:%.2f",aux.peso);

				gotoxy(68,linha);
				printf("ALTURA:%.2f",aux.altura);

				gotoxy(90,linha);
				printf("IMC:%.2f",imc);

				linha++;
			}
		}

		fread(&aux,sizeof(TPPESSOA),1,ArqPessoa);	
	}

	gotoxy(40,27);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	fclose(ArqPessoa);

	system("cls");
}


void menu1(){		//menu dos alunos POR - JOAO GABRIEL PEREGO
	char op;

	do{
		MolduraInsta(20,3,90,24,7,0);

		gotoxy(42,5);
		printf("MENU DE ALUNOS");

		gotoxy(28,8);
		printf("[A] CADASTRAR ALUNOS");

		gotoxy(28,10);
		printf("[B] ALTERAR DADOS DOS ALUNOS");

		gotoxy(28,12);
		printf("[C] BUSCAR ALUNOS");

		gotoxy(28,14);
		printf("[D] RELATORIO DE ALUNOS");

		gotoxy(28,16);
		printf("[E] RELATORIO POR IMC DOS ALUNOS");

		gotoxy(28,18);
		printf("[F] EXCLUSAO DE ALUNOS");

		gotoxy(28,20);
		printf("[G] ATIVAR ALUNOS RECEM DESLIGADOS");

		gotoxy(28,22);
		printf("[ESC] SAIR");

		gotoxy(60,22);
		printf("OPCAO: ");

		op=toupper(getche());
		system("cls");

		switch(op){
			case 'A':
				cadpessoas();
			break;

			case 'B':
				lerexibir(3);
			break;

			case 'C':
				lerexibir(1);
			break;

			case 'D':
				relatorioal();
			break;

			case 'E':
				relatorioimc();
			break;

			case 'F':
				lerexibir(2);
			break;

			case 'G':
				ativar();
			break;
		}

	}while(op!=27);
}


void cadatividades(void)		//CADASTRO DE ATIVIDADES - BY VMON;
{		

	TPATIVIDADE auxa;

	int pos;

	FILE *ArqAtividade=fopen("atividade.DAT","rb+");

	do{

		system("cls");

		MolduraInsta(15,2,105,28,7,0);

		gotoxy(38,4);
		printf("CADASTRO DE ATIVIDADES");

		gotoxy(20,8);
		printf("DIGITE O ID DA ATIVIDADE (0 PARA SAIR): ");
		scanf("%d",&auxa.idatividade);

		if(auxa.idatividade!=0){

			pos=BuscaExaustiva(ArqAtividade,auxa.idatividade);

			if(pos==-1){

				gotoxy(20,11);
				printf("DIGITE O NOME DO EXERCICIO: ");
				fflush(stdin);
				gets(auxa.nomeexer);

				gotoxy(20,13);
				printf("DIGITE O GRUPO MUSCULAR: ");
				fflush(stdin);
				gets(auxa.grupomuscular);

				gotoxy(20,15);
				printf("DIGITE O APARELHO UTILIZADO: ");
				fflush(stdin);
				gets(auxa.aparelho);

				auxa.status=1;

				gotoxy(20,18);
				printf("=========== DADOS DA ATIVIDADE ===========");

				gotoxy(20,20);
				printf("ID: %d",auxa.idatividade);

				gotoxy(20,21);
				printf("EXERCICIO: %s",auxa.nomeexer);

				gotoxy(20,22);
				printf("GRUPO MUSCULAR: %s",auxa.grupomuscular);

				gotoxy(20,23);
				printf("APARELHO: %s",auxa.aparelho);

				gotoxy(20,24);
				printf("STATUS: %d",auxa.status);

				gotoxy(20,26);
				printf("CONFIRMA O CADASTRO? [S/N] ");

				if(toupper(getche())=='S'){

					fseek(ArqAtividade,0,SEEK_END);

					fwrite(&auxa,sizeof(TPATIVIDADE),1,ArqAtividade);

					gotoxy(60,26);
					printf("CADASTRO REALIZADO!");

				}else{

					gotoxy(60,26);
					printf("CADASTRO CANCELADO!");
				}

			}else{

				gotoxy(28,15);
				printf("ESSE ID JA ESTA CADASTRADO!");
			}

			gotoxy(30,27);
			printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");

			getche();
		}

	}while(auxa.idatividade!=0);

	fclose(ArqAtividade);

	system("cls");
}
	

void BuscaAtividades(void)		//BUSCAR ATIVIDADES - BY VMON
{
	TPATIVIDADE aux;
	
	int pos;
	
	FILE *PtrArq = fopen("atividade.DAT", "rb+");
	
	system("cls");

	MolduraInsta(15,2,105,30,7,0);
	
	gotoxy(36,5);
	printf("BUSCA DE ATIVIDADES");
	
	gotoxy(20,9);
	printf("DIGITE O ID DA ATIVIDADE: ");
	scanf("%d", &aux.idatividade);
	
	pos = BuscaExaustiva(PtrArq, aux.idatividade);
	
	if(pos == -1)
	{
		gotoxy(35,15);
		printf("ATIVIDADE NAO ENCONTRADA");				
	}
	else
	{
		fseek(PtrArq, pos, SEEK_SET);
		
		fread(&aux, sizeof(TPATIVIDADE), 1, PtrArq);
		
		if(aux.status == 1)
		{
			gotoxy(20,13);
			printf("ID da atividade: %d", aux.idatividade);
			
			gotoxy(20,14);
			printf("Nome do exercicio: %s", aux.nomeexer);
			
			gotoxy(20,15);
			printf("Grupo Muscular: %s", aux.grupomuscular);
			
			gotoxy(20,16);
			printf("Aparelho/Equipamento usado: %s", aux.aparelho);
		}
		else
		{
	    	gotoxy(35,17);
	      	printf("ATIVIDADE EXCLUIDA!");
		}
	}
	
	gotoxy(35,27);
	printf("PRESSIONE QUALQUER TECLA");

	getche();
	system("cls");
	fclose(PtrArq);
}

void selecaodireta(FILE*PtrArq) {  //POR-JOAO GABRIEL PEREGO ;
   TPATIVIDADE aux1,aux2,aux3;
   int tam,qtd,i,j,pos;
    
   fseek(PtrArq, 0, SEEK_END);
   tam = ftell(PtrArq);
   qtd = tam / sizeof(TPATIVIDADE);

   for (i = 0; i < qtd - 1; i++) {
        
        fseek(PtrArq, i * sizeof( TPATIVIDADE), SEEK_SET);
        fread(&aux1, sizeof(TPATIVIDADE), 1, PtrArq);
        
        pos = i;
        aux3 = aux1;

        for (j = i + 1; j < qtd; j++) {
            fseek(PtrArq, j * sizeof(TPATIVIDADE), SEEK_SET);
            fread(&aux2, sizeof(TPATIVIDADE), 1, PtrArq);
         
            if (aux2.idatividade < aux3.idatividade) {
                aux3 = aux2;   
                pos = j;       
            }
        }
        
        if (pos != i) {
            fseek(PtrArq, i * sizeof(TPATIVIDADE), SEEK_SET);
            fwrite(&aux3, sizeof(TPATIVIDADE), 1, PtrArq);
            
            fseek(PtrArq, pos * sizeof(TPATIVIDADE), SEEK_SET);
            fwrite(&aux1, sizeof(TPATIVIDADE), 1, PtrArq);
            
         
            fflush(PtrArq);
        }
    }
    
    fflush(PtrArq);
}

void RelatorioAtividades(void)		//RELATORIO DE ATIVIDADES - BY VMON;
{

	TPATIVIDADE aux;

	int linha;

	FILE *PtrArq=fopen("atividade.DAT","rb+");

	system("cls");
	
	selecaodireta(PtrArq);
	
	MolduraInsta(2,1,118,29,7,0);

	gotoxy(42,3);
	printf("RELATORIO DE ATIVIDADES");

	linha=6;
    rewind(PtrArq);
	fread(&aux,sizeof(TPATIVIDADE),1,PtrArq);

	while(!feof(PtrArq)){

		if(aux.status==1){

			gotoxy(4,linha);
			printf("ID: %d",aux.idatividade);

			gotoxy(18,linha);
			printf("EXERCICIO: %s",aux.nomeexer);

			linha++;

			gotoxy(18,linha);
			printf("GRUPO MUSCULAR: %s",aux.grupomuscular);

			linha++;

			gotoxy(18,linha);
			printf("APARELHO: %s",aux.aparelho);

			linha++;

			gotoxy(18,linha);
			printf("STATUS: %d",aux.status);

			linha+=2;

			if(linha>=24){

				gotoxy(35,27);
				printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");

				getche();

				system("cls");

				MolduraInsta(2,1,118,29,7,0);

				gotoxy(42,3);
				printf("RELATORIO DE ATIVIDADES");

				linha=6;
			}
		}

		fread(&aux,sizeof(TPATIVIDADE),1,PtrArq);
	}

	gotoxy(40,27);
	printf("FIM DO RELATORIO");

	getche();

	fclose(PtrArq);

	system("cls");
}


void AlterarAtividade(void)		//ALTERAÇAO DE ATIVIDADES - BY VMON;
{		

	TPATIVIDADE aux;

	int pos;

	char op;

	int cont=0;

	FILE *PtrArq=fopen("atividade.DAT","rb+");

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	gotoxy(38,4);
	printf("ALTERACAO DE ATIVIDADES");

	gotoxy(20,8);
	printf("DIGITE O ID DA ATIVIDADE: ");

	scanf("%d",&aux.idatividade);

	pos=BuscaExaustiva(PtrArq,aux.idatividade);

	if(pos==-1){

		gotoxy(35,15);
		printf("ATIVIDADE NAO ENCONTRADA");
	}
	else{

		fseek(PtrArq,pos,SEEK_SET);

		fread(&aux,sizeof(TPATIVIDADE),1,PtrArq);

		do{

			gotoxy(20,10);
			printf("[A] ALTERAR NOME DO EXERCICIO");

			gotoxy(20,12);
			printf("[B] ALTERAR GRUPO MUSCULAR");

			gotoxy(20,14);
			printf("[C] ALTERAR APARELHO");

			gotoxy(20,16);
			printf("[ESC] SAIR");

			gotoxy(20,18);
			printf("OPCAO: ");

			op=toupper(getche());

			if(op=='A'){

				gotoxy(20,21);
				printf("DIGITE O NOVO NOME:                 ");

				gotoxy(44,21);

				fflush(stdin);
				gets(aux.nomeexer);

				cont++;
			}

			if(op=='B'){

				gotoxy(20,22);
				printf("DIGITE O NOVO GRUPO MUSCULAR:                 ");

				gotoxy(53,22);

				fflush(stdin);
				gets(aux.grupomuscular);

				cont++;
			}

			if(op=='C'){

				gotoxy(20,23);
				printf("DIGITE O NOVO APARELHO:                 ");

				gotoxy(47,23);

				fflush(stdin);
				gets(aux.aparelho);

				cont++;
			}

		}while(op!=27);

		if(cont>0){

			system("cls");

			MolduraInsta(15,2,105,30,7,0);

			gotoxy(38,4);
			printf("DADOS ALTERADOS");

			gotoxy(20,10);
			printf("ID: %d",aux.idatividade);

			gotoxy(20,12);
			printf("EXERCICIO: %s",aux.nomeexer);

			gotoxy(20,14);
			printf("GRUPO MUSCULAR: %s",aux.grupomuscular);

			gotoxy(20,16);
			printf("APARELHO: %s",aux.aparelho);

			gotoxy(20,18);
			printf("STATUS: %d",aux.status);

			gotoxy(20,22);
			printf("CONFIRMA AS ALTERACOES? [S/N] ");

			if(toupper(getche())=='S'){

				fseek(PtrArq,pos,SEEK_SET);

				fwrite(&aux,sizeof(TPATIVIDADE),1,PtrArq);

				gotoxy(30,25);
				printf("ALTERACOES REALIZADAS COM SUCESSO!");

			}else{

				gotoxy(35,25);
				printf("ALTERACOES CANCELADAS!");
			}
		}
	}

	gotoxy(35,28);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	fclose(PtrArq);

	system("cls");
}


void ExcluirAtividade(void)		//EXCLUSAO DE ATIVIDADES - BY VMON;
{

	TPATIVIDADE aux;

	int pos;

	FILE *PtrArq=fopen("atividade.DAT","rb+");

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	gotoxy(40,4);
	printf("EXCLUIR ATIVIDADE");

	gotoxy(20,8);
	printf("DIGITE O ID DA ATIVIDADE: ");

	scanf("%d",&aux.idatividade);

	pos=BuscaExaustiva(PtrArq,aux.idatividade);

	if(pos==-1){

		gotoxy(35,15);
		printf("ATIVIDADE NAO ENCONTRADA");
	}
	else{

		fseek(PtrArq,pos,SEEK_SET);

		fread(&aux,sizeof(TPATIVIDADE),1,PtrArq);

		if(aux.status==1){

			gotoxy(20,12);
			printf("ID: %d",aux.idatividade);

			gotoxy(20,14);
			printf("EXERCICIO: %s",aux.nomeexer);

			gotoxy(20,16);
			printf("GRUPO MUSCULAR: %s",aux.grupomuscular);

			gotoxy(20,18);
			printf("APARELHO: %s",aux.aparelho);

			gotoxy(20,20);
			printf("STATUS: %d",aux.status);

			gotoxy(20,24);
			printf("CONFIRMA A EXCLUSAO? [S/N] ");

			if(toupper(getche())=='S'){

				aux.status=0;

				fseek(PtrArq,pos,SEEK_SET);

				fwrite(&aux,sizeof(TPATIVIDADE),1,PtrArq);

				gotoxy(35,27);
				printf("ATIVIDADE EXCLUIDA!");

			}else{

				gotoxy(35,27);
				printf("EXCLUSAO CANCELADA!");
			}
		}
		else{

			gotoxy(35,18);
			printf("ATIVIDADE JA ESTA EXCLUIDA!");
		}
	}

	gotoxy(32,29);
	printf("PRESSIONE QUALQUER TECLA");

	getche();

	fclose(PtrArq);

	system("cls");
}

void ativar2(){		//ativar apenas  POR - JOAO GABRIEL PEREGO

	TPATIVIDADE aux;
	
	int pos;
	
	FILE*PtrArq=fopen("atividade.DAT","rb+");

	system("cls");

	MolduraInsta(15,2,105,30,7,0);

	gotoxy(43,4);
	printf("ATIVAR ATIVIDADE");

	gotoxy(20,8);
	printf("DIGITE O ID DA ATIVIDADE  EXCLUIDA: ");

	scanf("%d",&aux.idatividade);
	
	pos=BuscaExaustiva(PtrArq,aux.idatividade);

	if(pos==-1){

		gotoxy(35,15);
		printf("ATIVIDADE  NAO ENCONTRADA");

	}else{

		gotoxy(35,10);
		printf("ATIVIDADE  ENCONTRADA");

		fseek(PtrArq,pos,SEEK_SET);

		fread(&aux,sizeof(TPATIVIDADE),1,PtrArq);

		if(aux.status==0){

			gotoxy(20,13);
			printf("ID: %d",aux.idatividade);

			gotoxy(20,15);
			printf("NOME: %s",aux.nomeexer);

			gotoxy(20,17);
			printf("GRUPO MUSCULAR: %s",aux.grupomuscular);

			gotoxy(20,19);
			printf("APARELHO: %s",aux.aparelho);

	    	gotoxy(20,21);
	    	printf("STATUS: %d",aux.status);

	    	gotoxy(20,27);
	    	printf("DESEJA ATIVAR ESSE CADASTRO? [S/N] ");

         	if(toupper(getche())=='S'){

        	 	aux.status=1;

        	 	fseek(PtrArq,pos,SEEK_SET);

		     	fwrite(&aux,sizeof(TPATIVIDADE),1,PtrArq);

		     	gotoxy(65,27);
		     	printf("CADASTRO ATIVADO!");

         	}else{

           		gotoxy(65,27);
           		printf("OPERACAO CANCELADA!");
			}

	  	}else{

	     	gotoxy(30,18);
	     	printf("ESSA ATIVIDADE JA ESTA ATIVADA");
		}
	}

	gotoxy(38,29);
	printf("PRESSIONE QUALQUER TECLA");

	getche();
	 
	fclose(PtrArq);

	system("cls");	
}

void menu2(){		//POR - JOAO GABRIEL PEREGO E VMOM;
	
	char op;
	
	do{

		MolduraInsta(20,3,90,22,7,0);

		gotoxy(42,5);
		printf("MENU DE ATIVIDADES");

		gotoxy(30,8);
		printf("[A] CADASTRAR ATIVIDADE");

		gotoxy(30,10);
		printf("[B] BUSCAR ATIVIDADE");

		gotoxy(30,12);
		printf("[C] RELATORIO DE ATIVIDADES");

		gotoxy(30,14);
		printf("[D] ALTERAR ATIVIDADE");

		gotoxy(30,16);
		printf("[E] EXCLUIR ATIVIDADE");
		
		gotoxy(30,18);
		printf("[F] PARA ATIVAR ATIVIDADES RECEM DESATIVADAS ");

        gotoxy(30,20);
        printf("[ESC] SAIR");
        
		gotoxy(60,20);
		printf("OPCAO: ");

		op=toupper(getche());
		system("cls");

		switch(op){

			case 'A':
				cadatividades();
			break;

			case 'B':
				 BuscaAtividades();
			break;

			case 'C':
				RelatorioAtividades();
			break;

			case 'D':
				AlterarAtividade();
			break;

			case 'E':
				ExcluirAtividade();	
			break;
			case'F':
				ativar2();
			  break;
		}

	}while(op!=27);
}

int BuscaSequencialIndexadaTreino(FILE*arq,int chave_procurada) { //POR PAULO TARSO-MATHEUS HENRIQUE;
    TPTABELA_INDICE tabela[500]; 
    TPTREINO aux;
    int cont = 0, i,posicao_encontrada = -1;
    
    rewind(arq);

    while (fread(&aux,sizeof(TPTREINO),1,arq)==1) {
        tabela[cont].chave_id =aux.idtreino;
        tabela[cont].posicao_byte=ftell(arq)-sizeof(TPTREINO);
        cont++;
    }
    i = 0;
    while (i<cont&&tabela[i].chave_id<=chave_procurada&&posicao_encontrada==-1) {
        if (tabela[i].chave_id==chave_procurada) {
            posicao_encontrada=tabela[i].posicao_byte;
        }
        i++; 
    }
    return posicao_encontrada; 
}

void BolhaTreinos(FILE*arq) {  
    TPTREINO aux1, aux2;
    int i,j,tam,qtd,trocou=1; 
    

    fseek(arq,0,SEEK_END);
    tam=ftell(arq);
    qtd =tam/sizeof(TPTREINO);
    i = 0;
    while (i<qtd-1&&trocou) {
        trocou = 0; 
        for (j=0;j<qtd-1-i;j++) {
            fseek(arq,j*sizeof(TPTREINO),SEEK_SET);
            fread(&aux1,sizeof(TPTREINO),1,arq);
            fread(&aux2,sizeof(TPTREINO),1,arq);

            if (aux1.idtreino > aux2.idtreino) {
                fseek(arq, j * sizeof(TPTREINO),SEEK_SET);
                fwrite(&aux2, sizeof(TPTREINO),1,arq);
                fwrite(&aux1, sizeof(TPTREINO),1,arq);
                trocou=1; 
                fflush(arq); 
            }
        }
        i++;
    }
}

void cadtreinos(){
	TPTREINO auxt;
	char op ;
	int posTreino,posPessoa,posAtividade;
	
	FILE *ArqTreino = fopen("treino.DAT","rb+");
	FILE *ArqPessoa = fopen("pessoas.DAT","rb");
	FILE *ArqAtiv = fopen("atividade.DAT","rb");
	
	do{
		system("cls");
		MolduraInsta(15,2,105,30,7,0);

		gotoxy(38,4);
		printf("CADASTRO DE FICHA DE TREINO");

		gotoxy(20,7);
		printf("DIGITE O ID DO TREINO (0 PARA SAIR): ");
		scanf("%d", &auxt.idtreino);

		if(auxt.idtreino>0){
			
            posTreino=BuscaSequencialIndexadaTreino(ArqTreino, auxt.idtreino);
            
            if(posTreino == -1){ 
            
                gotoxy(20,9);
                printf("DIGITE O ID DO ALUNO: ");
                scanf("%d", &auxt.idpessoa);
                
                posPessoa = buscabin(ArqPessoa, auxt.idpessoa);
                
                if(posPessoa!=-1){
                    
                    gotoxy(20,11);
                    printf("DIGITE O ID DA ATIVIDADE: ");
                    scanf("%d", &auxt.idatividade);
                    
                    posAtividade=BuscaExaustiva(ArqAtiv, auxt.idatividade);
                    
                    if(posAtividade!=-1){
                        
                        gotoxy(20,13);
                        printf("QUAL A DIVISAO DESSE TREINO? (A, B, C): ");
                        auxt.divisaotreino=toupper(getche());
                        
                        gotoxy(20,15);
                        printf("QUANTAS SERIES? ");
                        scanf("%d", &auxt.series);
                        
                        gotoxy(20,17);
                        printf("QUANTAS REPETICOES? ");
                        scanf("%d", &auxt.repeticoes);
                        
                        auxt.status = 1;
                        
                        gotoxy(20,21);
                        printf("CONFIRMA O CADASTRO DO TREINO? [S/N] ");
                        
                        if(toupper(getche())=='S'){
                            fseek(ArqTreino,0,SEEK_END);
                            fwrite(&auxt,sizeof(TPTREINO),1,ArqTreino);
                            fflush(ArqTreino); 
                            
                            BolhaTreinos(ArqTreino); 
                            
                            gotoxy(20,23);
                            printf("TREINO CADASTRADO E ORDENADO COM SUCESSO!");
                        }else{
                            gotoxy(20,23);
                            printf("CADASTRO CANCELADO!");
                        }  
                    }else{
                        gotoxy(20,13);
                        printf("ERRO: ESSA ATIVIDADE NAO EXISTE!");
                    }
                }else{
                    gotoxy(20,11);
                    printf("ERRO: ESSE ALUNO NAO EXISTE!");
                }
            }else{
                gotoxy(20,9);
                printf("ERRO: ESSE ID DE TREINO JA ESTA EM USO!");
            }
			Sleep(1500);
			gotoxy(20,28);
			printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");
			op=getche();
		}
	}while(auxt.idtreino != 0 && op != 27); 
	
	fclose(ArqTreino);
	fclose(ArqPessoa);
	fclose(ArqAtiv);
	
	system("cls");
}


void RelatorioTreino() {   //POR-PAULO TARSO-MATHEUS HENRIQUE;
    TPPESSOA auxPessoa;
    TPTREINO auxTreino;
    TPATIVIDADE auxAtiv;
    
    int idPessoaBusca,posPessoa,posAtiv,linha,achouTreino,d;
  
    char op,divisoes[3] = {'A', 'B', 'C'};
    
    

    FILE *ArqTreino=fopen("treino.DAT", "rb");
    FILE *ArqPessoa=fopen("pessoas.DAT", "rb");
    FILE *ArqAtiv=fopen("atividade.DAT", "rb");

    if (ArqTreino == NULL || ArqPessoa == NULL || ArqAtiv == NULL) {
        system("cls");
        printf("ERRO AO ABRIR OS ARQUIVOS!");
        Sleep(1500);
        return; 
    }

    do {
        system("cls");
        MolduraInsta(2, 1, 118, 29, 7, 0);

        gotoxy(45, 3);
        printf("BUSCA DE FICHA DE TREINO");

        gotoxy(20, 7);
        printf("DIGITE O ID DO ALUNO (0 PARA SAIR): ");
        scanf("%d", &idPessoaBusca);

        if (idPessoaBusca > 0) {
            
            
            posPessoa = buscabin(ArqPessoa, idPessoaBusca);
            
            if (posPessoa != -1) {
                
                fseek(ArqPessoa, posPessoa * sizeof(TPPESSOA), SEEK_SET);
                fread(&auxPessoa, sizeof(TPPESSOA), 1, ArqPessoa);
                
                system("cls");
                MolduraInsta(2, 1, 118, 29, 7, 0);
                
                gotoxy(38, 3);
                printf("FICHA DE TREINO - ALUNO(A): %s", auxPessoa.nome);
                
                linha = 6;
                d = 0;
                
                
                while (d < 3) {
                    rewind(ArqTreino); 
                    achouTreino = 0;   
                    
                    fread(&auxTreino, sizeof(TPTREINO), 1, ArqTreino);
                    
                    while (!feof(ArqTreino)) {
                        
                        
                        if (auxTreino.status == 1 && auxTreino.idpessoa == idPessoaBusca && auxTreino.divisaotreino == divisoes[d]) {
                            
                            
                            if (achouTreino == 0) {
                                gotoxy(4, linha);
                                printf("================== TREINO %c ==================", divisoes[d]);
                                linha += 2;
                                achouTreino = 1;
                            }
                            
                            
                            posAtiv = BuscaExaustiva(ArqAtiv, auxTreino.idatividade);
                            
                            if (posAtiv != -1) {
                                fseek(ArqAtiv, posAtiv, SEEK_SET);
                                fread(&auxAtiv, sizeof(TPATIVIDADE), 1, ArqAtiv);
                                
                                gotoxy(4, linha);
                                printf("EXERCICIO: %s", auxAtiv.nomeexer);
                            } else {
                                gotoxy(4, linha);
                                printf("EXERCICIO: [ATIVIDADE %d EXCLUIDA]", auxTreino.idatividade);
                            }
                            
                            gotoxy(45, linha);
                            printf("SERIES: %d", auxTreino.series);
                            
                            gotoxy(65, linha);
                            printf("REPETICOES: %d", auxTreino.repeticoes);
                            
                            linha++;
                            
                         
                            if (linha >= 26) {
                                gotoxy(35, 28);
                                printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");
                                getche();
                                
                                system("cls");
                                MolduraInsta(2, 1, 118, 29, 7, 0);
                                gotoxy(38, 3);
                                printf("FICHA DE TREINO - CONTINUACAO");
                                linha = 6;
                            }
                        }
                        
                        fread(&auxTreino, sizeof(TPTREINO), 1, ArqTreino);
                    } 
                    
                    
                    if (achouTreino == 1) {
                        linha++;
                    }
                    
                    d++; 
                } 
                
                gotoxy(38, 28);
                printf("FIM DA FICHA - PRESSIONE QUALQUER TECLA");
                getche();
                
            } else {
                gotoxy(20, 11);
                printf("ALUNO NAO ENCONTRADO!");
                Sleep(1500);
            }
            
            
            system("cls");
            MolduraInsta(2, 1, 118, 29, 7, 0);
            gotoxy(45, 3);
            printf("BUSCA DE FICHA DE TREINO");
            gotoxy(20, 27);
            printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");
            op = getche();
        }

    } while (idPessoaBusca != 0 && op != 27); 

    fclose(ArqTreino);
    fclose(ArqPessoa);
    fclose(ArqAtiv);
    
    system("cls");
}

void AlterarTreino() { //POR-PAULO TARSO-MATHEUS HENRIQUE;
    TPTREINO aux;
    int pos;
    char op ;
    int cont;

    FILE *ArqTreino=fopen("treino.DAT", "rb+");
    
    if (ArqTreino==NULL) {
        system("cls");
        printf("ERRO AO ABRIR O ARQUIVO DE TREINOS!");
        Sleep(1500);
        return; 
    }

    do {
        system("cls");
        MolduraInsta(15,2,105,30,7,0);

        gotoxy(42,4);
        printf("ALTERACAO DE TREINOS");

        gotoxy(20,7);
        printf("DIGITE O ID DO TREINO A ALTERAR (0 PARA SAIR): ");
        scanf("%d",&aux.idtreino);

        if (aux.idtreino>0) {
            
            
            pos=BuscaSequencialIndexadaTreino(ArqTreino, aux.idtreino);

            if (pos==-1) {
                gotoxy(35,15);
                printf("TREINO NAO ENCONTRADO!");
            } else {
                fseek(ArqTreino,pos,SEEK_SET);
                fread(&aux,sizeof(TPTREINO),1,ArqTreino);
                if (aux.status==1) { 
                    
                    op=' '; 
                    cont=0; 
                    
                    
                    while (op!=27) {
                        system("cls");
                        MolduraInsta(15,2,105,30,7,0);

                        gotoxy(44, 4);
                        printf("ALTERAR TREINO");

                        gotoxy(20,7);  printf("ID TREINO: %d", aux.idtreino);
                        gotoxy(20,9);  printf("ID ALUNO: %d", aux.idpessoa);
                        gotoxy(20,11); printf("ID ATIVIDADE: %d", aux.idatividade);
                        gotoxy(20,13); printf("DIVISAO: %c", aux.divisaotreino);
                        gotoxy(20,15); printf("SERIES: %d", aux.series);
                        gotoxy(20,17); printf("REPETICOES: %d", aux.repeticoes);

                        gotoxy(60,7);  printf("[A] ALTERAR DIVISAO");
                        gotoxy(60,9);  printf("[B] ALTERAR SERIES");
                        gotoxy(60,11); printf("[C] ALTERAR REPETICOES");
                        
                        gotoxy(20,26); printf("ESC PARA VOLTAR E SALVAR");
                        
                        gotoxy(60,16); printf("OPCAO: ");
                        op = toupper(getche());

                        
                        if (op == 'A') {
                            gotoxy(20,20);
                            printf("DIGITE A NOVA DIVISAO (A, B, C): ");
                            aux.divisaotreino=toupper(getche());
                            cont++;
                        } else if (op == 'B') {
                            gotoxy(20, 20);
                            printf("DIGITE AS NOVAS SERIES: ");
                            scanf("%d", &aux.series);
                            cont++;
                        } else if (op == 'C') {
                            gotoxy(20, 20);
                            printf("DIGITE AS NOVAS REPETICOES: ");
                            scanf("%d", &aux.repeticoes);
                            cont++;
                        } else if (op != 27) {
                            gotoxy(20,22);
                            printf("OPCAO INVALIDA!");
                            Sleep(1000);
                        }
                    }

                   
                    if (cont>0) {
                        gotoxy(20,24);
                        printf("VOCE CONFIRMA AS ALTERACOES? [S/N] ");
                        if (toupper(getche())=='S') {
                            
                            fseek(ArqTreino,pos,SEEK_SET);
                            fwrite(&aux, sizeof(TPTREINO),1,ArqTreino);
                            fflush(ArqTreino); 

                            gotoxy(20,26);
                            printf("ALTERACOES FEITAS COM SUCESSO!");
                        } else {
                            gotoxy(20,26);
                            printf("ALTERACOES CANCELADAS!");
                        }
                    }

                } else {
                    gotoxy(35, 15);
                    printf("ESTE TREINO FOI EXCLUIDO (STATUS 0)!");
                }
            }
            
            Sleep(1500);

            gotoxy(20, 28);
            printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");
            op=getche();
        }

    } while (aux.idtreino!=0&&op!= 27); 

    fclose(ArqTreino);
    system("cls");
}

void ExcluirTreino() {  //POR-PAULO TARSO-MATHEUS HENRIQUE;
    TPTREINO aux;
    int pos;
    char op ;

    FILE *ArqTreino = fopen("treino.DAT","rb+");

    if (ArqTreino==NULL) {
        system("cls");
        printf("ERRO AO ABRIR O ARQUIVO DE TREINOS!");
        Sleep(1500);
        return; 
    }

    do {
        system("cls");
        MolduraInsta(15,2,105,30,7,0);

        gotoxy(42,4);
        printf("EXCLUSAO DE TREINOS");

        gotoxy(20, 7);
        printf("DIGITE O ID DO TREINO A EXCLUIR (0 PARA SAIR): ");
        scanf("%d", &aux.idtreino);

        if (aux.idtreino>0) {
            
            
            pos=BuscaSequencialIndexadaTreino(ArqTreino, aux.idtreino);

            if (pos==-1) {
                gotoxy(35,15);
                printf("TREINO NAO ENCONTRADO!");
            } else {
              
                fseek(ArqTreino,pos,SEEK_SET);
                fread(&aux,sizeof(TPTREINO),1,ArqTreino);

                
                if (aux.status==1) {
                    system("cls");
                    MolduraInsta(15,2,105,30,7,0);

                    gotoxy(44,4);
                    printf("EXCLUIR TREINO");

                    gotoxy(20,8);  printf("ID TREINO: %d", aux.idtreino);
                    gotoxy(20,10); printf("ID ALUNO: %d", aux.idpessoa);
                    gotoxy(20,12); printf("ID ATIVIDADE: %d", aux.idatividade);
                    gotoxy(20,14); printf("DIVISAO: %c", aux.divisaotreino);
                    gotoxy(20,16); printf("SERIES: %d", aux.series);
                    gotoxy(20,18); printf("REPETICOES: %d", aux.repeticoes);

                    gotoxy(20,22);
                    printf("CONFIRMA A EXCLUSAO LOGICA DESSE TREINO? [S/N] ");

                    if (toupper(getche())=='S') {
                        aux.status = 0; 
                        fseek(ArqTreino,pos,SEEK_SET);
                        fwrite(&aux,sizeof(TPTREINO),1,ArqTreino);
                        fflush(ArqTreino); 
                        gotoxy(20,25);
                        printf("TREINO DESATIVADO COM SUCESSO!");
                    } else {
                        gotoxy(20,25);
                        printf("EXCLUSAO CANCELADA!");
                    }
                } else {
                    gotoxy(35,15);
                    printf("ESTE TREINO JA SE ENCONTRA EXCLUIDO!");
                }
            }
            Sleep(1500);
            gotoxy(20, 28);
            printf("ESC PARA SAIR OU QUALQUER TECLA PARA CONTINUAR");
            op = getche();
        }
    } while (aux.idtreino != 0 && op != 27); 
    fclose(ArqTreino);
    system("cls");
}

void relatoriogeraltreinos(){		// POR - JOAO GABRIEL PEREGO
	TPPESSOA vet[200],auxp;
	TPTREINO auxt;
	TPATIVIDADE auxa;
	int qtd=0,i,j,linha,pos,achou;
	
	FILE*ArqPessoa=fopen("pessoas.DAT","rb");
	FILE*ArqTreino=fopen("treino.DAT","rb");
	FILE*ArqAtiv=fopen("atividade.DAT","rb");
	
	if(ArqPessoa==NULL||ArqTreino==NULL||ArqAtiv==NULL){
		system("cls");
		printf("ERRO AO ABRIR ARQUIVO");
		Sleep(1500);
		return;
	}
	
	fread(&auxp,sizeof(TPPESSOA),1,ArqPessoa);
	while(!feof(ArqPessoa)){
		if(auxp.status==1){
			vet[qtd]=auxp;
			qtd++;
		}
		fread(&auxp,sizeof(TPPESSOA),1,ArqPessoa);
	}
	
	for(i=0;i<qtd-1;i++){
		for(j=0;j<qtd-1-i;j++){
			if(strcmp(vet[j].nome,vet[j+1].nome)>0){
				auxp=vet[j];
				vet[j]=vet[j+1];
				vet[j+1]=auxp;
			}
		}
	}

	system("cls");
	MolduraInsta(2,1,118,29,7,0);
	gotoxy(35,3);
	printf("RELATORIO GERAL DE TREINOS POR ALUNO");
	linha=6;

	for(i=0;i<qtd;i++){
		gotoxy(4,linha);
		printf("-------------------------------------------------------------------------------");
		linha++;
		gotoxy(4,linha);
		printf("ALUNO(A):%s ID:%d",vet[i].nome,vet[i].idpessoa);
		linha+=2;

		if(linha>=25){
			gotoxy(40,27);
			printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");
			getche();
			system("cls");
			MolduraInsta(2,1,118,29,7,0);
			gotoxy(35,3);
			printf("RELATORIO GERAL DE TREINOS POR ALUNO");
			linha=6;
		}

		rewind(ArqTreino);
		achou=0;
		fread(&auxt,sizeof(TPTREINO),1,ArqTreino);
		
		while(!feof(ArqTreino)){
			if(auxt.status==1&&auxt.idpessoa==vet[i].idpessoa){
				achou=1;
				pos=BuscaExaustiva(ArqAtiv,auxt.idatividade);
				
				if(pos!=-1){
					fseek(ArqAtiv,pos,SEEK_SET);
					fread(&auxa,sizeof(TPATIVIDADE),1,ArqAtiv);
					gotoxy(4,linha);
					printf("TREINO %c EXERCICIO:%s",auxt.divisaotreino,auxa.nomeexer);
				}else{
					gotoxy(4,linha);
					printf("TREINO %c EXERCICIO:EXCLUIDO",auxt.divisaotreino);
				}
				
				gotoxy(55,linha);
				printf("SERIES:%d",auxt.series);
				gotoxy(75,linha);
				printf("REPETICOES:%d",auxt.repeticoes);
				linha++;

				if(linha>=25){
					gotoxy(40,27);
					printf("PRESSIONE QUALQUER TECLA PARA CONTINUAR");
					getche();
					system("cls");
					MolduraInsta(2,1,118,29,7,0);
					gotoxy(35,3);
					printf("RELATORIO GERAL DE TREINOS POR ALUNO");
					linha=6;
				}
			}
			fread(&auxt,sizeof(TPTREINO),1,ArqTreino);
		}
		
		if(achou==0){
			gotoxy(4,linha);
			printf("NENHUM TREINO CADASTRADO");
			linha++;
		}
		linha++;
	}

	gotoxy(40,28);
	printf("FIM DO RELATORIO - PRESSIONE QUALQUER TECLA");
	getche();

	fclose(ArqPessoa);
	fclose(ArqTreino);
	fclose(ArqAtiv);
	system("cls");
}

void menu3(){
	char op;
	do{
		MolduraInsta(20,3,90,24,7,0); 
		
		gotoxy(42,5);	
		printf("[A]PARA CADASTRAR TREINOS\n");
		
		gotoxy(28,8);
		printf("[B]BUSCA DE TREINO POR PESSOA\n");
		
		gotoxy(28,10);
		printf("[C]ALTERACAO DE TREINO \n");
		
		gotoxy(28,12);
		printf("[D]EXCLUSAO DE TREINO \n");
		
		gotoxy(28,14);
		printf("[E]RELATORIO GERAL DE TREINOS \n");
		
		gotoxy(28,16);
		printf("[ESC]SAIR\n");
		
		gotoxy(60,22);
		printf("OPCAO: ");
		
		op=toupper(getche());
	
        system("cls");		
		switch(op){

			case 'A':
				cadtreinos();
			break;

			case 'B':
				 RelatorioTreino();
			break;

			case 'C':
			    AlterarTreino();
			break;

			case 'D':
				ExcluirTreino();
			break;
			
			 case 'E':
				relatoriogeraltreinos();
			break;

			
		}
	}while(op!=27);	
}


void exclusaofisica(){		// POR - JOAO GABRIEL PEREGO
	TPPESSOA auxp;
	TPATIVIDADE auxa;
	TPTREINO auxt;
	
	FILE*ArqPessoa=fopen("pessoas.DAT","rb");
	FILE*TempPessoa=fopen("temp_p.DAT","wb");
	
	if(ArqPessoa!=NULL&&TempPessoa!=NULL){
		fread(&auxp,sizeof(TPPESSOA),1,ArqPessoa);
		while(!feof(ArqPessoa)){
			if(auxp.status==1){
				fwrite(&auxp,sizeof(TPPESSOA),1,TempPessoa);
			}
			fread(&auxp,sizeof(TPPESSOA),1,ArqPessoa);
		}
		fclose(ArqPessoa);
		fclose(TempPessoa);
		remove("pessoas.DAT");
		rename("temp_p.DAT","pessoas.DAT");
	}
	
	FILE*ArqAtiv=fopen("atividade.DAT","rb");
	FILE*TempAtiv=fopen("temp_a.DAT","wb");
	
	if(ArqAtiv!=NULL&&TempAtiv!=NULL){
		fread(&auxa,sizeof(TPATIVIDADE),1,ArqAtiv);
		while(!feof(ArqAtiv)){
			if(auxa.status==1){
				fwrite(&auxa,sizeof(TPATIVIDADE),1,TempAtiv);
			}
			fread(&auxa,sizeof(TPATIVIDADE),1,ArqAtiv);
		}
		fclose(ArqAtiv);
		fclose(TempAtiv);
		remove("atividade.DAT");
		rename("temp_a.DAT","atividade.DAT");
	}
	
	FILE*ArqTreino=fopen("treino.DAT","rb");
	FILE*TempTreino=fopen("temp_t.DAT","wb");
	
	if(ArqTreino!=NULL&&TempTreino!=NULL){
		fread(&auxt,sizeof(TPTREINO),1,ArqTreino);
		while(!feof(ArqTreino)){
			if(auxt.status==1){
				fwrite(&auxt,sizeof(TPTREINO),1,TempTreino);
			}
			fread(&auxt,sizeof(TPTREINO),1,ArqTreino);
		}
		fclose(ArqTreino);
		fclose(TempTreino);
		remove("treino.DAT");
		rename("temp_t.DAT","treino.DAT");
	}
}

int main(void){		 
	
 char op;
 
 verifiarq((char *)"pessoas.DAT");	
 verifiarq((char *)"atividade.DAT");	
 verifiarq((char *)"treino.DAT");	
 
 system("cls");	
 
 do{
 	menu(op);
 	
 	switch(op){
 	   
		case'A':
			menu1();
		  break;	
 		
 		case'B':
 			menu2();
		  break;
 		
 		case'C':
 			menu3();
		  break;
		 
 		
 	}
 	
 }while(op!=27);
 
 system("cls");
 printf("LIMPANDO DADOS EXCLUIDOS DO SISTEMA...\n");
 exclusaofisica(); 
 printf("ADEUS \n");		
return 0;	
}
