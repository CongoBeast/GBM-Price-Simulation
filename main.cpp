#include <iostream>
#include <vector>
#include <random>
#include <cmath>
#include <numeric>

using namespace std;

vector<double> simulate_gbm_path(double S0, double mu, double sigma, double dt, int steps){
	vector<double> path(steps + 1);
	path[0] = S0;
	
	random_device rd;
	mt19937 gen(rd());
	normal_distribution<> Z(0.0, 1.0);
	
	for (int i = 1; i<= steps; i++){
		double w = Z(gen);
		path[i] = path[i - 1] * exp((mu - 0.5 * sigma * sigma ) * dt + sigma * sqrt(dt) * w);
	}	
	return path;
}

int main(){
	double S0,mu, sigma, T;
	int steps, n_paths;
	
	cout<< "Geometric Brownian Motion Simulator === \n\n";
	
	cout<< "Initial stock price S0: ";
	cin>> S0;
	
	cout<< "Drift (mu): ";
	cin>> mu;
	
	cout<< "Volality (sigma)";
	cin >> sigma;
	
	cout<< "Total time in years:";
	cin>> T;
	
	cout<< "Number of time steps: ";
	cin>> steps;
	
	cout<< "Number of simulated paths:";
	cin>> n_paths;
	
	double dt = T / steps;
	
	vector<double> terminal_prices;
	terminal_prices.reserve(n_paths);
	
	cout<< "\nSimulating " << n_paths << "paths...\n";
	
	for(int i=0;i<n_paths;i++){
		//TODO
		auto path = simulate_gbm_path(S0, mu, sigma, dt, steps);
		terminal_prices.push_back(path.back());
	}
	
	double sum = accumulate(terminal_prices.begin(), terminal_prices.end(), 0.0);
	double avg_terminal = sum / n_paths;
	
	double log_return_sum = 0.0;
	for (double ST: terminal_prices){
		log_return_sum += log(ST/S0);
	}
	double avg_log_return = log_return_sum / n_paths;
	
	cout<< "\n=== Results === \n";
	cout<< "Average terminal price: " << avg_terminal << "\n";
	cout<< "Estimated expected log-return: " << avg_log_return << "\n";
	cout<< "Estimated expected % return: " << (exp(avg_log_return) - 1.0) * 100.0 << "%\n";
	
	cout<< "\nSimulation complete.\n";
	
	return 0;
}
