#include <iostream>
#include "inti.h"

using namespace std;

int main()
{
    aerogenerador a("wind_turbine.dat");

    a.leerArchivo();

    std :: cout << "Media viento: " << a.mediaViento() << std :: endl;
    std :: cout << "Max viento: " << a.maxViento() << std :: endl;
    std :: cout << "Min viento: " << a.minViento() << std :: endl;

    std :: cout << "Media tension: " << a.mediaTension() << std :: endl;
    std :: cout << "Max tension: " << a.maxTension() << std :: endl;
    std :: cout << "Min tension: " << a.minTension() << std :: endl;

    std :: cout << "Media corriente: " << a.mediaCorriente() << std :: endl;
    std :: cout << "Max corriente: " << a.maxCorriente() << std :: endl;
    std :: cout << "Min corriente: " << a.minCorriente() << std :: endl;

    std :: cout << "Media potencia: " << a.mediaPotencia() << std :: endl;
    std :: cout << "Max potencia: " << a.maxPotencia() << std :: endl;
    std :: cout << "Min potencia: " << a.minPotencia() << std :: endl;

    std :: cout << "Energia generada (kWh): " << a.energia() <<std :: endl;

    std :: cout << "Dinero equivalente: $" << a.dineroInyectado() << std :: endl;
    std :: cout << "Correlacion: " << a.correlacion()<< std :: endl;

    std :: cout << "Cantidad de cortes: " << a.contarCortes() << std :: endl;

    a.generarReporte();

    return 0;
}