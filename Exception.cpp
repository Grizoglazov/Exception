// Задача 1. Простое исключение
#include <iostream>
#include <exception>

// Создаю пользовательский класс чтобы создавть своё исключение унаследовав логику из библиотечного класса std::exception
class bad_length :public std::exception {

public:
	const char* what() const noexcept override { return "Вы ввели слово запретной длины! До свидания"; }
};


int function(std::string, int);

int main() {

	setlocale(LC_CTYPE, "RU.UTF-8");

	std::cout << "Введите запретную длину: ";
	int length;
	std::cin >> length;

	while (true) {

		std::cout << "Введите слово: ";
		std::string name;
		std::cin >> name;
		try
		{
			int result{ function(name, length) };
			std::cout << "Длина слова " << "\"" << name << "\" " << "равна " << result << std::endl;
		}
		catch (const bad_length& e) {
			std::cout << e.what() << std::endl;
			break;
		}
	}

	return 0;
}

int function(std::string str, int forbidden_length) {

	int size{ static_cast<int>(str.size()) };
	if (size == forbidden_length) throw bad_length();
	return size;
}