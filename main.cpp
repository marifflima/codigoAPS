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

std::chrono::year_month_day lerData()
{
    int dia, mes, ano;
    std::cin >> dia >> mes >> ano;
    return std::chrono::year_month_day{std::chrono::year{ano}, std::chrono::month{(unsigned)mes}, std::chrono::day{(unsigned)dia}};
}

void inserirDados(DAOManager &daoManager)
{
    const char *nomes[] = {"Maria Silva", "Joao Souza"};
    for (const char *nome : nomes)
    {
        PessoaFisica *pessoa = new PessoaFisica();
        pessoa->setNome(nome);
        Cliente *cliente = daoManager.getClienteDAO()->create();
        cliente->setPessoa(pessoa);
        daoManager.getClienteDAO()->update(cliente);
    }

    const char *tipos[] = {"Apartamento", "Casa"};
    double valores[] = {1500, 2500};
    for (int i = 0; i < 2; i++)
    {
        Imovel *imovel = daoManager.getImovelDAO()->create();
        imovel->setTipo(tipos[i]);
        imovel->setValor(valores[i]);
        imovel->setSituacao("disponivel");
        daoManager.getImovelDAO()->update(imovel);
    }
}

void listarContratos(DAOManager &daoManager)
{
    std::cout << "Listando os contratos" << std::endl;
    int total;
    Contrato **contratos = daoManager.getContratoDAO()->list(total);
    for (int i = 0; i < total; i++)
    {
        std::cout << "id:" << contratos[i]->getIDContrato() << " situacao:" << descricaoSituacao(contratos[i]->getSituacao()) << " valor:" << contratos[i]->getValor() << " prazo:" << contratos[i]->getPrazo() << " pendencias:" << contratos[i]->getPendencia().size();
        if (!contratos[i]->getFormaEnvio().empty())
            std::cout << " envio:" << contratos[i]->getFormaEnvio();
        if (contratos[i]->getImovel())
            std::cout << " imovel:" << contratos[i]->getImovel()->getIDImovel() << " (" << contratos[i]->getImovel()->getSituacao() << ")";
        std::cout << std::endl;
    }
}

void elaborarContrato(DAOManager &daoManager, ContratoManager &contratoManager)
{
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
            std::cout << "id:" << imoveis[i]->getIDImovel() << " tipo:" << imoveis[i]->getTipo() << " valor:" << imoveis[i]->getValor() << std::endl;

    int idCliente, idImovel, prazo;
    double valor;
    std::cout << "Digite o id do cliente: ";
    std::cin >> idCliente;
    std::cout << "Digite o id do imovel: ";
    std::cin >> idImovel;
    std::cout << "Digite o valor: ";
    std::cin >> valor;
    std::cout << "Digite o prazo (em meses): ";
    std::cin >> prazo;
    std::cout << "Digite a data de inicio (dia mes ano): ";
    std::chrono::year_month_day dataInicio = lerData();
    std::cout << "Digite a garantia: ";
    std::string garantia;
    std::cin.ignore();
    std::getline(std::cin, garantia);

    if (valor <= 0 || prazo <= 0 || !dataInicio.ok())
    {
        std::cout << "Erro: valor, prazo ou data invalidos" << std::endl;
        return;
    }
    if (!contratoManager.selecionarClienteEImovel(idCliente, idImovel))
    {
        std::cout << "Erro: cliente inexistente ou imovel inexistente/indisponivel" << std::endl;
        return;
    }
    if (!contratoManager.informarCondicoes(valor, prazo, dataInicio, garantia))
    {
        std::cout << "Erro: nao foi possivel registrar as condicoes" << std::endl;
        return;
    }
    std::cout << "Contrato elaborado com SUCESSO" << std::endl;
}

void renovarContrato(DAOManager &daoManager, ContratoManager &contratoManager)
{
    listarContratos(daoManager);

    int idContrato, novoPrazo;
    double novoValor;
    std::cout << "Digite o id do contrato: ";
    std::cin >> idContrato;
    std::cout << "Digite o novo prazo (em meses): ";
    std::cin >> novoPrazo;
    std::cout << "Digite o novo valor: ";
    std::cin >> novoValor;

    if (!contratoManager.selecionarContrato(idContrato))
    {
        std::cout << "Erro: contrato inexistente" << std::endl;
        return;
    }
    if (!contratoManager.informarCondicoesRenovacao(novoPrazo, novoValor))
    {
        std::cout << "Erro: prazo ou valor invalidos" << std::endl;
        return;
    }
    std::cout << "Contrato renovado com SUCESSO" << std::endl;
}

