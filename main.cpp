#include <iostream>
#include <sstream>
#include <string>
#include <chrono>
#include <cstdio>

#include "Managers.cpp"

std::string descricaoSituacao(SituacaoContrato s){
    switch (s)
    {
    case SituacaoContrato::EmElaboracao:
        return "Em elaboracao";
    case SituacaoContrato::Elaborado:
        return "Elaborado";
    case SituacaoContrato::AguardandoAssinatura:
        return "Aguardando assinatura";
    case SituacaoContrato::Vigente:
        return "Vigente";
    case SituacaoContrato::Cancelado:
        return "Cancelado";
    }
    return "?";
}

std::string obterTexto(){
    std::string texto;
    if (!std::getline(std::cin, texto))
        return "";
    if (!texto.empty() && texto.back() == '\r')
        texto.pop_back();
    return texto;
}

template <typename T>
T obterNumero(){
    T numero{};
    while (true)
    {
        if (std::cin >> numero)
        {
            std::cin.ignore(10000, '\n');
            return numero;
        }
        if (std::cin.eof())
            return T{};
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Valor invalido, digite novamente: ";
    }
}

std::string obterTextoOpcional(const std::string &atual){
    std::string texto = obterTexto();
    return texto.empty() ? atual : texto;
}

template <typename T>
T obterNumeroOpcional(T atual){
    while (true)
    {
        std::string linha = obterTexto();
        if (linha.empty())
            return atual;
        std::istringstream iss(linha);
        T valor{};
        char resto;
        if ((iss >> valor) && !(iss >> resto))
            return valor;
        if (std::cin.eof())
            return atual;
        std::cout << "Valor invalido, digite novamente (Enter mantem atual): ";
    }
}

std::chrono::year_month_day parsearData(const std::string &linha){
    int dia, mes, ano;
    if (std::sscanf(linha.c_str(), "%d%*[ /-]%d%*[ /-]%d", &dia, &mes, &ano) != 3)
        return std::chrono::year_month_day{};
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12)
        return std::chrono::year_month_day{};
    return std::chrono::year_month_day{std::chrono::year{ano}, std::chrono::month{(unsigned)mes}, std::chrono::day{(unsigned)dia}};
}

std::chrono::year_month_day obterData(){
    return parsearData(obterTexto());
}

std::chrono::year_month_day obterDataOpcional(const std::chrono::year_month_day &atual){
    std::string linha = obterTexto();
    if (linha.empty())
        return atual;
    return parsearData(linha);
}

std::string formatarData(const std::chrono::year_month_day &data){
    if (data == std::chrono::year_month_day{} || !data.ok())
        return "(nao informada)";
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%02u/%02u/%04d",
                  (unsigned)data.day(),
                  (unsigned)data.month(),
                  (int)data.year());
    return std::string(buf);
}

bool confirmarAcao(const std::string &mensagem){
    std::cout << mensagem << " (s/n): ";
    std::string resp = obterTexto();
    return resp == "s" || resp == "S";
}

DadosEndereco extrairDadosEndereco(const Endereco *e){
    DadosEndereco d;
    if (e == nullptr)
        return d;
    d.numero = e->getNumero();
    d.complemento = e->getComplemento();
    d.cep = e->getCEP();
    if (e->getLogradouro() != nullptr)
    {
        d.logradouroNome = e->getLogradouro()->getNome();
        if (e->getLogradouro()->getTipoLogradouro() != nullptr)
        {
            d.tipoLogradouroNome = e->getLogradouro()->getTipoLogradouro()->getNome();
            d.tipoLogradouroApelido = e->getLogradouro()->getTipoLogradouro()->getApelido();
        }
    }
    if (e->getMunicipio() != nullptr)
    {
        d.municipioNome = e->getMunicipio()->getNome();
        if (e->getMunicipio()->getEstado() != nullptr)
        {
            d.estadoNome = e->getMunicipio()->getEstado()->getNome();
            d.estadoSigla = e->getMunicipio()->getEstado()->getSigla();
        }
    }
    return d;
}

DadosEndereco obterEndereco(){
    DadosEndereco d;
    std::cout << "--- Endereco ---" << std::endl;
    std::cout << "Tipo de logradouro (ex: Rua, Avenida): ";
    d.tipoLogradouroNome = obterTexto();
    std::cout << "Apelido do tipo de logradouro (ex: R., Av.): ";
    d.tipoLogradouroApelido = obterTexto();
    std::cout << "Logradouro: ";
    d.logradouroNome = obterTexto();
    std::cout << "Numero: ";
    d.numero = obterNumero<int>();
    std::cout << "Complemento: ";
    d.complemento = obterTexto();
    std::cout << "CEP: ";
    d.cep = obterTexto();
    std::cout << "Municipio: ";
    d.municipioNome = obterTexto();
    std::cout << "Estado (nome): ";
    d.estadoNome = obterTexto();
    std::cout << "Estado (sigla): ";
    d.estadoSigla = obterTexto();
    return d;
}

DadosEndereco obterEnderecoOpcional(const Endereco *atual){
    DadosEndereco d = extrairDadosEndereco(atual);
    if (!confirmarAcao("Deseja alterar o endereco?"))
        return d;

    std::cout << "--- Alterar Endereco (Enter mantem atual) ---" << std::endl;
    std::cout << "Tipo de logradouro [" << d.tipoLogradouroNome << "]: ";
    d.tipoLogradouroNome = obterTextoOpcional(d.tipoLogradouroNome);
    std::cout << "Apelido do tipo [" << d.tipoLogradouroApelido << "]: ";
    d.tipoLogradouroApelido = obterTextoOpcional(d.tipoLogradouroApelido);
    std::cout << "Logradouro [" << d.logradouroNome << "]: ";
    d.logradouroNome = obterTextoOpcional(d.logradouroNome);
    std::cout << "Numero [" << d.numero << "]: ";
    d.numero = obterNumeroOpcional<int>(d.numero);
    std::cout << "Complemento [" << d.complemento << "]: ";
    d.complemento = obterTextoOpcional(d.complemento);
    std::cout << "CEP [" << d.cep << "]: ";
    d.cep = obterTextoOpcional(d.cep);
    std::cout << "Municipio [" << d.municipioNome << "]: ";
    d.municipioNome = obterTextoOpcional(d.municipioNome);
    std::cout << "Estado (nome) [" << d.estadoNome << "]: ";
    d.estadoNome = obterTextoOpcional(d.estadoNome);
    std::cout << "Estado (sigla) [" << d.estadoSigla << "]: ";
    d.estadoSigla = obterTextoOpcional(d.estadoSigla);
    return d;
}

