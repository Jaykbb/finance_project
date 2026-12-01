#include <iostream>
#include <fstream>
#include <sstream>
#include <vector>
#include <string>
#include <cmath>

// Structure plate (SoA) : chaque colonne est un vecteur contigu en mémoire
struct MarketData {
    std::vector<std::string> dates;
    std::vector<double> close;
    std::vector<double> high;
    std::vector<double> low;
    std::vector<double> open;
    std::vector<long long> volume;
};

MarketData load_csv(const std::string& filepath) {
    MarketData data;
    std::ifstream file(filepath);
    
    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir " << filepath << "\n";
        return data;
    }

    std::string line;
    // 1. Ignorer la première ligne (l'en-tête : Date,Close,High,Low,Open,Volume)
    std::getline(file, line);

    // 2. Lire chaque ligne de données
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line); 
        std::string token;

        // Extraire chaque colonne séparée par une virgule
        std::getline(ss, token, ',');
        data.dates.push_back(token);

        std::getline(ss, token, ',');
        data.close.push_back(std::stod(token));

        std::getline(ss, token, ',');
        data.high.push_back(std::stod(token));

        std::getline(ss, token, ',');
        data.low.push_back(std::stod(token));

        std::getline(ss, token, ',');
        data.open.push_back(std::stod(token));

        std::getline(ss, token, ',');
        data.volume.push_back(std::stoll(token));
    }

    return data;
}

// Étape 2 : Premier calcul quantitatif (rendements logarithmiques)
std::vector<double> compute_log_returns(const std::vector<double>& prices) {
    std::vector<double> returns(prices.size(), 0.0);
    for (size_t i = 1; i < prices.size(); ++i) {
        returns[i] = std::log(prices[i] / prices[i - 1]);
    }
    return returns;
}

int main() {
    MarketData spy = load_csv("market_data.csv");

    if (spy.close.empty()) {
        return 1;
    }

    std::cout << "Lignes chargees : " << spy.close.size() << "\n";
    std::cout << "Premiere date : " << spy.dates.front() << " | Close : " << spy.close.front() << "\n";
    std::cout << "Derniere date : " << spy.dates.back()  << " | Close : " << spy.close.back()  << "\n";

    std::vector<double> log_returns = compute_log_returns(spy.close);
    std::cout << "Log-return jour 2 (" << spy.dates[1] << ") : " << log_returns[1] << "\n";

    return 0;
}