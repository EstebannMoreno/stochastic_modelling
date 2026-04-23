#include "TimeScheme.h"
#include <Eigen/Dense> 
#include <string>
#include <iostream>
#include <vector> 
#include<cmath>
#include <chrono>

using namespace std;
using namespace Eigen;

int main()
{
double t0(0.), tfinal(25.), dt(0.005); // temps initial, final, pas de temps
int nb_iterations = int(ceil(tfinal/dt)); // Définition du nombre d'itérations
dt = tfinal / nb_iterations; // Recalcul de dt
string results; // nom du fichier résultat
string filename; // nom du fichier résultat pour animation
int userChoiceSch; // Choix de l'utilisateur pour le système de résolution
int userChoiceVort; // Choix de l'utilisateur pour nombre de vortex 
int nbVortex;

cout << "-----------------"<<endl;
cout << "choix nombres de vortex"<< endl;
cout << "1) 2 vortex cas générale "<<endl;
cout << "2) 3 vortex"<<endl;
cout << "3) 4 vortex"<<endl;
cout << "4) N vortex"<<endl;
cin >> userChoiceVort;

if (userChoiceVort == 4)
	{cout << "-----------------"<<endl;
	cout << "choisi le nombre que tu veux"<< endl;
	cin >> nbVortex;
	}


cout << "-----------------"<<endl;
cout << "choix méthode résolution"<< endl;
cout << "1)Euler Explicite"<<endl;
cout << "2)RK4"<<endl;
cout << "3)RK3"<<endl;
cin >> userChoiceSch;


VectorXd sol0,exactSol; // Condition initiale et solution exacte
VectorXd omega; //Valeur des vortex
Vector2d C_vort; // centre commun points vortex
double d =0.0; // Distance entre deux vortex

// Definition de valeurs utiles pour solution exacte
double theta; // vitesse angulaire
double gamma;


switch(userChoiceVort)
{

	case 1 : // Cas 2 vortex
		//Poids initiales
		omega.resize(2);
		omega(0) =1.0;
		omega(1) = 2.0;

		//Positions initiales
		sol0.resize(4);
		sol0(0)=0.5;
		sol0(1)=0.0;
		sol0(2)=-0.5;
		sol0(3)=0.0;

		d = (sol0(0)-sol0(2)); // distance entre les vortex

		theta = (omega(0) + omega(1))/(2 * M_PI * pow(d,2));
		gamma = omega(0) /(omega(0)+omega(1));



		// Solution exacte
		exactSol.resize(sol0.size());

		// Centre commun des points vortex
		C_vort(0) = (omega(0)*sol0(0) + omega(1)*sol0(2))/(omega(0)+omega(1));
		C_vort(1) = (omega(0)*sol0(1)+ omega(1)*sol0(3))/(omega(0)+omega(1));

		// Calcul solution exacte
		exactSol(0) = C_vort(0) + (1 - gamma)*d*cos(theta*tfinal);
		exactSol(1) = C_vort(1) + (1 - gamma)*d*sin(theta*tfinal);

		exactSol(2) = C_vort(0) - gamma*d*cos(theta*tfinal);
		exactSol(3) = C_vort(1) - gamma*d*sin(theta*tfinal);

		break;
	
	case 2 :  // Cas 3 vortex

		//Poids initiales
		omega.resize(3);
		omega(0)=2;
		omega(1)=2;
		omega(2)=-1;

		//Positions initiales
		sol0.resize(6);
		sol0(0)=1.0;
		sol0(1)=0.;
		sol0(2)=-1.0;
		sol0(3)=0.;
		sol0(4)=1.;
		sol0(5)=sqrt(2);
		break;

	case 3 : // Cas 4 vortex
		omega.resize(4);
		omega(0) = 1;
		omega(1) = 1;
		omega(2) = 1;
		omega(3) = 1;

		//Positions initiales
		sol0.resize(8);
		sol0(0)=1.0;
		sol0(1)=0.;
		sol0(2)=-1.0;
		sol0(3)=0.;
		sol0(4)=-1.2;
		sol0(5)=0.0;
		sol0(6)=1.2;
		sol0(7)=0.0;	
		break;

	case 4 : // Cas N vortex
		omega.resize(nbVortex);
		sol0.resize(2*nbVortex);
		for (int i = 0; i < nbVortex; ++i){
			omega(i)=1;
			sol0(2*i)=cos(2*i*M_PI/nbVortex);
			sol0(2*i+1)=sin(2*i*M_PI/nbVortex);

		}
		break;

	
	default:
		cout << "Ce choix n'est pas possible ! Veuillez recommencer !" << endl;
		exit(0);

}


OdeSystem* sys(0);
TimeScheme* time_scheme(0);


sys = new VortexSys(nbVortex,userChoiceVort,omega);

// Choix schéma de résolution
switch(userChoiceSch)
{
	case 1:
		time_scheme = new EulerScheme();
		results = "results/vortex_ex_EE.txt";
		break;


	case 2 :
		time_scheme = new RungeKuttaScheme4();
		results = "results/vortex_ex_RK4.txt";
		break;

	case 3 :
		time_scheme = new RungeKuttaScheme3();
		results = "results/vortex_ex_RK3.txt";
		break;

	default:
		cout << "Ce choix n'est pas possible ! Veuillez recommencer !" << endl;
		exit(0);
}

// Résolution 
time_scheme->Initialize(t0, dt, sol0, results, sys); // Initialisation
time_scheme->SaveSolution(); // Sauvegarde condition initiale

auto start = std::chrono::high_resolution_clock::now();  // Début chrono

	for (int n = 0; n < nb_iterations; n++) // Boucle et création des fichiers
	{ 
		filename=results + to_string(n);
		sys->InitializeFileName(filename);
		time_scheme->Advance();
		time_scheme->SaveSolution();
		sys->CloseFileName();
	}

 auto end = std::chrono::high_resolution_clock::now();  // Fin chrono

 // Calcul et affichage du temps écoulé
    std::chrono::duration<double> elapsed = end - start;
    cout << "Temps de calcul : "<< elapsed.count() << " secondes." << endl;


	// Comparaison solution approché et solution exacte

	if (userChoiceVort == 1)
	{
		VectorXd approxSol = time_scheme->GetIterateSolution(); // Temps final
		double error = ((approxSol-exactSol).array().abs()).sum();
		cout << "Erreur = " << error<< " pour dt = " << dt << endl;
		time_scheme->Initialize(t0, dt/2., sol0, results, sys);
		for (int n = 0; n < nb_iterations*2; n++)
			time_scheme->Advance();

		approxSol = time_scheme->GetIterateSolution(); // Temps final
		double error2 = ((approxSol-exactSol).array().abs()).sum();
		cout << "Erreur = " << error2<< " pour dt = " << dt/2. << endl;
		cout << "Ordre de la méthode = " << log2(error/error2) << endl;

	}
	delete sys;
	delete time_scheme;
	return 0;
}