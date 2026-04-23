#ifndef _ODE_SYSTEM_H

#include <Eigen/Dense>
#include <fstream>
using namespace Eigen;

class OdeSystem
{
  protected:
    // Votre fonction f
    Eigen::VectorXd _f;
    // Écriture du fichier
    std::ofstream _file_out;

  public:
    // Constructeur par défaut
    OdeSystem();
    // Destructeur par défaut
    virtual ~OdeSystem();
    // Initialiser le nom du fichier solution
    void InitializeFileName(const std::string file_name);
    void CloseFileName();
    // Sauvegarde la solution
    virtual void SaveSolution(const double t, const Eigen::VectorXd & sol);
    // Pour récupérer _f
    const Eigen::VectorXd &  GetF()  const;
    // Pour construire _f en fonction de votre système
    virtual void BuildF(const double t, const Eigen::VectorXd & sol) = 0;
};

//Classe fille publique d'OdeSystem

class VortexSys : public OdeSystem {

private:
    int _nbVortex;
    int _userChoiceVort;          
    Eigen::VectorXd _omega;
public:
    VortexSys( int nbVortex,int userChoiceVort, Eigen::VectorXd omega);
  // Fonction pour construire le vecteur des forces (vitesses) en chaque point-vortex
  void BuildF(const double t, const VectorXd &sol);

  
};


#define _ODE_SYSTEM_H
#endif
