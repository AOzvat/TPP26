#include <iostream>
#include <fstream>
#include <cmath>
#include <iomanip>
using namespace std;

//class Storage {
//private:
//    double* data;
//    int size;
//
//public:
//    Storage() : data(nullptr), size(0) {}
//    ~Storage() { delete[] data; }
//    void setData(double value);
//    double getPrevious(int index) { return data[index - 1]; }
//    void print();
//};
//
//void Storage::setData(double value) {
//    double* newData = new double[size + 1];
//
//    for (int i = 0; i < size; i++) {
//        newData[i] = data[i];
//    }
//
//    newData[size] = value;
//
//    delete[] data;
//    data = newData;
//    size++;
//}
//
//void Storage::print() {
//    for (int i = 0; i < size; i++) {
//        cout << i + 1 << " " << data[i] << endl;
//    }
//}

double readValue(ifstream& file) {
	double value;
	file >> value;

	if (file.peek() == ',') {
		file.ignore();
	}

	return value;
}

int main() {
	 ifstream net("P-ET.csv");
	 ifstream coef("noise_K.csv");
	 ifstream mP("noise_mP.csv");
	 ifstream S0("noise_S0_ens.csv");

	 if (!net.is_open() || !coef.is_open() ||
		 !mP.is_open() || !S0.is_open()) {
		 cout << "Error opening file!" << endl;
		 return 1;
	 }


	double ensemble[51][30];
	int j = 0;
	
	while (S0) {
		double noiseS0 = readValue(S0);
		ensemble[0][j] = 2.0 + 6.0 * noiseS0;
		j++;
	}

	int size = j;

	double net_value;
	
	for (int i = 1; i <= 50; i++) {

		if (!(net >> net_value)) {
			cout << "Not enough P-E values!" << endl;
			return 1;
		}
		j = 0;

		while(j < size) {
			double coef_value = readValue(coef);
			double mP_value = readValue(mP);

			double K = 0.01 + coef_value * 0.98;

			ensemble[i][j] = ensemble[i - 1][j] * (1 - K) + mP_value * net_value;

			j++;
		}
		coef.clear();  coef.seekg(0);
		mP.clear();    mP.seekg(0);
	}

	//for (int i = 0; i <= 50; i++) {
	//	for (int j = 0; j < size; j++) {
	//		cout << setprecision(3) << ensemble[i][j] << " ";
	//	}
	//	cout << endl;
	//}

	double mean[51];
	for (int i = 0; i <= 50; i++) {
		double sum = 0;
		for (int j = 0; j < size; j++) {
			sum += ensemble[i][j];
		}
		mean[i] = sum / size;
	}

	double spread[51];
	for (int i = 0; i <= 50; i++) {
		double sumSq = 0;
		for (int j = 0; j < size; j++) {
			double diff = ensemble[i][j] - mean[i];
			sumSq += diff * diff;
		}
		spread[i] = sqrt(sumSq / (size - 1));
	}

	cout << fixed << setprecision(3);
	cout << setw(3) << "i"
		<< setw(9) << "mean"
		<< setw(9) << "spread" << endl;
	for (int i = 0; i <= 50; i++) {
		cout << setw(3) << i + 1
			<< setw(9) << mean[i]
			<< setw(9) << spread[i] << endl;
	}

	net.close();
	coef.close();
	mP.close();
	S0.close();


	ofstream output("results.csv");
	output << "time,mean,spread\n";

	for (int i = 0; i <= 50; i++) {
		output << i + 1 << ","
			<< fixed << setprecision(6)
			<< mean[i] << ","
			<< spread[i] << "\n";
	}
	output.close();


	ofstream matrix("matrix.csv");
	for (int i = 0; i <= 50; i++) {
		for (int j = 0; j < size; j++) {
			matrix << fixed << setprecision(2) << ensemble[i][j];

			if (j < size - 1) matrix << ",";
		}
		matrix << endl;
	}
	matrix.close();

	return 0;
}