void exibirEndereco(const Endereco *e, const std::string &prefixo = "  "){
    if (e == nullptr)
    {
        std::cout << prefixo << "Endereco: (nao informado)" << std::endl;
        return;
    }
    DadosEndereco d = extrairDadosEndereco(e);
    std::cout << prefixo << "Endereco: ";
    if (!d.tipoLogradouroNome.empty())
        std::cout << d.tipoLogradouroNome << " ";
    if (!d.tipoLogradouroApelido.empty())
        std::cout << "(" << d.tipoLogradouroApelido << ") ";
    std::cout << d.logradouroNome << ", " << d.numero;
    if (!d.complemento.empty())
        std::cout << " - " << d.complemento;
    std::cout << " | CEP: " << d.cep << " | " << d.municipioNome;
    if (!d.estadoNome.empty() || !d.estadoSigla.empty())
        std::cout << " - " << d.estadoNome << " (" << d.estadoSigla << ")";
    std::cout << std::endl;
}

void exibirPessoa(const Pessoa *p, const std::string &prefixo = "  "){
    if (p == nullptr)
    {
        std::cout << prefixo << "(sem dados pessoais)" << std::endl;
        return;
    }
    std::cout << prefixo << "Nome:       " << p->getNome() << std::endl;
    if (const PessoaFisica *pf = dynamic_cast<const PessoaFisica *>(p))
    {
        std::cout << prefixo << "Tipo:       Pessoa Fisica" << std::endl;
        std::cout << prefixo << "CPF:        " << pf->getCPF() << std::endl;
        std::cout << prefixo << "RG:         " << pf->getRG() << std::endl;
    }
    else if (const PessoaJuridica *pj = dynamic_cast<const PessoaJuridica *>(p))
    {
        std::cout << prefixo << "Tipo:       Pessoa Juridica" << std::endl;
        std::cout << prefixo << "CNPJ:       " << pj->getCNPJ() << std::endl;
    }
    std::cout << prefixo << "Telefone:   " << p->getTelefone() << std::endl;
    std::cout << prefixo << "Email:      " << p->getEmail() << std::endl;
    std::cout << prefixo << "Nascimento: " << formatarData(p->getDataNascimento()) << std::endl;
    exibirEndereco(p->getEndereco(), prefixo);
}

void inserirDados(ClienteManager &clienteManager, FuncionarioManager &funcionarioManager, ImovelManager &imovelManager){
    DadosEndereco end1{"Avenida", "Av.", "Nereu Ramos", 1200, "Apto 302", "88220-000", "Itapema", "Santa Catarina", "SC"};
    DadosEndereco end2{"Rua", "R.", "234", 450, "Casa", "88220-000", "Itapema", "Santa Catarina", "SC"};
    DadosEndereco end3{"Avenida", "Av.", "Brasil", 980, "Sala 10", "88220-000", "Itapema", "Santa Catarina", "SC"};

    clienteManager.cadastrarClientePF(
        "Maria Silva", "(47) 99999-1111", "maria.silva@email.com",
        std::chrono::year_month_day{std::chrono::year{1990}, std::chrono::month{5}, std::chrono::day{14}},
        "111.222.333-44", "1.234.567", end1);

    clienteManager.cadastrarClientePF(
        "Joao Souza", "(47) 99999-2222", "joao.souza@email.com",
        std::chrono::year_month_day{std::chrono::year{1985}, std::chrono::month{9}, std::chrono::day{22}},
        "555.666.777-88", "7.654.321", end2);

    clienteManager.cadastrarClientePJ(
        "Alfa Empreendimentos Ltda", "(47) 3368-1000", "contato@alfa.com.br",
        std::chrono::year_month_day{std::chrono::year{2015}, std::chrono::month{3}, std::chrono::day{10}},
        "12.345.678/0001-99", end3);

    funcionarioManager.cadastrarGerente(
        "Carlos Mendes", "(47) 98888-1001", "carlos@aatena.com.br",
        std::chrono::year_month_day{std::chrono::year{1980}, std::chrono::month{2}, std::chrono::day{18}},
        "222.333.444-55", "2.345.678", "Casado", "Administracao", "CRA-SC 1020", "12345/001", "120.45678.90-1", end1);

    funcionarioManager.cadastrarCoordenadorLocacao(
        "Ana Paula Costa", "(47) 98888-1002", "ana@aatena.com.br",
        std::chrono::year_month_day{std::chrono::year{1988}, std::chrono::month{7}, std::chrono::day{5}},
        "333.444.555-66", "3.456.789", "Solteira", "Gestao Imobiliaria", "REG-202", "54321/002", "121.56789.01-2", end2);

    funcionarioManager.cadastrarCorretorImoveis(
        "Pedro Oliveira", "(47) 98888-1003", "pedro@aatena.com.br",
        std::chrono::year_month_day{std::chrono::year{1992}, std::chrono::month{11}, std::chrono::day{30}},
        "444.555.666-77", "4.567.890", "Solteiro", "Tecnico em Transacoes Imobiliarias", "REG-303", "67890/003", "122.67890.12-3", "CRECI-SC 12345-F", end3);

    Proprietario *prop1 = imovelManager.cadastrarProprietarioPF(
        "Roberto Almeida", "(47) 97777-3001", "roberto@email.com",
        std::chrono::year_month_day{std::chrono::year{1975}, std::chrono::month{4}, std::chrono::day{12}},
        "777.888.999-00", "5.678.901", end1);

    Proprietario *prop2 = imovelManager.cadastrarProprietarioPJ(
        "Imoveis Litoral Ltda", "(47) 3368-2000", "litoral@email.com",
        std::chrono::year_month_day{std::chrono::year{2010}, std::chrono::month{8}, std::chrono::day{1}},
        "98.765.432/0001-11", end2);

    imovelManager.cadastrarImovel(
        "Apartamento", 95.0, 82.5, 2, 2, 1, 1500.0,
        "MAT-1001", "1o Oficio de Itapema", "Otimo", "disponivel",
        prop1->getIDProprietario(), end1);

    imovelManager.cadastrarImovel(
        "Casa", 300.0, 180.0, 3, 2, 2, 2500.0,
        "MAT-1002", "1o Oficio de Itapema", "Bom", "disponivel",
        prop2->getIDProprietario(), end2);
}

