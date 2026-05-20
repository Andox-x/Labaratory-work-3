#include "matrix.cpp"
int main() {
	size_t i,j;
	std::cout << "Enter count of rows and columns:"<< std::endl;
	try
	{
		std::cin >> i >> j;
		matrix<double> m{i,j};
		m.input();
		std::cout << "Original matrix:"<< std::endl;
		m.print();
		m.Gauss();
		std::cout << "Transormed matrix:"<< std::endl;
		m.print();
		m.comp_check();
		std::cout << "Solution:"<< std::endl;
		m.solution();
	}
	catch(int){
		std::cout << "The system is incompatible, there are no solutions."<< std::endl;
	}
	
}