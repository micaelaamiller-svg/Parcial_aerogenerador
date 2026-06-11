#pragma once

class aerogenerador
{
private:
   
    char nombreArchivo[100];
    double *viento;
    double *tension;
    double *corriente;
    double *tiempo;

    int cant;

    //double medVV; double maxVV; double minVV;
    //double medT; double maxT; double minT;    
    //double medC; double maxC; double minC;
    //double medP; double maxP; double minP;
    //double medE; double maxE; double minE; 
    
public:

    aerogenerador (char nombre[]);
    ~aerogenerador();

    void leerArchivo();

    //viento
    double mediaViento();
    double maxViento();
    double minViento();

    //tension
    double mediaTension();
    double maxTension();
    double minTension();

    //corriente
    double mediaCorriente();
    double maxCorriente();
    double minCorriente();

    // Potencia
    double mediaPotencia();
    double maxPotencia();
    double minPotencia();

    //energia 
    double energia();
    double dineroInyectado();
    double correlacion();
    int contarCortes();

    void generarReporte();
};