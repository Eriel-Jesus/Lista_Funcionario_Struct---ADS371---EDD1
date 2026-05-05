#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <algorithm>

using namespace std;

struct Funcionario {
    int prontuario;
    string nome;
    double salario;
};

// Aqui é a parte de busca usando prontuario. Se achar, retorna o i, se nao, retorna -1;
// O i vai ser usado na funcao pesquisar, onde o valor vai ser atribuido a uma variavel.
int buscarIndice(const vector<Funcionario>& lista, int prontuario) {
    for (size_t i = 0; i < lista.size(); i++) {
        if (lista[i].prontuario == prontuario) return i;
    }
    return -1;
}

void incluir(vector<Funcionario>& lista) {
    Funcionario f;
    cout << "\nProntuario: ";
    cin >> f.prontuario;

	//Se já tiver um funcionario com o mesmo prontuario, não tem porque continuar, então já avisa o erro e retorna.
    if (buscarIndice(lista, f.prontuario) != -1) {
        cout << "Erro: Ja existe um funcionario com este prontuario!" << endl;
        return;
    }
    
    cout << "Nome: ";
    cin >> f.nome;
    cout << "Salario: ";
    cin >> f.salario;

	//O push_back é a função que adiciona um elemento no final do vetor.
	//O funcionario f, que foi preenchido com os dados do usuário, é adicionado à lista de funcionários.
    lista.push_back(f);
    cout << "Funcionario cadastrado com sucesso!" << endl;
}

void excluir(vector<Funcionario>& lista) {
    int p;
	//Aqui, o usuário é solicitado a digitar o prontuario do funcionário que deseja excluir.
    cout << "\nDigite o prontuario para excluir: ";
    cin >> p;

    int indice = buscarIndice(lista, p);
    if (indice != -1) {

		//A função erase é para remover um elemento.
		//O argumento lista.begin() + indice aponta para o elemento a ser removido.
		//Partindo do início da lista e avançando o número de posições igual ao índice.
		//Aonde parar, vai ser removido o funcionario com o prontuario correspondente.

        lista.erase(lista.begin() + indice);
        cout << "Funcionario removido!" << endl;
    }
	//Se o indice for -1, não encontrou nada, então avisa e encerrra a função.
    else {
        cout << "Funcionario nao encontrado." << endl;
    }
}

void pesquisar(const vector<Funcionario>& lista) {
    int p;
    cout << "\nDigite o prontuario para pesquisa: ";
    cin >> p;

	//Aqui, o indice vai ser o valor retornado pela funcao buscarIndice. 
    //Se for -1, nao encontrou, se for diferente de -1, encontrou.
    //E o valor do indice pode ser usado para acessar os dados do funcionario.
    int indice = buscarIndice(lista, p);
    if (indice != -1) {
        cout << "Nome: " << lista[indice].nome << endl;
        cout << "Salario: R$ " << fixed << setprecision(2) << lista[indice].salario << endl;
    }
    else {
        cout << "Funcionario nao encontrado." << endl;
    }
}

void listar(const vector<Funcionario>& lista) {

    //Se a lista tiver vazia, não perde tempo e já avisa.
    if (lista.empty()) {
        cout << "\nLista vazia." << endl;
        return;
    }

    double totalSalarios = 0;
    cout << "\n--- Relatorio de Funcionarios ---" << endl;
    //Essa formatação é pra organizar.
	//left alinha à esquerda e o setw define a quantia de caracteres pra exibir.
    cout << left << setw(12) << "Prontuario" << setw(20) << "Nome" << "Salario" << endl;

	//Aqui, o loop percorre a lista de funcionarios.
	//Para cada funcionario, ele imprime o prontuario, nome e salario já formatados.
	//E também acumula o salario total para mostrar no final.
    for (const auto& f : lista) {
        cout << left << "|" << setw(12) << f.prontuario
            << "|" << setw(20) << f.nome
			//O fixed é pra mostrar o numero com a quantidade de casas decimais definida 
            //É definido pelo setprecision, que nesse caso é 2.
            << "|R$ " << fixed << setprecision(2) << f.salario << endl;
        totalSalarios += f.salario;
    }

    cout << "---------------------------------" << endl;
	//Como foi definido o total de casas decimais como 2... 
    //O total de salarios também vai ser mostrado com 2 casas decimais.
    cout << "Total da Folha de Pagamento: R$ " << totalSalarios << endl;
}


int main() {
    vector<Funcionario> lista;
    int opcao;
    do {
        system("cls");
        cout << "\n--- Gestao de Funcionarios ---" << endl;
        cout << "1. Incluir" << endl;
        cout << "2. Excluir" << endl;
        cout << "3. Pesquisar" << endl;
        cout << "4. Listar" << endl;
        cout << "0. Sair" << endl;
        cout << "Escolha uma opcao: ";
        cin >> opcao;

        switch (opcao) {
            case 1: incluir(lista); 
                break;
            case 2: excluir(lista);
                break;
            case 3: pesquisar(lista); 
                break;
            case 4: listar(lista); 
                break;
			case 0: cout << "Ate a proxima." << endl;
                break;
			default: cout << "Opcao invalida!" << endl;
        }
		system("pause");
    } while (opcao != 0);
	
}