void cancelarContrato(DAOManager &daoManager, ContratoManager &contratoManager)
{
    listarContratos(daoManager);

    int idContrato;
    std::cout << "Digite o id do contrato: ";
    std::cin >> idContrato;
    std::cout << "Digite o motivo do cancelamento: ";
    std::string motivo;
    std::cin.ignore();
    std::getline(std::cin, motivo);

    if (!contratoManager.selecionarContrato(idContrato))
    {
        std::cout << "Erro: contrato inexistente" << std::endl;
        return;
    }
    if (!contratoManager.informarMotivoEConfirmar(motivo))
    {
        std::cout << "Erro: motivo vazio ou contrato ja cancelado" << std::endl;
        return;
    }
    std::cout << "Contrato cancelado com SUCESSO" << std::endl;
}

void registrarPendencia(DAOManager &daoManager, ContratoManager &contratoManager)
{
    listarContratos(daoManager);

    int idContrato;
    std::cout << "Digite o id do contrato: ";
    std::cin >> idContrato;
    std::cout << "Digite o prazo da pendencia (dia mes ano): ";
    std::chrono::year_month_day prazo = lerData();
    std::cout << "Digite a descricao da pendencia: ";
    std::string descricao;
    std::cin.ignore();
    std::getline(std::cin, descricao);

    if (!contratoManager.selecionarContrato(idContrato))
    {
        std::cout << "Erro: contrato inexistente" << std::endl;
        return;
    }
    if (!contratoManager.registrarPendenciasEPrazos(descricao, prazo))
    {
        std::cout << "Erro: descricao vazia ou prazo invalido" << std::endl;
        return;
    }
    std::cout << "Pendencia registrada com SUCESSO" << std::endl;
}

void enviarContrato(DAOManager &daoManager, ContratoManager &contratoManager)
{
    listarContratos(daoManager);

    int idContrato;
    std::cout << "Digite o id do contrato: ";
    std::cin >> idContrato;
    std::cout << "Digite a forma de envio: ";
    std::string forma;
    std::cin.ignore();
    std::getline(std::cin, forma);

    if (!contratoManager.selecionarContrato(idContrato))
    {
        std::cout << "Erro: contrato inexistente" << std::endl;
        return;
    }
    if (!contratoManager.atualizarSituacao())
    {
        std::cout << "Erro: o contrato precisa estar elaborado" << std::endl;
        return;
    }
    std::chrono::year_month_day hoje{std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())};
    if (!contratoManager.registrarDataEFormaEnvio(hoje, forma))
    {
        std::cout << "Erro: forma de envio vazia" << std::endl;
        return;
    }
    std::cout << "Contrato enviado para assinatura com SUCESSO" << std::endl;
}

int main()
{
    std::cout << "Bem vindo ao Sistema da Imobiliária Aatena" << std::endl;

    DAOManager daoManager;
    ContratoManager contratoManager(&daoManager);
    inserirDados(daoManager);

    int opcao = 0;
    do
    {
        std::cout << "--==Menu==--" << std::endl;
        std::cout << "1) Elaborar contrato" << std::endl;
        std::cout << "2) Renovar contrato" << std::endl;
        std::cout << "3) Cancelar contrato" << std::endl;
        std::cout << "4) Registrar pendencia e prazo" << std::endl;
        std::cout << "5) Enviar contrato para assinatura" << std::endl;
        std::cout << "6) Listar contratos" << std::endl;
        std::cout << std::endl;
        std::cout << "0) Sair" << std::endl;

        std::cin >> opcao;
        switch (opcao)
        {
        case 1:
            elaborarContrato(daoManager, contratoManager);
            break;
        case 2:
            renovarContrato(daoManager, contratoManager);
            break;
        case 3:
            cancelarContrato(daoManager, contratoManager);
            break;
        case 4:
            registrarPendencia(daoManager, contratoManager);
            break;
        case 5:
            enviarContrato(daoManager, contratoManager);
            break;
        case 6:
            listarContratos(daoManager);
            break;
        default:
            break;
        }
    } while (opcao);
}
