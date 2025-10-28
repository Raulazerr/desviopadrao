#include <iostream>
#include <vector>
#include <cmath>
#include <omp.h>

int main() {
    std::vector<double> xi = {152, 156, 160};
    std::vector<int> fi = {3, 4, 8};
    int n = fi.size();

    double soma_fx = 0.0, soma_f = 0.0;

    double inicio = omp_get_wtime();

    // Cálculo da média
    #pragma omp parallel for reduction(+:soma_fx, soma_f)
    for (int i = 0; i < n; ++i) {
        soma_fx += fi[i] * xi[i];
        soma_f += fi[i];
    }

    double media = soma_fx / soma_f;

    // Cálculo do desvio padrão
    double soma_fdif = 0.0;

    #pragma omp parallel for reduction(+:soma_fdif)
    for (int i = 0; i < n; ++i) {
        double dif = xi[i] - media;
        soma_fdif += fi[i] * (dif * dif);
    }

    double desvio = std::sqrt(soma_fdif / soma_f);
    double cv = (desvio / media) * 100.0;

    double fim = omp_get_wtime();

    std::cout << "===== Coeficiente de Variacao (OpenMP) =====\n";
    std::cout << "Media: " << media << " cm\n";
    std::cout << "Desvio padrao: " << desvio << " cm\n";
    std::cout << "Coeficiente de variacao: " << cv << " %\n";
    std::cout << "Tempo de execucao paralelo: " << fim - inicio << " segundos\n";

    return 0;
}
