#include<stdio.h>
#include<stdlib.h>
#include<string.h>
struct date
{
	int jour;
	int mois;
	int annee;
};

struct etudiant
{
	char nom [20];
	char prenom[20];
	struct date naissance;
	char adresse [20];
};

void etud(struct etudiant e[],int *N);
void etud(struct etudiant e[],int *N)
{
	int i;
	FILE *f;
	f=fopen("etudiant.txt","a+");
	if(f==NULL)
	{
		printf("Le fichier n'existe pas");
		exit(0);
	}
	printf("Entrer le nombre d'élève que vous voulez inscrire:");
	scanf("%d",N);
	printf("\n");
	for(i=0;i<*N;i++)
	{
		printf("Entrer le nom de l'étudiant %d:",i+1);
		scanf(" %[^\n]",e[i].nom);
		printf("Entrer son prénom:");
		scanf(" %[^\n]",e[i].prenom);
		printf("Entrer sa date de naissance(jj/mm/aa):");
		scanf("%02d/%02d/%02d",&e[i].naissance.jour,&e[i].naissance.mois,&e[i].naissance.annee);
		printf("Entrer son adresse:");
		scanf(" %[^\n]",e[i].adresse);
		printf("\n");
	}
	printf("===========================================\n");
	printf("Information sur l(es) étudiant(s) inscrit(s)\n");
	for(i=0;i<*N;i++)
	{
		printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
		printf("\n");
		fprintf(f,"%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
	}
	printf("===========================================\n");
	printf("Inscription de %d étudiant(s) réussi!\n",*N);
	printf("\n");
	fclose(f);
}

void tri(int *N,struct etudiant e[]);
void tri(int *N,struct etudiant e[])
{
	int i;
	int j;
	FILE *f;
	struct etudiant temp;
	char choix [20];
	printf("Entrer le motif de tri:'nom','prenom','naissance','adresse':");
	scanf("%s",choix);
	f=fopen("etudiant.txt","r");
	if(f==NULL)
	{
		printf("le fichier n'existe pas");
		exit(0);
	}
	i=0;
	while(fscanf(f,"%[^\n]\n%[^\n]\n%02d/%02d/%02d\n%[^\n]\n",e[i].nom,e[i].prenom,&e[i].naissance.jour,&e[i].naissance.mois,&e[i].naissance.annee,e[i].adresse)==6)
	{
		i++;
	}
	*N=i;
	if(strcmp(choix,"nom")==0)
	{
		printf("Voici la liste trié par ordre alphabétique du nom\n");
		for(i=0;i<*N-1;i++)
		{
			for(j=i+1;j<*N;j++)
			{
				if(strcmp(e[i].nom,e[j].nom)>0)
				{
					temp=e[i];
					e[i]=e[j];
					e[j]=temp;
				}
			}
		}
		for(i=0;i<*N;i++)
		{
			printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
			printf("\n");
		}
	}
	else if(strcmp(choix,"prenom")==0)
	{
		printf("Voici la liste des étudiants par ordre alphabétique du prénom\n");
		for(i=0;i<*N;i++)
		{
			for(j=i+1;j<*N;j++)
                        {
                                if(strcmp(e[i].prenom,e[j].prenom)>0)
                                {
                                        temp=e[i];
                                        e[i]=e[j];
                                        e[j]=temp;
                                }
                        }
                }
                for(i=0;i<*N;i++)
                {
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                        printf("\n");
                }
        }
	else if(strcmp(choix,"naissance")==0)
	{
		printf("Voici la liste trié par ordre décroissant selon leur date de naissance\n");
		int test;
		for(i=0;i<*N-1;i++)
		{
			for(j=i+1;j<*N;j++)
			{
				test=0;
				if(e[i].naissance.annee<e[j].naissance.annee)
				{
					test=1;
				}
				else if(e[i].naissance.annee==e[j].naissance.annee)
				{
					if(e[i].naissance.mois<e[j].naissance.mois)
					{
						test=1;
					}
					else if(e[i].naissance.mois==e[j].naissance.mois)
					{
						if(e[i].naissance.jour<e[j].naissance.jour)
						{
							test=1;
						}
					}
				}
				if(test==1)
				{
					temp=e[i];
					e[i]=e[j];
					e[j]=temp;
				}
			}
		}
		for(i=0;i<*N;i++)
                { 
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                        printf("\n");
                }
        }
	else if(strcmp(choix,"adresse")==0)
        {
                printf("Voici la liste des étudiants par ordre alphabétique de leur adresse\n");
                for(i=0;i<*N;i++)
                {
                        for(j=i+1;j<*N;j++)
                        {
                                if(strcmp(e[i].adresse,e[j].adresse)>0)
                                {
                                        temp=e[i];
                                        e[i]=e[j];
                                        e[j]=temp;
                                }
                        }
                }
                for(i=0;i<*N;i++)
                {
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                        printf("\n");
                }
        }
	else
	{
		printf("Impossible de faire le tri!");
		printf("\n");
	}
	fclose(f);
	printf("Tri réussi!\n");
	printf("\n");
}

void recherche(int *N,struct etudiant e[]);
void recherche(int *N,struct etudiant e[])
{
	int i=0;
	FILE *f;
	char mot[20];
	f=fopen("etudiant.txt","r");
        if(f==NULL)
        {
                printf("Le fichier n'existe pas");
                exit(0);
        }
	while(fscanf(f,"%[^\n]\n%[^\n]\n%02d/%02d/%02d\n%[^\n]\n",e[i].nom,e[i].prenom,&e[i].naissance.jour,&e[i].naissance.mois,&e[i].naissance.annee,e[i].adresse)==6)
        {
                i++;
        }
        *N=i;
	printf("Entrer ce que vous cherchez:'nom','prenom','date','adresse':");
	scanf("%s",mot);
	char cherche[20];
	printf("Entrer ce que vous cherchez:");
	scanf("%s",cherche);
	for(i=0;i<*N;i++)
	{
		if(strcmp(mot,"nom")==0)
		{
			if(strcasestr(e[i].nom,cherche)!=NULL)   //ignore la casse
			{
				printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                        printf("\n");
			}
                }
		else if(strcmp(mot,"prenom")==0)
		{
			if(strcasestr(e[i].prenom,cherche)!=NULL)
			{
                                printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                        printf("\n");
                        }
		}
		else if(strcmp(mot,"date")==0)
		{
			char birth[20];
			sprintf(birth,"%d/%d/%d\n",e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee); //sprintf:mamadika en chaine de cara
			if(strcasestr(cherche,birth)!=NULL)
			{
			        printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                	        printf("\n");
                        }
                }
		else if(strcmp(mot,"adresse")==0)
                {
                        if(strcasestr(e[i].adresse,cherche)!=NULL)
                        {
                                printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
        	                printf("\n");
                        }
                }
	}
	fclose(f);
}

void liste(int *N,struct etudiant e[]);
void liste(int *N,struct etudiant e[])
{
	int i=0;
	FILE *f;
	f=fopen("etudiant.txt","a+");
        if(f==NULL)
        {
                printf("Le fichier n'existe pas");
                exit(0);
        }
        while(fscanf(f,"%[^\n]\n%[^\n]\n%02d/%02d/%02d\n%[^\n]\n",e[i].nom,e[i].prenom,&e[i].naissance.jour,&e[i].naissance.mois,&e[i].naissance.annee,e[i].adresse)==6)
        {
                i++;
        }
        *N=i;
	printf("Voici la liste des étudiants:\n");
	for(i=0;i<*N;i++)
        {
                printf("%s\n%s\n%02d/%02d/%02d\n%s\n",e[i].nom,e[i].prenom,e[i].naissance.jour,e[i].naissance.mois,e[i].naissance.annee,e[i].adresse);
                printf("\n");
        }
}
void modif(int *N,struct etudiant e[]);
void modif(int *N,struct etudiant e[])
{
        int i=0;
	char 
        FILE *f;
        f=fopen("etudiant.txt","r");
        if(f==NULL)
        {
                printf("Le fichier n'existe pas");
                exit(0);
        }
        while(fscanf(f,"%[^\n]\n%[^\n]\n%02d/%02d/%02d\n%[^\n]\n",e[i].nom,e[i].prenom,&e[i].naissance.jour,&e[i].naissance.mois,&e[i].naissance.annee,e[i].adresse)==6)
        {
                i++;
        }
        *N=i;
	fclose(f);
	int j;
	char modif[20];
	printf("Entrer ce que vous voulez modifier:");
	scanf("%s",modif);
	int trouve=0; //1:succes,0:failure
	for(j=0;j<*N;j++)
	{
		char birth[20];
                sprintf(birth,"%d/%d/%d\n",e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee);
		if(strcasestr(e[j].nom,modif)!=NULL) //ra misy mitovy
		{
			trouve=1;
			printf("etudiant trouve:\n");
			printf("%s\n%s\n%02d/%02d/%02d\n%s\n\n",e[j].nom,e[j].prenom,e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee,e[j].adresse);			
			printf("Entrer nouveau nom:");
			scanf(" %[^\n]",e[j].nom);
			printf("modif enregistre!\n");
		}

		else if(strcasestr(e[j].prenom,modif)!=NULL) //ra misy mitovy
                {
                        trouve=1;
                        printf("etudiant trouve:\n");
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n\n",e[j].nom,e[j].prenom,e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee,e[j].adresse);
                	printf("Entrer nouveau prenoms:");
                	scanf(" %[^\n]",e[j].prenom);
                	printf("modif enregistre!\n");
                }
		else if(strcasestr(birth,modif)!=NULL) //ra misy mitovy
                {
                        trouve=1;
                        printf("etudiant trouve:\n");
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n\n",e[j].nom,e[j].prenom,e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee,e[j].adresse);
                        printf("Entrer nouveau date de naissance (jj/mm/aaaa):");
                        scanf("%02d/%02d/%02d",&e[j].naissance.jour,&e[j].naissance.mois,&e[j].naissance.annee);
                        printf("modif enregistre!\n");
                }
		 else if(strcasestr(e[j].adresse,modif)!=NULL) //ra misy mitovy
                {
                        trouve=1;
                        printf("etudiant trouve:\n");
                        printf("%s\n%s\n%02d/%02d/%02d\n%s\n\n",e[j].nom,e[j].prenom,e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee,e[j].adresse);
                        printf("Entrer nouvelle adresse:");
                        scanf(" %[^\n]",e[j].adresse);
                        printf("modif enregistre!\n");
                }
	}
	if(trouve==0)
	{
		printf("aucun etudiant trouve avec cette information.\n");
		return; //return; quitte la fonction modif direct
			
	}
	
	f=fopen("etudiant.txt","w");
        if(f==NULL)
        {
                printf("Le fichier n'existe pas");
                exit(0);
        }
        for(j=0;j<*N;j++)
	{
		fprintf(f,"%s\n%s\n%02d/%02d/%02d\n%s\n\n",e[j].nom,e[j].prenom,e[j].naissance.jour,e[j].naissance.mois,e[j].naissance.annee,e[j].adresse);
	}
        fclose(f);
}	

/*void quit()
{
	char continuer[4];
	printf("si vous voulez continuez tapez 'oui':");
	scanf("%s",continuer);
	printf("\n");
	if(strcmp(continuer,"oui"))
	{
		exit (0);
	}	
}*/
   

void help();
void help()
{
	char aider[5];
	do
	{
		printf("Erreur!Veuillez écrire aide pour plus d'information:");
		scanf("%s",aider);
		if(strcmp(aider,"aide")==0)
		{
			printf("Veuiller entrer:\n");
			printf("-ajout:pour ajouter(inscrire)un ou plusieurs étudiant(s)\n");
			printf("-tri:pour avoir la liste des étudiants triée(selon votre choix)\n");
			printf("-recherche:pour trouver les informations d'un ou plusieurs étudiants\n");
			printf("-liste:pour avoir la liste des étudiants\n");
			printf("-mofif:pour modifier une sur un etudiant\n");
		}
	}while(strcmp(aider,"aide")!=0);
}

void menu(int N,struct etudiant e[]);
void menu(int N,struct etudiant e[])
{
	FILE *f;
	char motif[10];
	f=fopen("etudiant.txt","a+");
        if(f==NULL)
        {
                printf("Le fichier n'existe pas");
                exit(0);
        }
	
	printf("Choisissez votre activité:'ajout','tri','recherche','liste','modif':");
	scanf("%s",motif);
	printf("\n");
	do{
	if(strcmp(motif,"ajout")==0)
	{
		etud(e,&N);
		//quit();
	}
	else if(strcmp(motif,"tri")==0)
	{
		tri(&N,e);
		//quit();
	}
	else if(strcmp(motif,"recherche")==0)
	{
		recherche(&N,e);
		//quit();
	}
	else if(strcmp(motif,"liste")==0)
	{
		liste(&N,e);
		//quit();
	}
	else if(strcmp(motif,"modif")==0)
	{
		modif(&N,e);
		//quit();
	}	
	else
	{
		help();
		//quit();
	}
	}
	while(strcmp(motif,"ajout")!=0 && strcmp(motif,"tri")!=0 && strcmp(motif,"recherche")!=0 && strcmp(motif,"liste")!=0 && strcmp(motif,"modif")!=0);
	fclose(f);
}

int main()
{
	int N;
	struct etudiant e[100];
	menu(N,e);
	return 0;
}









	


		


	















































































