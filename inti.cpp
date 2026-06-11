#include "inti.h"
#include <iostream>
#include <string.h>
#include <math.h>

aerogenerador :: aerogenerador(char nombre[])
{
    strcpy(nombreArchivo, nombre);

    tiempo = NULL;
    viento = NULL;
    tension = NULL;
    corriente = NULL;

    cant = 0; 
}

aerogenerador :: ~aerogenerador()
{
    delete [] tiempo;
    delete [] viento;
    delete [] tension;
    delete [] corriente;
}

void aerogenerador :: leerArchivo()
{
    FILE *f = fopen(nombreArchivo, "rb");
    if(f == NULL)
    {
        std :: cout << "Error al leer el archivo" << std :: endl;
        return;
    }
    fseek(f,0,SEEK_END);
    cant = ftell(f)/sizeof(double)/4;
    rewind(f);

    tiempo = new double [cant];
    viento = new double [cant];
    tension = new double [cant];
    corriente = new double [cant];

    for(int i = 0; i < cant; i++)
    {
        fread(&tiempo[i], sizeof(double), 1, f);
        fread(&viento[i], sizeof(double), 1, f);
        fread(&tension[i], sizeof(double), 1, f);
        fread(&corriente[i], sizeof(double), 1, f);
    }
    fclose(f);

}

//viento
double aerogenerador :: mediaViento()
{
    double suma = 0;
    for(int i=0;i<cant;i++)
    {
       suma += viento[i];
    }
    return suma/cant;
}

double aerogenerador :: maxViento()
{
    double max = viento[0];

    for(int i=1;i<cant;i++)
    {
        if(viento[i] > max)
        {
            max = viento[i];
        }
    }

    return max;
}

double aerogenerador::minViento()
{
    double min = viento[0];

    for(int i=1;i<cant;i++)
    {
        if(viento[i] < min)
        {
            min = viento[i];
        }
    }

    return min;
}

//tension
double aerogenerador :: mediaTension()
{
    double suma = 0;
    for(int i=0;i<cant;i++)
    {
       suma += tension[i];
    }
    return suma/cant;
}

double aerogenerador :: maxTension()
{
    double max = tension[0];

    for(int i=1;i<cant;i++)
    {
        if(tension[i] > max)
        {
            max = tension[i];
        }
    }

    return max;
}

double aerogenerador::minTension()
{
    double min = tension[0];

    for(int i=1;i<cant;i++)
    {
        if(tension[i] < min)
        {
            min = tension[i];
        }
    }

    return min;
}

//corriente
double aerogenerador :: mediaCorriente()
{
    double suma = 0;
    for(int i=0;i<cant;i++)
    {
       suma += corriente[i];
    }
    return suma/cant;
}

double aerogenerador :: maxCorriente()
{
    double max = corriente[0];

    for(int i=1;i<cant;i++)
    {
        if(corriente[i] > max)
        {
            max = corriente[i];
        }
    }

    return max;
}

double aerogenerador::minCorriente()
{
    double min = corriente[0];

    for(int i=1;i<cant;i++)
    {
        if(corriente[i] < min)
        {
            min = corriente[i];
        }
    }

    return min;
}

//potencia
double aerogenerador::mediaPotencia()
{
    double suma = 0;

    for(int i = 0; i < cant; i++)
    {
        suma += tension[i] * corriente[i];
    }

    return suma / cant;
}

double aerogenerador::maxPotencia()
{
    double max = tension[0] * corriente[0];

    for(int i = 1; i < cant; i++)
    {
        double p = tension[i] * corriente[i];

        if(p > max)
        {
            max = p;
        }
    }

    return max;
}

double aerogenerador::minPotencia()
{
    double min = tension[0] * corriente[0];

    for(int i = 1; i < cant; i++)
    {
        double p = tension[i] * corriente[i];

        if(p < min)
        {
            min = p;
        }
    }

    return min;
}

//energia
double aerogenerador::energia()
{
    double E = 0;

    for(int i = 0; i < cant - 1; i++)
    {
        double P = tension[i] * corriente[i];

        double dt = tiempo[i + 1] - tiempo[i];

        E += P * dt;
    }

    return E / (1000 * 3600);
}

double aerogenerador::dineroInyectado()
{
    double E = energia();

    double dinero = 0;

    if(E <= 50)
    {
        dinero = E * 4.9348;
    }
    else if(E <= 100)
    {
        dinero = 50 * 4.9348;

        dinero += (E - 50) * 4.8924;
    }
    else
    {
        dinero = 50 * 4.9348;

        dinero += 50 * 4.8924;
    }

    return dinero;
}

double aerogenerador::correlacion()
{
    double mediaX = mediaViento();

    double mediaY = mediaPotencia();

    double numerador = 0;

    double sumaX = 0;

    double sumaY = 0;

    for(int i = 0; i < cant; i++)
    {
        double x = viento[i];

        double y = tension[i] * corriente[i];

        numerador += (x - mediaX) * (y - mediaY);

        sumaX += (x - mediaX) * (x - mediaX);

        sumaY += (y - mediaY) * (y - mediaY);
    }

    return numerador / sqrt(sumaX * sumaY);
}

int aerogenerador::contarCortes()
{
    int cortes = 0;

    for(int i = 0; i < cant; i++)
    {
        double P = tension[i] * corriente[i];

        if(P < 10)
        {
            cortes++;
        }
    }

    return cortes;
}

void aerogenerador::generarReporte()
{
    FILE *f = fopen("report.txt", "w");

    if(f == NULL)
    {
        printf("ERROR AL CREAR REPORTE\n");
        return;
    }

    fprintf(f, "VIENTO\n");
    fprintf(f, "Media: %.2lf\n", mediaViento());
    fprintf(f, "Maximo: %.2lf\n", maxViento());
    fprintf(f, "Minimo: %.2lf\n\n", minViento());

    fprintf(f, "TENSION\n");
    fprintf(f, "Media: %.2lf\n", mediaTension());
    fprintf(f, "Maximo: %.2lf\n", maxTension());
    fprintf(f, "Minimo: %.2lf\n\n", minTension());

    fprintf(f, "CORRIENTE\n");
    fprintf(f, "Media: %.2lf\n", mediaCorriente());
    fprintf(f, "Maximo: %.2lf\n", maxCorriente());
    fprintf(f, "Minimo: %.2lf\n\n", minCorriente());

    fprintf(f, "POTENCIA\n");
    fprintf(f, "Media: %.2lf\n", mediaPotencia());
    fprintf(f, "Maximo: %.2lf\n", maxPotencia());
    fprintf(f, "Minimo: %.2lf\n\n", minPotencia());

    fprintf(f, "Energia generada: %.4lf kWh\n", energia());

    fprintf(f, "Dinero equivalente: $%.2lf\n", dineroInyectado());

    fprintf(f, "Correlacion: %.4lf\n", correlacion());

    fprintf(f, "Cortes: %d\n", contarCortes());

    fclose(f);
}