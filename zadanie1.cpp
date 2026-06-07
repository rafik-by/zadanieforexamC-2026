#include <iostream>
#include <fstream>
#include <list>

const int MAX = 100;

struct Vypusk
{
	char Fio[::MAX];
	float overral;
	int age;
};

Vypusk FindSenior(Vypusk* g, int n)
{	
	int max = 0;
	int senior = 0 ;
	for(int i = 0; i < 4 ; i++)
	{
		if(g[i].age > max)
		{
			senior = i;
			max = g[i].age;
		}
	}
	return g[senior];
}

void FindOverralSenior(Vypusk* g, int n, std::list<int> &l1)
{
	float max = g[0].overral;
	l1.push_back(0);
	for (int i = 0; i < 4; i++)
	{
		if (g[i].overral > max)
		{
			l1.push_back(i);
			max = g[i].overral;
		}
	}
	for(int i = 0; i < l1.size(); i++)
	{
		if(g[i].overral<max)
		{
			l1.pop_front();
		}
	}
}

void VvodInFile(Vypusk* g)
{
	std::ofstream file("file.bin", std::ios::binary);
	if(file.is_open())
	{
		file.write(reinterpret_cast<char *>(g), 4 * sizeof(Vypusk));
	file.close(); 
	}
	
}

void VyvodInFile()
{
	std::ifstream file("file.bin", std::ios::binary | std::ios::app );
	if(file.is_open())
	{
		Vypusk temp = {};
		while (file.read(reinterpret_cast<char*>(&temp), sizeof(Vypusk))) {
			std::cout << "\nВозраст выпускника: " << temp.age;
			std::cout << "\nОценка выпускника: " << temp.overral;
			std::cout << "\nФИО выпускника: " << temp.Fio << "\n";
		}
	file.close();
	}
	

}




void Vvod(Vypusk &g)
{
		std::cout << "Введите возраст выпускника: ";
		std::cin>>g.age;
		std::cout << "Введите балл выпускника: ";
		std::cin >> g.overral;
		std::cin.ignore();
		std::cout << "Введите фио выпускника: ";
		std::cin.getline(g.Fio, MAX);

};

void Vyvod(Vypusk &g)
{
		std::cout <<"возраст выпускника: " << g.age;
		std::cout <<"\nбалл выпускника: " << g.overral;
		std::cout <<"\nфио выпускника: " << g.Fio<< std::endl;
};


int main()
{
	std::list<int> l1;
	setlocale(LC_ALL, "rus");
	Vypusk* vypuskniki;
	vypuskniki = new Vypusk[4];
	std::cout << "Ввод 4 выпускников:\n";
	for(int i = 0; i < 4; i++ )
	{
		std::cout << i+1 << "\n";
		Vvod(vypuskniki[i]);
	}

	for (int i = 0; i < 4; i++)
	{
		std::cout << i + 1 << "\n";
		Vyvod(vypuskniki[i]);
	}

		VvodInFile(vypuskniki);

		VyvodInFile();


	Vypusk h = FindSenior(vypuskniki, 4);

	std::cout << "самый старший выпускник: ";
	Vyvod(h);

	FindOverralSenior(vypuskniki, 4, l1);
	
	std::cout << "Выпускник(и) с высшим баллом: ";
	for(const int sen : l1)
	{
		Vyvod(vypuskniki[sen]);
	}

	std::cout << "\n";

	std::ofstream later("file.bin", std::ios::binary | std::ios::trunc);
	if(later.is_open())
	{
		std::cout << "Файл очищен";
		later.close();
	}
	else
	{
		std::cout << "Файл не очищен";
	}
}