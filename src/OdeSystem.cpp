#ifndef _ODE_SYSTEM_CPP

#include "OdeSystem.h"
#include <iostream>
#include<cmath>
#include <math.h>

using namespace Eigen;
using namespace std;

// Constructeur par défaut
OdeSystem::OdeSystem()
{
}

// Destructeur par défaut
OdeSystem::~OdeSystem()
{
}

// Initialisation du nom du fichier
void OdeSystem::InitializeFileName(const std::string file_name)
{
  _file_out.open(file_name);
}

// Ferme nom du fichier
void OdeSystem::CloseFileName()
{
  _file_out.close();
}

// Renvoie le vecteur _f
const VectorXd & OdeSystem::GetF() const
{
  return this->_f;
}

// Initialisation de la classe fille pour créer le système vortex
VortexSys::VortexSys(int nbVortex,int userChoiceVort, Eigen::VectorXd omega)
    : _nbVortex(nbVortex),_userChoiceVort(userChoiceVort), _omega(omega)
{}


// Construit le vecteur f(t, sol)
void VortexSys::BuildF(const double t, const VectorXd & sol) {
    
    _f.resize(sol.size());
    
    Vector2d sum; // Utile pour faire la somme
    double r_squared;
    int N;

  switch(_userChoiceVort)
{
case 1 : //cas 2 vortex
  N = 2;
  break;

case 2 : //cas 3 vortex 
  N = 3;
  break;

case 3 : //cas 4 vortex 
  N = 4;
  break;

  case 4 : //cas N >4 vortex 
  N = _nbVortex;
  break;

default:
		cout << "Ce choix n'est pas possible ! Veuillez recommencer !" << endl;
		exit(0);
}

for (int i = 0; i < N; ++i){
    sum(0)=0.0;
    sum(1)=0.0;

    for (int j = 0; j < N; ++j) {

       if (i != j) {

        r_squared = pow((sol(2*i)-sol(2*j)),2) + pow((sol(2*i+1)-sol(2*j+1)),2);

        sum(0) = sum(0) + _omega(j)*(sol(2*j+1)-sol(2*i+1))/r_squared;
        sum(1) = sum(1) + _omega(j)*(sol(2*i)-sol(2*j))/r_squared;
       }
    }
    _f(2*i) = 1./(2.*M_PI)*sum(0);
    _f(2*i+1) = 1./(2.*M_PI)*sum(1);

  }  

}


// Ecriture de la solution dans un fichier pour un pas de temps
void OdeSystem::SaveSolution(const double t, const VectorXd & sol)
{
  int N = sol.size()/2.;
  //this->_file_out << t;
  for (int i = 0 ; i < N ; ++i)
  {
    this->_file_out << sol(2*i)<< " "<< sol(2*i+1)<<std::endl;
  }
}


#define _ODE_SYSTEM_CPP
#endif
