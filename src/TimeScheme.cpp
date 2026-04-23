#ifndef _TIME_SCHEME_CPP

#include "TimeScheme.h"
#include <iostream>

using namespace Eigen;
using namespace std;

// Constructeur par défaut (ne pas oublier de mettre votre pointeur à 0 !!)
TimeScheme::TimeScheme() : _sys(0)
{
}

// Destructeur
TimeScheme::~TimeScheme()
{
}

// Schéma en temps par défaut : méthode virtuelle dans la classe de base
void TimeScheme::Advance()
{
}

// Initialisation des différentes variables
void TimeScheme::Initialize(double t0, double dt, VectorXd & sol0, string results, OdeSystem* sys)
{
   this->_dt = dt;
   this->_t = t0 ;
   this->_sol0 = sol0;
   this->_sol = sol0;
   this->_sys = sys;
   if (results.size() > 0)
   {
      this->_sys->InitializeFileName(results);
   }
}


void EulerScheme::Advance()
{
   this->_sys->BuildF(this->_t, this->_sol);
   this->_sol += this->_dt*this->_sys->GetF();
   this->_t += this->_dt;
}

void RungeKuttaScheme3::Advance()
{
   // Dimensions des vecteurs (assurer qu'ils sont correctement dimensionnés)
    VectorXd k1, k2, k3;

    // Dimensionne les vecteurs si nécessaire
        k1.resize(this->_sol.size());
        k2.resize(this->_sol.size());
        k3.resize(this->_sol.size());
    

    // Calcul de k1
    this->_sys->BuildF(this->_t, this->_sol);
    k1 = this->_sys->GetF();

    // Calcul de k2
    VectorXd tempSol2 = this->_sol + (this->_dt / 2.0) * k1;
    this->_sys->BuildF(this->_t + this->_dt / 2.0, tempSol2);
    k2 = this->_sys->GetF();

    // Calcul de k3
    VectorXd tempSol3 = this->_sol - this->_dt * k1 +2 * this->_dt * k2;;
    this->_sys->BuildF(this->_t + this->_dt, tempSol3);
    k3 = this->_sys->GetF();

    // Mise à jour de la solution
    this->_sol += (this->_dt / 6.0) * (k1 + 4.0 * k2 + k3);
   this-> _t += this->_dt; // Avancer le temps
   
}

void RungeKuttaScheme4::Advance()
{
   // Dimensions des vecteurs (assurer qu'ils sont correctement dimensionnés)
    VectorXd k1, k2, k3, k4;

    // Dimensionne les vecteurs si nécessaire
    if (k1.size() != this->_sol.size()) {
        k1.resize(this->_sol.size());
        k2.resize(this->_sol.size());
        k3.resize(this->_sol.size());
        k4.resize(this->_sol.size());

    }

    // Calcul de k1
    this->_sys->BuildF(this->_t, this->_sol);
    k1 = this->_sys->GetF();

    // Calcul de k2
    VectorXd tempSol2 = this->_sol + (this->_dt / 2.0) * k1;
    this->_sys->BuildF(this->_t + (this->_dt / 2.0), tempSol2);
    k2 = this->_sys->GetF();

    // Calcul de k3
    VectorXd tempSol3 = this->_sol + (this->_dt / 2.0) * k2;
    this->_sys->BuildF(this->_t + (this->_dt / 2.0), tempSol3);
    k3 = this->_sys->GetF();

    // Calcul de k4
    VectorXd tempSol4 = this->_sol + this->_dt * k3;
    this->_sys->BuildF(this->_t + this->_dt, tempSol4);
    k4 = this->_sys->GetF();

    // Mise à jour de la solution
    this->_sol += (this->_dt / 6.0) * (k1 + 2.0 * k2 + 2.0 * k3 + k4);
    this->_t += this->_dt; // Avancer le temps
   
}



void AdBashforthScheme3::Advance() {
}



// Enregistre la solution : fait appel à OdeSystem car la solution
// que l'on souhaite sauvegarder peut être différente de _sol SaveSolution
// le système
void TimeScheme::SaveSolution()
{
   this->_sys->SaveSolution(this->_t, this->_sol);
}

// Renvoie _sol (pratique pour calculer l'ordre de votre méthode)
const VectorXd & TimeScheme::GetIterateSolution() const
{
   return this->_sol;
}



//
#define _TIME_SCHEME_CPP
#endif
