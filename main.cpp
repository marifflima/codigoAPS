#include <iostream>
#include <string>
#include <chrono>

#include "Managers.cpp"

std::string descricaoSituacao(SituacaoContrato s)
{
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

void elaborarContrato(DAOManager &daoManager, ContratoManager &contratoManager)
{
    std::cout << "Elaboração do contrato...." << std::endl;

    std::cout << "Listando os clientes" << std::endl;
    int totalClientes;
    Cliente **clientes = daoManager.getClienteDAO()->list(totalClientes);
    for (int i = 0; i < totalClientes; i++)
    {
        std::cout << "id:" << clientes[i]->getIDCliente();
        if (clientes[i]->getPessoa())
            std::cout << " nome:" << clientes[i]->getPessoa()->getNome();
        std::cout << std::endl;
    }

    std::cout << "Listando os imoveis disponiveis" << std::endl;
    int totalImoveis;
    Imovel **imoveis = daoManager.getImovelDAO()->list(totalImoveis);
    for (int i = 0; i < totalImoveis; i++)
        if (imoveis[i]->getSituacao() == "disponivel")
            std::cout << "id:" << imoveis[i]->getIDImovel()
                      << " tipo:" << imoveis[i]->getTipo()
                      << " valor:" << imoveis[i]->getValor() << std::endl;

    std::cout << "Digite o id do cliente" << std::endl;
    int idCliente;
    std::cin >> idCliente;

    std::cout << "Digite o id do imovel" << std::endl;
    int idImovel;
    std::cin >> idImovel;

    std::cout << "Digite o valor" << std::endl;
    float valor;
    std::cin >> valor;

    std::cout << "Digite o prazo (em meses)" << std::endl;
    int prazo;
    std::cin >> prazo;

    std::cout << "Digite a data de inicio (dia mes ano)" << std::endl;
    int dia, mes, ano;
    std::cin >> dia >> mes >> ano;
    std::chrono::year_month_day dataInicio{std::chrono::year{ano}, std::chrono::month{(unsigned)mes}, std::chrono::day{(unsigned)dia}};

    std::cout << "Digite a garantia" << std::endl;
    std::string garantia;
    std::cin.ignore();
    std::getline(std::cin, garantia);

    if (valor <= 0 || prazo <= 0 || !dataInicio.ok())
    {
        std::cout << "Erro ao elaborar o contrato: valor, prazo ou data invalidos" << std::endl;
        return;
    }
    if (!contratoManager.selecionarClienteEImovel(idCliente, idImovel))
    {
        std::cout << "Erro ao elaborar o contrato: cliente inexistente ou imovel inexistente/indisponivel" << std::endl;
        return;
    }
    if (!contratoManager.informarCondicoes(valor, prazo, dataInicio, garantia))
    {
        std::cout << "Erro ao elaborar o contrato: nao foi possivel registrar as condicoes" << std::endl;
        return;
    }
    std::cout << "Contrato elaborado com SUCESSO" << std::endl;
}

void listarContratos(DAOManager &daoManager)
{
    std::cout << "Listando os contratos" << std::endl;
    int totalContratos;
    Contrato **contratos = daoManager.getContratoDAO()->list(totalContratos);
    for (int i = 0; i < totalContratos; i++)
    {
        std::cout << "id:" << contratos[i]->getIDContrato()
                  << " situacao:" << descricaoSituacao(contratos[i]->getSituacao())
                  << " valor:" << contratos[i]->getValor()
                  << " prazo:" << contratos[i]->getPrazo();
        if (contratos[i]->getImovel())
            std::cout << " imovel:" << contratos[i]->getImovel()->getIDImovel()
                      << " (" << contratos[i]->getImovel()->getSituacao() << ")";
        std::cout << std::endl;
    }
}

int main()
{
    std::cout << "Bem vindo ao Sistema da Imobiliária Aatena" << std::endl;

    DAOManager daoManager;
    ContratoManager contratoManager(&daoManager);

    int opcao = 0;
    do
    {
        std::cout << "--==Menu==--" << std::endl;
        std::cout << "1) Elaborar contrato" << std::endl;
        std::cout << "2) Listar contratos" << std::endl;
        std::cout << std::endl;
        std::cout << "0) Sair" << std::endl;

        std::cin >> opcao;
        switch (opcao)
        {
        case 1:
            elaborarContrato(daoManager, contratoManager);
            break;
        case 2:
            listarContratos(daoManager);
            break;

        default:
            break;
        }
    } while (opcao);
}
