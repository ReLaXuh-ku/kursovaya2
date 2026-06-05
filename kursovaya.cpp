#include <iostream>
#include <cstdlib>
#include <ctime>
#include <chrono>
#include <vector>
#include <fstream>
#include <string>
#include <queue>
using namespace std;
using namespace chrono;
struct tree
{
	int key;
	tree* left;
	tree* right;
};
void max_chain_out(tree* root, int amount)
{
	int score = 0;
	vector <int> scores;
	tree* current = root;
	int i = 0;
	while (amount)
	{
		if (current->left and current->right)
		{
			cout << current->key << ' ';
			current = current->left;
			score++;
		}
		if (current->left and !current->right)
		{
			cout << current->key << ' ';
			current = current->left;
			score++;
		}
		if (!current->left and current->right)
		{
			cout << current->key << ' ';
			current = current->right;
			score++;
		}
		if (!current->left and !current->right)
		{
			cout << current->key << ' ';
			scores.push_back(score);
			cout << endl;
			score = 0;
			tree* prev = root;
			while (prev->left != current and prev->right != current)
			{
				if (current->key > prev->key) prev = prev->right;
				if (current->key < prev->key) prev = prev->left;
			}
			if (prev->left == current)
			{
				current = prev;
				current->left = 0;
				current = root;
				amount--;
				continue;
			}
			if (prev->right == current)
			{
				current = prev;
				current->right = 0;
				current = root;
				amount--;
				continue;
			}
			
		}
		
	}
}
bool tree_push(tree* root, int value)
{
	if (value < root->key and root->left)
	{
		tree_push(root->left, value);
	}
	if (value > root->key and root->right)
	{
		tree_push(root->right, value);
	}
	if (value == root->key)
	{
		return 0;
	}
	if (value < root->key and !root->left)
	{
		tree* leaf = new tree;
		leaf->key = value;
		leaf->right = 0;
		leaf->left = 0;
		root->left = leaf;
		return 1;
	}
	if (value > root->key and !root->right)
	{
		tree* leaf = new tree;
		leaf->key = value;
		leaf->right = 0;
		leaf->left = 0;
		root->right = leaf;
		return 1;
	}
}
tree* random_creation(int amount)
{
	tree* root = new tree;
	root->left = 0;
	root->right = 0;
	root->key = rand() % 199 - 99;
	amount--;
	int value;
	for (int i = 0; i < amount; i++)
	{
		value = rand() % 199 - 99;
		tree_push(root, value);
	}
	return root;
}
tree* vector_creation()
{
	vector <int> queue;
	int value;
	while (true)
	{
		cin >> value;
		if (value == -99999) break;
		queue.push_back(value);
	}
	tree* root = new tree;
	root->key = queue[0];
	root->right = 0;
	root->left = 0;
	for (int i = 1; i < queue.size(); i++)
	{
		tree_push(root, queue[i]);
	}
	return root;
}
tree* file_creation()
{
	ifstream file;
	file.open("C:\\Users\\User\\source\\course\\kursovaya\\values.txt");
	if (!file.is_open())
	{
		cout << "Не удалось открыть файл" << endl;
		return 0;
	}
	string str;
	vector <int> values;
	int value;
	while (!file.eof())
	{
		getline(file, str);
		value = stoi(str);
		values.push_back(value);
	}
	file.close();
	tree* root = new tree;
	root->key = values[0];
	root->left = 0;
	root->right = 0;
	for (int i = 1; i < values.size(); i++)
	{
		tree_push(root, values[i]);
	}
	return root;
}
void straight_out(tree* root) 
{
	if (root) 
	{
		cout << root->key << " ";
		straight_out(root->left);
		straight_out(root->right);
	}
}
void reverse_out(tree* root) 
{
	if (root) 
	{
		reverse_out(root->left);
		reverse_out(root->right);
		cout << root->key << " ";
	}
}
void wide_out(tree* root)
{
	queue <tree*> q;
	q.push(root);
	while (!q.empty())
	{
		tree* current = q.front();
		q.pop();
		cout << current->key << ' ';
		if (current->left != nullptr) q.push(current->left);
		if (current->right != nullptr) q.push(current->right);
	}
}
void print(tree* root, int level = 0)
{
	if (root == nullptr)
		return;

	print(root->right, level + 1);

	for (int i = 0; i < level; i++)
		std::cout << "    ";

	cout << "->" << root->key << std::endl;

	print(root->left, level + 1);
}
tree* search(int value, tree* root)
{
	if (value == root->key) return root;
	if (value < root->key and root->left) search(value, root->left);
	if (value > root->key and root->right) search(value, root->right);
	if (value < root->key and !root->left) return 0;
	if (value > root->key and !root->right) return 0;
}
void clear()
{
	cout << "\033[2J\033[1;1H";
}
void pause()
{
	cout << "Введите Enter, чтобы продолжить" << endl;
	cin.ignore(numeric_limits<streamsize>::max(), '\n');
	cin.get();
}
int main()
{
	setlocale(LC_ALL, "Russian");
	srand(time(0));
	tree* root = 0;
	int amount;
	short choice;
	cout << "Введите способ создания бинарного дерева поиска:\n1 - случайными N числами\n2 - вручную (пока не напишите -99999)\n3 - читка из файла" << endl;
	cin >> choice;
	if (choice == 1)
	{
		cout << "Введите количество элементов" << endl;
		cin >> amount;
		auto start = steady_clock::now();
		root = random_creation(amount);
		auto end = steady_clock::now();
		auto duration = duration_cast<microseconds>(end - start);
		cout << "Операция создания дерева заняла " << duration.count() << " микросекунд" << endl;
		cout << "\n\n\n\n\n\n";
		print(root);
		cout << "\n\n\n";
		pause();
		clear();
	}
	if (choice == 2)
	{
		cout << "Введите элементы дерева через Enter (-99999 это стоп слово)" << endl;
		auto start = steady_clock::now();
		root = vector_creation();
		auto end = steady_clock::now();
		auto duration = duration_cast<microseconds>(end - start);
		cout << "Операция создания дерева заняла " << duration.count() << " микросекунд" << endl;
		cout << "\n\n\n\n\n\n";
		print(root);
		cout << "\n\n\n";
		pause();
		clear();
	}
	if (choice == 3)
	{
		auto start = steady_clock::now();
		root = file_creation();
		auto end = steady_clock::now();
		auto duration = duration_cast<microseconds>(end - start);
		cout << "Операция создания дерева заняла " << duration.count() << " микросекунд" << endl;
		cout << "\n\n\n\n\n";
		print(root);
		cout << "\n\n\n";
		pause();
		clear();
	}
	print(root);
	cout << "\n\n\n";
	cout << "Введите элемент для вставки" << endl;
	cin >> choice;
	auto start = steady_clock::now();
	tree_push(root, choice);
	auto end = steady_clock::now();
	auto duration = duration_cast<microseconds>(end - start);
	cout << "Операция вставки заняла " << duration.count() << " микросекунд" << endl;
	cout << "\n\n\n\n\n";
	print(root);
	cout << "\n\n\n";
	pause();
	clear();
	print(root);
	cout << "\n\n\n";
	cout << "Введите элемент, который хотели бы найти" << endl;
	cin >> choice;
	auto start1 = steady_clock::now();
	if (!search(choice, root)) cout << "Элемент не найден" << endl;
	else
	{
		cout << search(choice, root);
	}
	cout << endl;
	auto end1 = steady_clock::now();
	auto duration1 = duration_cast<microseconds>(end1 - start1);
	cout << "Операция поиска заняла " << duration1.count() << " микросекунд" << endl;
	pause();
	clear();
	print(root);
	cout << "\n\n\n\n\n";
	cout << "Прямой обход дерева" << endl;
	straight_out(root);
	cout << endl;
	cout << "Обратный обход дерева" << endl;
	reverse_out(root);
	cout << endl;
	cout << "Обход дерева в ширину" << endl;
	wide_out(root);
	cout << endl;
	pause();
	clear();
	return 0;
}