void listarClientes(DAOManager &daoManager){
    int total = 0;
    Cliente **clientes = daoManager.getClienteDAO()->list(total);

    std::cout << "--- CLIENTES ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum cliente cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
    {
        Pessoa *p = clientes[i]->getPessoa();
        std::cout << clientes[i]->getIDCliente() << " - "
                  << (p != nullptr ? p->getNome() : "(sem nome)");
        if (dynamic_cast<PessoaFisica *>(p) != nullptr)
            std::cout << " [PF]";
        else if (dynamic_cast<PessoaJuridica *>(p) != nullptr)
            std::cout << " [PJ]";
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void listarImoveisDisponiveis(DAOManager &daoManager){
    int total = 0;
    Imovel **imoveis = daoManager.getImovelDAO()->list(total);

    std::cout << "--- IMOVEIS DISPONIVEIS ---" << std::endl;
    bool encontrou = false;
    for (int i = 0; i < total; i++)
    {
        if (imoveis[i]->getSituacao() == "disponivel")
        {
            std::cout << imoveis[i]->getIDImovel() << " - " << imoveis[i]->getTipo()
                      << " - R$ " << imoveis[i]->getValor() << std::endl;
            encontrou = true;
        }
    }
    if (!encontrou)
        std::cout << "Nenhum imovel disponivel." << std::endl;
    std::cout << std::endl;
}

void listarTodosImoveis(ImovelManager &imovelManager){
    int total = 0;
    Imovel **imoveis = imovelManager.listarImoveis(total);

    std::cout << "--- IMOVEIS ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum imovel cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
    {
        std::cout << imoveis[i]->getIDImovel() << " - " << imoveis[i]->getTipo()
                  << " - R$ " << imoveis[i]->getValor()
                  << " (" << imoveis[i]->getSituacao() << ")";
        if (imoveis[i]->getProprietario() != nullptr && imoveis[i]->getProprietario()->getPessoa() != nullptr)
            std::cout << " | Prop.: " << imoveis[i]->getProprietario()->getPessoa()->getNome();
        std::cout << std::endl;
    }
    std::cout << std::endl;
}

void listarProprietarios(ImovelManager &imovelManager){
    int total = 0;
    Proprietario **props = imovelManager.listarProprietarios(total);

    std::cout << "--- PROPRIETARIOS ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum proprietario cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
    {
        Pessoa *p = props[i]->getPessoa();
        std::cout << props[i]->getIDProprietario() << " - "
                  << (p != nullptr ? p->getNome() : "(sem nome)") << std::endl;
    }
    std::cout << std::endl;
}

void listarContratos(DAOManager &daoManager){
    int total = 0;
    Contrato **contratos = daoManager.getContratoDAO()->list(total);

    std::cout << "--- CONTRATOS ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum contrato cadastrado." << std::endl;

    for (int i = 0; i < total; i++)
    {
        std::cout << "Contrato " << contratos[i]->getIDContrato() << std::endl;
        std::cout << "  Situacao:   " << descricaoSituacao(contratos[i]->getSituacao()) << std::endl;
        std::cout << "  Valor:      R$ " << contratos[i]->getValor() << std::endl;
        std::cout << "  Prazo:      " << contratos[i]->getPrazo() << " meses" << std::endl;
        if (contratos[i]->getImovel())
            std::cout << "  Imovel:     " << contratos[i]->getImovel()->getIDImovel() << " (" << contratos[i]->getImovel()->getSituacao() << ")" << std::endl;
        std::cout << "  Pendencias: " << contratos[i]->getPendencia().size() << std::endl;
        if (!contratos[i]->getFormaEnvio().empty())
            std::cout << "  Envio:      " << contratos[i]->getFormaEnvio() << std::endl;
        std::cout << std::endl;
    }
}

void cadastrarCliente(ClienteManager &clienteManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Tipo de cliente (1 - Pessoa Fisica, 2 - Pessoa Juridica): ";
        int tipo = obterNumero<int>();
        if (tipo != 1 && tipo != 2)
        {
            std::cout << "Tipo invalido." << std::endl << std::endl;
            return;
        }

        std::cout << "Nome completo / Razao social: ";
        std::string nome = obterTexto();
        std::cout << "Telefone: ";
        std::string telefone = obterTexto();
        std::cout << "Email: ";
        std::string email = obterTexto();
        std::cout << "Data de nascimento/fundacao (dd/mm/aaaa, Enter para omitir): ";
        std::chrono::year_month_day dataNasc = obterData();

        Cliente *c = nullptr;
        if (tipo == 1)
        {
            std::cout << "CPF: ";
            std::string cpf = obterTexto();
            std::cout << "RG: ";
            std::string rg = obterTexto();
            DadosEndereco end = obterEndereco();
            c = clienteManager.cadastrarClientePF(nome, telefone, email, dataNasc, cpf, rg, end);
        }
        else
        {
            std::cout << "CNPJ: ";
            std::string cnpj = obterTexto();
            DadosEndereco end = obterEndereco();
            c = clienteManager.cadastrarClientePJ(nome, telefone, email, dataNasc, cnpj, end);
        }

        std::cout << std::endl;
        std::cout << "Cliente cadastrado com SUCESSO (ID " << c->getIDCliente() << ")" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao cadastrar cliente: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void consultarCliente(ClienteManager &clienteManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o ID do cliente: ";
        int id = obterNumero<int>();
        Cliente *c = clienteManager.consultarCliente(id);
        std::cout << std::endl;
        std::cout << "=== Cliente " << c->getIDCliente() << " ===" << std::endl;
        exibirPessoa(c->getPessoa());
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao consultar cliente: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void alterarCliente(DAOManager &daoManager, ClienteManager &clienteManager){
    std::cout << std::endl;
    try
    {
        listarClientes(daoManager);
        std::cout << "Digite o ID do cliente a alterar: ";
        int id = obterNumero<int>();
        Cliente *c = clienteManager.consultarCliente(id);
        Pessoa *p = c->getPessoa();
        if (p == nullptr)
            throw "Cliente sem dados pessoais";

        std::cout << "(Pressione Enter para manter o valor atual)" << std::endl;
        std::cout << "Nome [" << p->getNome() << "]: ";
        std::string nome = obterTextoOpcional(p->getNome());
        std::cout << "Telefone [" << p->getTelefone() << "]: ";
        std::string telefone = obterTextoOpcional(p->getTelefone());
        std::cout << "Email [" << p->getEmail() << "]: ";
        std::string email = obterTextoOpcional(p->getEmail());
        std::cout << "Data de nascimento [" << formatarData(p->getDataNascimento()) << "] (dd/mm/aaaa): ";
        std::chrono::year_month_day dataNasc = obterDataOpcional(p->getDataNascimento());

        std::string doc1, doc2;
        if (PessoaFisica *pf = dynamic_cast<PessoaFisica *>(p))
        {
            std::cout << "CPF [" << pf->getCPF() << "]: ";
            doc1 = obterTextoOpcional(pf->getCPF());
            std::cout << "RG [" << pf->getRG() << "]: ";
            doc2 = obterTextoOpcional(pf->getRG());
        }
        else if (PessoaJuridica *pj = dynamic_cast<PessoaJuridica *>(p))
        {
            std::cout << "CNPJ [" << pj->getCNPJ() << "]: ";
            doc1 = obterTextoOpcional(pj->getCNPJ());
        }

        DadosEndereco end = obterEnderecoOpcional(p->getEndereco());
        clienteManager.alterarCliente(id, nome, telefone, email, dataNasc, doc1, doc2, end);
        std::cout << std::endl;
        std::cout << "Cliente alterado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao alterar cliente: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void excluirCliente(DAOManager &daoManager, ClienteManager &clienteManager){
    std::cout << std::endl;
    try
    {
        listarClientes(daoManager);
        std::cout << "Digite o ID do cliente a excluir: ";
        int id = obterNumero<int>();
        Cliente *c = clienteManager.consultarCliente(id);
        std::string nome = c->getPessoa() != nullptr ? c->getPessoa()->getNome() : "";
        if (!confirmarAcao("Confirmar exclusao do cliente " + std::to_string(id) + " (" + nome + ")?"))
        {
            std::cout << "Exclusao cancelada." << std::endl << std::endl;
            return;
        }
        clienteManager.excluirCliente(id);
        std::cout << "Cliente excluido com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao excluir cliente: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void menuClientes(DAOManager &daoManager, ClienteManager &clienteManager){
    int opcao = 0;
    do
    {
        std::cout << "--== Gerenciar Clientes (CRUD) ==--" << std::endl;
        std::cout << "1) Cadastrar cliente" << std::endl;
        std::cout << "2) Listar clientes" << std::endl;
        std::cout << "3) Consultar cliente por ID" << std::endl;
        std::cout << "4) Alterar cliente" << std::endl;
        std::cout << "5) Excluir cliente" << std::endl;
        std::cout << "0) Voltar" << std::endl;
        std::cout << "Opcao: ";

        opcao = obterNumero<int>();
        if (std::cin.eof())
            break;

        switch (opcao)
        {
        case 1:
            cadastrarCliente(clienteManager);
            break;
        case 2:
            std::cout << std::endl;
            listarClientes(daoManager);
            break;
        case 3:
            consultarCliente(clienteManager);
            break;
        case 4:
            alterarCliente(daoManager, clienteManager);
            break;
        case 5:
            excluirCliente(daoManager, clienteManager);
            break;
        case 0:
            std::cout << std::endl;
            break;
        default:
            std::cout << std::endl << "Opcao invalida" << std::endl << std::endl;
            break;
        }
    } while (opcao != 0);
}

void listarFuncionarios(FuncionarioManager &funcionarioManager){
    int total = 0;

    Gerente **gerentes = funcionarioManager.listarGerentes(total);
    std::cout << "--- GERENTES ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum gerente cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
        std::cout << gerentes[i]->getIDGerente() << " - " << gerentes[i]->getNome()
                  << " (CPF: " << gerentes[i]->getCPF() << ")" << std::endl;
    std::cout << std::endl;

    CoordenadorLocacao **coords = funcionarioManager.listarCoordenadoresLocacao(total);
    std::cout << "--- COORDENADORES DE LOCACAO ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum coordenador de locacao cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
        std::cout << coords[i]->getIDCoordenadorLocacao() << " - " << coords[i]->getNome()
                  << " (CPF: " << coords[i]->getCPF() << ")" << std::endl;
    std::cout << std::endl;

    CorretorImoveis **corretores = funcionarioManager.listarCorretoresImoveis(total);
    std::cout << "--- CORRETORES DE IMOVEIS ---" << std::endl;
    if (total == 0)
        std::cout << "Nenhum corretor de imoveis cadastrado." << std::endl;
    for (int i = 0; i < total; i++)
        std::cout << corretores[i]->getIDCorretorImoveis() << " - " << corretores[i]->getNome()
                  << " (CPF: " << corretores[i]->getCPF()
                  << " | CRECI: " << corretores[i]->getInscricaoCreci() << ")" << std::endl;
    std::cout << std::endl;
}

int escolherCargoFuncionario(){
    std::cout << "Cargo (1 - Gerente, 2 - Coordenador de Locacao, 3 - Corretor de Imoveis): ";
    return obterNumero<int>();
}

void cadastrarFuncionario(FuncionarioManager &funcionarioManager){
    std::cout << std::endl;
    try
    {
        int cargo = escolherCargoFuncionario();
        if (cargo < 1 || cargo > 3)
        {
            std::cout << "Cargo invalido." << std::endl << std::endl;
            return;
        }

        std::cout << "Nome completo: ";
        std::string nome = obterTexto();
        std::cout << "CPF: ";
        std::string cpf = obterTexto();
        std::cout << "RG: ";
        std::string rg = obterTexto();
        std::cout << "Data de nascimento (dd/mm/aaaa, Enter para omitir): ";
        std::chrono::year_month_day dataNasc = obterData();
        std::cout << "Estado civil: ";
        std::string estadoCivil = obterTexto();
        std::cout << "Telefone: ";
        std::string telefone = obterTexto();
        std::cout << "Email: ";
        std::string email = obterTexto();
        std::cout << "Formacao: ";
        std::string formacao = obterTexto();
        std::cout << "Registro profissional: ";
        std::string regProf = obterTexto();
        std::cout << "CTPS: ";
        std::string ctps = obterTexto();
        std::cout << "PIS/PASEP/NIT: ";
        std::string pis = obterTexto();

        std::string creci;
        if (cargo == 3)
        {
            std::cout << "Inscricao CRECI: ";
            creci = obterTexto();
        }

        DadosEndereco end = obterEndereco();

        std::cout << std::endl;
        if (cargo == 1)
        {
            Gerente *g = funcionarioManager.cadastrarGerente(
                nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, end);
            std::cout << "Gerente cadastrado com SUCESSO (ID " << g->getIDGerente() << ")" << std::endl;
        }
        else if (cargo == 2)
        {
            CoordenadorLocacao *c = funcionarioManager.cadastrarCoordenadorLocacao(
                nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, end);
            std::cout << "Coordenador de Locacao cadastrado com SUCESSO (ID " << c->getIDCoordenadorLocacao() << ")" << std::endl;
        }
        else
        {
            CorretorImoveis *c = funcionarioManager.cadastrarCorretorImoveis(
                nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, creci, end);
            std::cout << "Corretor de Imoveis cadastrado com SUCESSO (ID " << c->getIDCorretorImoveis() << ")" << std::endl;
        }
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao cadastrar funcionario: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void consultarFuncionario(FuncionarioManager &funcionarioManager){
    std::cout << std::endl;
    try
    {
        int cargo = escolherCargoFuncionario();
        if (cargo < 1 || cargo > 3)
        {
            std::cout << "Cargo invalido." << std::endl << std::endl;
            return;
        }

        std::cout << "Digite o ID do funcionario: ";
        int id = obterNumero<int>();
        std::cout << std::endl;

        if (cargo == 1)
        {
            Gerente *g = funcionarioManager.consultarGerente(id);
            std::cout << "=== Gerente " << g->getIDGerente() << " ===" << std::endl;
            exibirPessoa(g);
            std::cout << "  Estado civil:  " << g->getEstadoCivil() << std::endl;
            std::cout << "  Formacao:      " << g->getFormacao() << std::endl;
            std::cout << "  Reg. Prof.:    " << g->getRegistroProfissional() << std::endl;
            std::cout << "  CTPS:          " << g->getCTPS() << std::endl;
            std::cout << "  PIS/PASEP/NIT: " << g->getPISPASEPNIT() << std::endl;
        }
        else if (cargo == 2)
        {
            CoordenadorLocacao *c = funcionarioManager.consultarCoordenadorLocacao(id);
            std::cout << "=== Coordenador de Locacao " << c->getIDCoordenadorLocacao() << " ===" << std::endl;
            exibirPessoa(c);
            std::cout << "  Estado civil:  " << c->getEstadoCivil() << std::endl;
            std::cout << "  Formacao:      " << c->getFormacao() << std::endl;
            std::cout << "  Reg. Prof.:    " << c->getRegistroProfissional() << std::endl;
            std::cout << "  CTPS:          " << c->getCTPS() << std::endl;
            std::cout << "  PIS/PASEP/NIT: " << c->getPISPASEPNIT() << std::endl;
        }
        else
        {
            CorretorImoveis *c = funcionarioManager.consultarCorretorImoveis(id);
            std::cout << "=== Corretor de Imoveis " << c->getIDCorretorImoveis() << " ===" << std::endl;
            exibirPessoa(c);
            std::cout << "  Estado civil:  " << c->getEstadoCivil() << std::endl;
            std::cout << "  Formacao:      " << c->getFormacao() << std::endl;
            std::cout << "  Reg. Prof.:    " << c->getRegistroProfissional() << std::endl;
            std::cout << "  CTPS:          " << c->getCTPS() << std::endl;
            std::cout << "  PIS/PASEP/NIT: " << c->getPISPASEPNIT() << std::endl;
            std::cout << "  CRECI:         " << c->getInscricaoCreci() << std::endl;
        }
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao consultar funcionario: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void alterarFuncionario(FuncionarioManager &funcionarioManager){
    std::cout << std::endl;
    try
    {
        listarFuncionarios(funcionarioManager);
        int cargo = escolherCargoFuncionario();
        if (cargo < 1 || cargo > 3)
        {
            std::cout << "Cargo invalido." << std::endl << std::endl;
            return;
        }

        std::cout << "Digite o ID do funcionario a alterar: ";
        int id = obterNumero<int>();

        PessoaFisica *base = nullptr;
        std::string estadoCivilAtual, formacaoAtual, regAtual, ctpsAtual, pisAtual, creciAtual;

        if (cargo == 1)
        {
            Gerente *g = funcionarioManager.consultarGerente(id);
            base = g;
            estadoCivilAtual = g->getEstadoCivil();
            formacaoAtual = g->getFormacao();
            regAtual = g->getRegistroProfissional();
            ctpsAtual = g->getCTPS();
            pisAtual = g->getPISPASEPNIT();
        }
        else if (cargo == 2)
        {
            CoordenadorLocacao *c = funcionarioManager.consultarCoordenadorLocacao(id);
            base = c;
            estadoCivilAtual = c->getEstadoCivil();
            formacaoAtual = c->getFormacao();
            regAtual = c->getRegistroProfissional();
            ctpsAtual = c->getCTPS();
            pisAtual = c->getPISPASEPNIT();
        }
        else
        {
            CorretorImoveis *c = funcionarioManager.consultarCorretorImoveis(id);
            base = c;
            estadoCivilAtual = c->getEstadoCivil();
            formacaoAtual = c->getFormacao();
            regAtual = c->getRegistroProfissional();
            ctpsAtual = c->getCTPS();
            pisAtual = c->getPISPASEPNIT();
            creciAtual = c->getInscricaoCreci();
        }

        std::cout << "(Pressione Enter para manter o valor atual)" << std::endl;
        std::cout << "Nome [" << base->getNome() << "]: ";
        std::string nome = obterTextoOpcional(base->getNome());
        std::cout << "CPF [" << base->getCPF() << "]: ";
        std::string cpf = obterTextoOpcional(base->getCPF());
        std::cout << "RG [" << base->getRG() << "]: ";
        std::string rg = obterTextoOpcional(base->getRG());
        std::cout << "Data de nascimento [" << formatarData(base->getDataNascimento()) << "] (dd/mm/aaaa): ";
        std::chrono::year_month_day dataNasc = obterDataOpcional(base->getDataNascimento());
        std::cout << "Estado civil [" << estadoCivilAtual << "]: ";
        std::string estadoCivil = obterTextoOpcional(estadoCivilAtual);
        std::cout << "Telefone [" << base->getTelefone() << "]: ";
        std::string telefone = obterTextoOpcional(base->getTelefone());
        std::cout << "Email [" << base->getEmail() << "]: ";
        std::string email = obterTextoOpcional(base->getEmail());
        std::cout << "Formacao [" << formacaoAtual << "]: ";
        std::string formacao = obterTextoOpcional(formacaoAtual);
        std::cout << "Registro profissional [" << regAtual << "]: ";
        std::string regProf = obterTextoOpcional(regAtual);
        std::cout << "CTPS [" << ctpsAtual << "]: ";
        std::string ctps = obterTextoOpcional(ctpsAtual);
        std::cout << "PIS/PASEP/NIT [" << pisAtual << "]: ";
        std::string pis = obterTextoOpcional(pisAtual);

        std::string creci = creciAtual;
        if (cargo == 3)
        {
            std::cout << "Inscricao CRECI [" << creciAtual << "]: ";
            creci = obterTextoOpcional(creciAtual);
        }

        DadosEndereco end = obterEnderecoOpcional(base->getEndereco());

        if (cargo == 1)
            funcionarioManager.alterarGerente(id, nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, end);
        else if (cargo == 2)
            funcionarioManager.alterarCoordenadorLocacao(id, nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, end);
        else
            funcionarioManager.alterarCorretorImoveis(id, nome, telefone, email, dataNasc, cpf, rg, estadoCivil, formacao, regProf, ctps, pis, creci, end);

        std::cout << std::endl;
        std::cout << "Funcionario alterado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao alterar funcionario: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void excluirFuncionario(FuncionarioManager &funcionarioManager){
    std::cout << std::endl;
    try
    {
        listarFuncionarios(funcionarioManager);
        int cargo = escolherCargoFuncionario();
        if (cargo < 1 || cargo > 3)
        {
            std::cout << "Cargo invalido." << std::endl << std::endl;
            return;
        }

        std::cout << "Digite o ID do funcionario a excluir: ";
        int id = obterNumero<int>();

        std::string nome;
        if (cargo == 1)
            nome = funcionarioManager.consultarGerente(id)->getNome();
        else if (cargo == 2)
            nome = funcionarioManager.consultarCoordenadorLocacao(id)->getNome();
        else
            nome = funcionarioManager.consultarCorretorImoveis(id)->getNome();

        if (!confirmarAcao("Confirmar exclusao do funcionario " + std::to_string(id) + " (" + nome + ")?"))
        {
            std::cout << "Exclusao cancelada." << std::endl << std::endl;
            return;
        }

        if (cargo == 1)
            funcionarioManager.excluirGerente(id);
        else if (cargo == 2)
            funcionarioManager.excluirCoordenadorLocacao(id);
        else
            funcionarioManager.excluirCorretorImoveis(id);

        std::cout << "Funcionario excluido com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao excluir funcionario: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void menuFuncionarios(FuncionarioManager &funcionarioManager){
    int opcao = 0;
    do
    {
        std::cout << "--== Gerenciar Funcionarios (CRUD) ==--" << std::endl;
        std::cout << "1) Cadastrar funcionario" << std::endl;
        std::cout << "2) Listar funcionarios" << std::endl;
        std::cout << "3) Consultar funcionario por ID" << std::endl;
        std::cout << "4) Alterar funcionario" << std::endl;
        std::cout << "5) Excluir funcionario" << std::endl;
        std::cout << "0) Voltar" << std::endl;
        std::cout << "Opcao: ";

        opcao = obterNumero<int>();
        if (std::cin.eof())
            break;

        switch (opcao)
        {
        case 1:
            cadastrarFuncionario(funcionarioManager);
            break;
        case 2:
            std::cout << std::endl;
            listarFuncionarios(funcionarioManager);
            break;
        case 3:
            consultarFuncionario(funcionarioManager);
            break;
        case 4:
            alterarFuncionario(funcionarioManager);
            break;
        case 5:
            excluirFuncionario(funcionarioManager);
            break;
        case 0:
            std::cout << std::endl;
            break;
        default:
            std::cout << std::endl << "Opcao invalida" << std::endl << std::endl;
            break;
        }
    } while (opcao != 0);
}

int selecionarOuCadastrarProprietario(ImovelManager &imovelManager, int idAtual = 0){
    listarProprietarios(imovelManager);
    if (idAtual > 0)
        std::cout << "Proprietario (1 - Manter atual [ID " << idAtual << "], 2 - Selecionar existente, 3 - Cadastrar novo): ";
    else
        std::cout << "Proprietario (1 - Selecionar existente, 2 - Cadastrar novo, 0 - Nenhum): ";

    int op = obterNumero<int>();
    if (idAtual > 0)
    {
        if (op == 1)
            return idAtual;
        if (op == 2)
        {
            std::cout << "Digite o ID do proprietario: ";
            return obterNumero<int>();
        }
        if (op != 3)
            return idAtual;
    }
    else
    {
        if (op == 0)
            return 0;
        if (op == 1)
        {
            std::cout << "Digite o ID do proprietario: ";
            return obterNumero<int>();
        }
        if (op != 2)
            return 0;
    }

    std::cout << "--- Novo Proprietario ---" << std::endl;
    std::cout << "Tipo (1 - Pessoa Fisica, 2 - Pessoa Juridica): ";
    int tipo = obterNumero<int>();
    if (tipo != 1 && tipo != 2)
        throw "Tipo de proprietario invalido";

    std::cout << "Nome / Razao social: ";
    std::string nome = obterTexto();
    std::cout << "Telefone: ";
    std::string telefone = obterTexto();
    std::cout << "Email: ";
    std::string email = obterTexto();
    std::cout << "Data de nascimento/fundacao (dd/mm/aaaa, Enter para omitir): ";
    std::chrono::year_month_day dataNasc = obterData();

    Proprietario *prop = nullptr;
    if (tipo == 1)
    {
        std::cout << "CPF: ";
        std::string cpf = obterTexto();
        std::cout << "RG: ";
        std::string rg = obterTexto();
        DadosEndereco end = obterEndereco();
        prop = imovelManager.cadastrarProprietarioPF(nome, telefone, email, dataNasc, cpf, rg, end);
    }
    else
    {
        std::cout << "CNPJ: ";
        std::string cnpj = obterTexto();
        DadosEndereco end = obterEndereco();
        prop = imovelManager.cadastrarProprietarioPJ(nome, telefone, email, dataNasc, cnpj, end);
    }
    return prop->getIDProprietario();
}

void cadastrarImovel(ImovelManager &imovelManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Tipo do imovel (ex: Casa, Apartamento, Sala Comercial, Terreno): ";
        std::string tipo = obterTexto();
        std::cout << "Area do imovel (m2): ";
        double areaImovel = obterNumero<double>();
        std::cout << "Area construida (m2): ";
        double areaConstruida = obterNumero<double>();
        std::cout << "Quartos: ";
        int quartos = obterNumero<int>();
        std::cout << "Banheiros: ";
        int banheiros = obterNumero<int>();
        std::cout << "Vagas de garagem: ";
        int vagas = obterNumero<int>();
        std::cout << "Valor: ";
        double valor = obterNumero<double>();
        std::cout << "Matricula: ";
        std::string matricula = obterTexto();
        std::cout << "Cartorio: ";
        std::string cartorio = obterTexto();
        std::cout << "Conservacao: ";
        std::string conservacao = obterTexto();
        std::cout << "Situacao (Enter para 'disponivel'): ";
        std::string situacao = obterTextoOpcional("disponivel");

        DadosEndereco end = obterEndereco();
        int idProp = selecionarOuCadastrarProprietario(imovelManager);

        Imovel *im = imovelManager.cadastrarImovel(
            tipo, areaImovel, areaConstruida, quartos, banheiros, vagas, valor,
            matricula, cartorio, conservacao, situacao, idProp, end);

        std::cout << std::endl;
        std::cout << "Imovel cadastrado com SUCESSO (ID " << im->getIDImovel() << ")" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao cadastrar imovel: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void consultarImovel(ImovelManager &imovelManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o ID do imovel: ";
        int id = obterNumero<int>();
        Imovel *im = imovelManager.consultarImovel(id);

        std::cout << std::endl;
        std::cout << "=== Imovel " << im->getIDImovel() << " ===" << std::endl;
        std::cout << "  Tipo:            " << im->getTipo() << std::endl;
        std::cout << "  Area do imovel:  " << im->getAreaImovel() << " m2" << std::endl;
        std::cout << "  Area construida: " << im->getAreaConstruida() << " m2" << std::endl;
        std::cout << "  Quartos:         " << im->getQuartos() << std::endl;
        std::cout << "  Banheiros:       " << im->getBanheiros() << std::endl;
        std::cout << "  Vagas garagem:   " << im->getVagasGaragem() << std::endl;
        std::cout << "  Valor:           R$ " << im->getValor() << std::endl;
        std::cout << "  Matricula:       " << im->getMatricula() << std::endl;
        std::cout << "  Cartorio:        " << im->getCartorio() << std::endl;
        std::cout << "  Conservacao:     " << im->getConservacao() << std::endl;
        std::cout << "  Situacao:        " << im->getSituacao() << std::endl;
        exibirEndereco(im->getEndereco());
        if (im->getProprietario() != nullptr)
        {
            std::cout << "  --- Proprietario (ID " << im->getProprietario()->getIDProprietario() << ") ---" << std::endl;
            exibirPessoa(im->getProprietario()->getPessoa(), "    ");
        }
        else
        {
            std::cout << "  Proprietario:    (nao informado)" << std::endl;
        }
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao consultar imovel: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void alterarImovel(ImovelManager &imovelManager){
    std::cout << std::endl;
    try
    {
        listarTodosImoveis(imovelManager);
        std::cout << "Digite o ID do imovel a alterar: ";
        int id = obterNumero<int>();
        Imovel *im = imovelManager.consultarImovel(id);

        std::cout << "(Pressione Enter para manter o valor atual)" << std::endl;
        std::cout << "Tipo [" << im->getTipo() << "]: ";
        std::string tipo = obterTextoOpcional(im->getTipo());
        std::cout << "Area do imovel [" << im->getAreaImovel() << "]: ";
        double areaImovel = obterNumeroOpcional<double>(im->getAreaImovel());
        std::cout << "Area construida [" << im->getAreaConstruida() << "]: ";
        double areaConstruida = obterNumeroOpcional<double>(im->getAreaConstruida());
        std::cout << "Quartos [" << im->getQuartos() << "]: ";
        int quartos = obterNumeroOpcional<int>(im->getQuartos());
        std::cout << "Banheiros [" << im->getBanheiros() << "]: ";
        int banheiros = obterNumeroOpcional<int>(im->getBanheiros());
        std::cout << "Vagas de garagem [" << im->getVagasGaragem() << "]: ";
        int vagas = obterNumeroOpcional<int>(im->getVagasGaragem());
        std::cout << "Valor [" << im->getValor() << "]: ";
        double valor = obterNumeroOpcional<double>(im->getValor());
        std::cout << "Matricula [" << im->getMatricula() << "]: ";
        std::string matricula = obterTextoOpcional(im->getMatricula());
        std::cout << "Cartorio [" << im->getCartorio() << "]: ";
        std::string cartorio = obterTextoOpcional(im->getCartorio());
        std::cout << "Conservacao [" << im->getConservacao() << "]: ";
        std::string conservacao = obterTextoOpcional(im->getConservacao());
        std::cout << "Situacao [" << im->getSituacao() << "]: ";
        std::string situacao = obterTextoOpcional(im->getSituacao());

        DadosEndereco end = obterEnderecoOpcional(im->getEndereco());
        int idPropAtual = im->getProprietario() != nullptr ? im->getProprietario()->getIDProprietario() : 0;
        int idProp = selecionarOuCadastrarProprietario(imovelManager, idPropAtual);

        imovelManager.alterarImovel(
            id, tipo, areaImovel, areaConstruida, quartos, banheiros, vagas, valor,
            matricula, cartorio, conservacao, situacao, idProp, end);

        std::cout << std::endl;
        std::cout << "Imovel alterado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao alterar imovel: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void excluirImovel(ImovelManager &imovelManager){
    std::cout << std::endl;
    try
    {
        listarTodosImoveis(imovelManager);
        std::cout << "Digite o ID do imovel a excluir: ";
        int id = obterNumero<int>();
        Imovel *im = imovelManager.consultarImovel(id);
        if (!confirmarAcao("Confirmar exclusao do imovel " + std::to_string(id) + " (" + im->getTipo() + ")?"))
        {
            std::cout << "Exclusao cancelada." << std::endl << std::endl;
            return;
        }
        imovelManager.excluirImovel(id);
        std::cout << "Imovel excluido com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao excluir imovel: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void menuImoveis(ImovelManager &imovelManager){
    int opcao = 0;
    do
    {
        std::cout << "--== Gerenciar Imoveis (CRUD) ==--" << std::endl;
        std::cout << "1) Cadastrar imovel" << std::endl;
        std::cout << "2) Listar imoveis" << std::endl;
        std::cout << "3) Consultar imovel por ID" << std::endl;
        std::cout << "4) Alterar imovel" << std::endl;
        std::cout << "5) Excluir imovel" << std::endl;
        std::cout << "0) Voltar" << std::endl;
        std::cout << "Opcao: ";

        opcao = obterNumero<int>();
        if (std::cin.eof())
            break;

        switch (opcao)
        {
        case 1:
            cadastrarImovel(imovelManager);
            break;
        case 2:
            std::cout << std::endl;
            listarTodosImoveis(imovelManager);
            break;
        case 3:
            consultarImovel(imovelManager);
            break;
        case 4:
            alterarImovel(imovelManager);
            break;
        case 5:
            excluirImovel(imovelManager);
            break;
        case 0:
            std::cout << std::endl;
            break;
        default:
            std::cout << std::endl << "Opcao invalida" << std::endl << std::endl;
            break;
        }
    } while (opcao != 0);
}

void selecionarClienteEImovel(DAOManager &daoManager, ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        listarClientes(daoManager);
        listarImoveisDisponiveis(daoManager);

        std::cout << "Digite o id do cliente: ";
        int idCliente = obterNumero<int>();
        std::cout << "Digite o id do imovel: ";
        int idImovel = obterNumero<int>();
        std::cout << std::endl;

        contratoManager.selecionarClienteEImovel(idCliente, idImovel);
        std::cout << "Contrato criado e em elaboracao. Use a opcao 2 para informar as condicoes." << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao selecionar cliente e imovel: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void informarCondicoes(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o valor: ";
        double valor = obterNumero<double>();
        std::cout << "Digite o prazo (em meses): ";
        int prazo = obterNumero<int>();
        std::cout << "Digite a data de inicio (dd/mm/aaaa): ";
        std::chrono::year_month_day dataInicio = obterData();
        std::cout << "Digite a garantia: ";
        std::string garantia = obterTexto();
        std::cout << std::endl;

        contratoManager.informarCondicoes(valor, prazo, dataInicio, garantia);
        std::cout << "Contrato elaborado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao informar as condicoes: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void selecionarContrato(DAOManager &daoManager, ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        listarContratos(daoManager);

        std::cout << "Digite o id do contrato: ";
        int idContrato = obterNumero<int>();
        std::cout << std::endl;

        contratoManager.selecionarContrato(idContrato);
        std::cout << "Contrato " << idContrato << " selecionado" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao selecionar o contrato: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void informarCondicoesRenovacao(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o novo prazo (em meses): ";
        int novoPrazo = obterNumero<int>();
        std::cout << "Digite o novo valor: ";
        double novoValor = obterNumero<double>();
        std::cout << std::endl;

        contratoManager.informarCondicoesRenovacao(novoPrazo, novoValor);
        std::cout << "Contrato renovado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao renovar o contrato: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void informarMotivoEConfirmar(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o motivo do cancelamento: ";
        std::string motivo = obterTexto();
        std::cout << std::endl;

        contratoManager.informarMotivoEConfirmar(motivo);
        std::cout << "Contrato cancelado com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao cancelar o contrato: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void registrarPendenciasEPrazos(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite o prazo da pendencia (dd/mm/aaaa): ";
        std::chrono::year_month_day prazo = obterData();
        std::cout << "Digite a descricao da pendencia: ";
        std::string descricao = obterTexto();
        std::cout << std::endl;

        contratoManager.registrarPendenciasEPrazos(descricao, prazo);
        std::cout << "Pendencia registrada com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao registrar a pendencia: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void atualizarSituacao(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        contratoManager.atualizarSituacao();
        std::cout << "Situacao atualizada para Aguardando assinatura" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao atualizar a situacao: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void registrarDataEFormaEnvio(ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        std::cout << "Digite a forma de envio: ";
        std::string forma = obterTexto();
        std::cout << std::endl;

        std::chrono::year_month_day hoje{std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
        contratoManager.registrarDataEFormaEnvio(hoje, forma);
        std::cout << "Data e forma de envio registradas com SUCESSO" << std::endl;
    }
    catch (char const *erro)
    {
        std::cout << "Erro ao registrar o envio: " << erro << std::endl;
    }
    std::cout << std::endl;
}

void menuContratos(DAOManager &daoManager, ContratoManager &contratoManager){
    int opcao = 0;
    do
    {
        std::cout << "--== Gerenciar Contratos ==--" << std::endl;
        std::cout << "1) Selecionar cliente e imovel" << std::endl;
        std::cout << "2) Informar condicoes do contrato" << std::endl;
        std::cout << "3) Selecionar contrato" << std::endl;
        std::cout << "4) Informar condicoes da renovacao" << std::endl;
        std::cout << "5) Informar motivo e confirmar cancelamento" << std::endl;
        std::cout << "6) Registrar pendencias e prazos" << std::endl;
        std::cout << "7) Atualizar situacao (aguardando assinatura)" << std::endl;
        std::cout << "8) Registrar data e forma de envio" << std::endl;
        std::cout << "9) Listar contratos" << std::endl;
        std::cout << "0) Voltar" << std::endl;
        std::cout << "Opcao: ";

        opcao = obterNumero<int>();
        if (std::cin.eof())
            break;

        switch (opcao)
        {
        case 1:
            selecionarClienteEImovel(daoManager, contratoManager);
            break;
        case 2:
            informarCondicoes(contratoManager);
            break;
        case 3:
            selecionarContrato(daoManager, contratoManager);
            break;
        case 4:
            informarCondicoesRenovacao(contratoManager);
            break;
        case 5:
            informarMotivoEConfirmar(contratoManager);
            break;
        case 6:
            registrarPendenciasEPrazos(contratoManager);
            break;
        case 7:
            atualizarSituacao(contratoManager);
            break;
        case 8:
            registrarDataEFormaEnvio(contratoManager);
            break;
        case 9:
            std::cout << std::endl;
            listarContratos(daoManager);
            break;
        case 0:
            std::cout << std::endl;
            break;
        default:
            std::cout << std::endl << "Opcao invalida" << std::endl << std::endl;
            break;
        }
    } while (opcao != 0);
}

int main(){
    std::cout << "Bem vindo ao Sistema da Imobiliaria Aatena" << std::endl;
    std::cout << std::endl;

    DAOManager daoManager;
    ClienteManager clienteManager(&daoManager);
    FuncionarioManager funcionarioManager(&daoManager);
    ImovelManager imovelManager(&daoManager);
    ContratoManager contratoManager(&daoManager);

    inserirDados(clienteManager, funcionarioManager, imovelManager);

    int opcao = 0;
    do
    {
        std::cout << "--== Menu Principal ==--" << std::endl;
        std::cout << "1) Gerenciar Clientes (CRUD)" << std::endl;
        std::cout << "2) Gerenciar Funcionarios (CRUD)" << std::endl;
        std::cout << "3) Gerenciar Imoveis (CRUD)" << std::endl;
        std::cout << "4) Gerenciar Contratos" << std::endl;
        std::cout << std::endl;
        std::cout << "0) Sair" << std::endl;
        std::cout << std::endl;
        std::cout << "Opcao: ";

        opcao = obterNumero<int>();
        if (std::cin.eof())
            break;

        switch (opcao)
        {
        case 1:
            std::cout << std::endl;
            menuClientes(daoManager, clienteManager);
            break;
        case 2:
            std::cout << std::endl;
            menuFuncionarios(funcionarioManager);
            break;
        case 3:
            std::cout << std::endl;
            menuImoveis(imovelManager);
            break;
        case 4:
            std::cout << std::endl;
            menuContratos(daoManager, contratoManager);
            break;
        case 0:
            break;
        default:
            std::cout << std::endl << "Opcao invalida" << std::endl << std::endl;
            break;
        }
    } while (opcao != 0);
}
