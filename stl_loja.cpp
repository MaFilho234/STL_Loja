#include <iostream>
#include <string>
#include <vector>     
#include <list>       
#include <set>        
#include <map>        
#include <iomanip>    
#include <clocale>    
#include <windows.h>

using namespace std;

//Armazena os dados de um item do inventário.
class Produto {
private:
    string nome;
    string categoria;
    double preco;
    int estoque;

public:
    // Construtor: usado para criar um novo produto
    Produto(string n, string c, double p, int e)
        : nome(n), categoria(c), preco(p), estoque(e) {}

    // Funções get para acessar os dados privados
    string getNome() const { return nome; }
    string getCategoria() const { return categoria; }
    double getPreco() const { return preco; }
    int getEstoque() const { return estoque; }

    // Método para diminuir o estoque (usado na venda)
    void registrarVenda(int qtd) {
        if (qtd <= estoque) {
            estoque -= qtd;
        }
    }

    // Sobrecarga do operador para imprimir o Produto
    friend ostream& operator<<(ostream& os, const Produto& p) {
        os << "Produto: " << p.nome
           << " (Cat: " << p.categoria << ")"
           << " | Preço: R$ " << p.preco
           << " | Estoque: " << p.estoque;
        return os;
    }
};

//Gerencia todas as operações e containers da loja
class Inventario {
private:
    vector<Produto> produtos;
    set<string> categorias;
    map<string, int> contagemPorCategoria;
    map<string, double> valorPorCategoria;
    list<string> historicoVendas;

public:
    void adicionarProduto(const string& nome, const string& cat, double preco, int estoque) {
        Produto p(nome, cat, preco, estoque);
        produtos.push_back(p);
        categorias.insert(cat);
        contagemPorCategoria[cat]++;
        valorPorCategoria[cat] += (preco * estoque);
        cout << "ADICIONADO: " << p << endl;
    }
    
    void buscarProdutoPorNome(const string& nome) {
        cout << "\nBuscando por '" << nome << "' ---" << endl;
        // Usa um loop para percorrer o vector
        for (const auto& produto : produtos) {
            if (produto.getNome() == nome) {
                cout << "ENCONTRADO: " << produto << endl;
                return;
            }
        }
        cout << "Produto '" << nome << "' não encontrado." << endl;
    }
    
    void listarProdutosPorCategoria(const string& cat) {
        cout << "\nProdutos na Categoria: " << cat << " ---" << endl;
        bool found = false;

        for (const auto& produto : produtos) {
            if (produto.getCategoria() == cat) {
                cout << " - " << produto << endl;
                found = true;
            }
        }
        if (!found) {
            cout << "Nenhum produto encontrado nesta categoria." << endl;
        }
    }

    void calcularValorTotalInventario() {
        double total = 0.0;
        for (const auto& produto : produtos) {
            total += produto.getPreco() * produto.getEstoque();
        }
        cout << "\nValor Total do Inventário: R$ " << total << " ===" << endl;
    }

    void registrarVenda(const string& nome, int qtd) {
        cout << "\nTentativa de Venda: " << qtd << "x " << nome << " ---" << endl;

        for (auto& produto : produtos) {
            if (produto.getNome() == nome) {
                if (produto.getEstoque() >= qtd) {
                    
                    // 1. Remove do estoque
                    produto.registrarVenda(qtd);
                    // 2. Adiciona ao histórico
                    string registro = "Venda: " + to_string(qtd) + "x " + produto.getNome() + 
                                      " (Total: R$ " + to_string(produto.getPreco() * qtd) + ")";
                    historicoVendas.push_back(registro);
                    // 3. Atualiza o valor total da categoria no map
                    valorPorCategoria[produto.getCategoria()] -= (produto.getPreco() * qtd);
                    cout << "VENDA REGISTRADA: " << registro << endl;
                    cout << "Estoque atualizado: " << produto << endl;
                } else {
                    cout << "VENDA FALHOU: Estoque insuficiente. (Disponível: " 
                         << produto.getEstoque() << ")" << endl;
                }
                return;
            }
        }
        cout << "VENDA FALHOU: Produto '" << nome << "' não encontrado." << endl;
    }
    
    void exibirRelatorioCategorias() {
        cout << "\nRelatório de Categorias (maps e set)" << endl;
        for (const auto& cat : categorias) {
            cout << "Categoria: " << cat << endl;
            // Acessa os maps usando a categoria como chave
            cout << "  Qtd. de Tipos de Produto: " << contagemPorCategoria[cat] << endl;
            cout << "  Valor em Estoque: R$ " << valorPorCategoria[cat] << endl;
        }
    }
    
    void exibirHistoricoVendas() {
        cout << "\nHistórico de Vendas (list)" << endl;
        for (const auto& registro : historicoVendas) {
            cout << " - " << registro << endl;
        }
    }
};

//Testa todas as funcionalidades
int main() {
    SetConsoleOutputCP(1252);
    setlocale(LC_ALL, "pt-br");
    // Define a formatação de moeda para 2 casas decimais
    cout << fixed << setprecision(2);

    Inventario loja;

    cout << "\n1. ADICIONANDO PRODUTOS (vector)" << endl;
    loja.adicionarProduto("Notebook", "Eletrônicos", 3500.00, 5);
    loja.adicionarProduto("Mouse", "Eletrônicos", 150.00, 10);
    loja.adicionarProduto("Teclado", "Eletrônicos", 250.00, 8);
    loja.adicionarProduto("Café", "Alimentos", 20.00, 30);
    loja.adicionarProduto("Arroz", "Alimentos", 15.00, 50);

    cout << "\n2. BUSCANDO PRODUTOS (vector)" << endl;
    loja.buscarProdutoPorNome("Mouse");
    loja.buscarProdutoPorNome("Chocolate"); // Teste de falha

    cout << "\n3. LISTANDO POR CATEGORIA (vector)" << endl;
    loja.listarProdutosPorCategoria("Eletrônicos");
    loja.listarProdutosPorCategoria("Alimentos");

    cout << "\n4. CALCULANDO VALOR TOTAL (vector)" << endl;
    loja.calcularValorTotalInventario();

    cout << "\n5. REGISTRANDO VENDAS (list)" << endl;
    loja.registrarVenda("Notebook", 1);    // Sucesso
    loja.registrarVenda("Café", 10);   // Sucesso
    loja.registrarVenda("Mouse", 20);   // Falha (estoque)
    loja.registrarVenda("Pão", 5);      // Falha (não existe)
    
    cout << "\n6. RELATÓRIOS FINAIS (set/map)" << endl;
    loja.exibirRelatorioCategorias();
    loja.exibirHistoricoVendas();
    
    // Calcula o valor final após as vendas
    loja.calcularValorTotalInventario(); 

    return 0;
}