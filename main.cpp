#include <iostream>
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

template <typename T>
T lerNumero(){
    T numero;
    while (!(std::cin >> numero))
    {
        std::cin.clear();
        std::cin.ignore(10000, '\n');
        std::cout << "Valor invalido, digite novamente: ";
    }
    std::cin.ignore(10000, '\n');
    return numero;
}

std::string lerTexto(){
    std::string texto;
    std::getline(std::cin, texto);
    return texto;
}

std::chrono::year_month_day lerData(){
    int dia, mes, ano;
    std::string linha = lerTexto();
    if (std::sscanf(linha.c_str(), "%d%*[ /-]%d%*[ /-]%d", &dia, &mes, &ano) != 3)
        return std::chrono::year_month_day{};
    if (dia < 1 || dia > 31 || mes < 1 || mes > 12)
        return std::chrono::year_month_day{};
    return std::chrono::year_month_day{std::chrono::year{ano}, std::chrono::month{(unsigned)mes}, std::chrono::day{(unsigned)dia}};
}

void inserirDados(DAOManager &daoManager){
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

void listarClientes(DAOManager &daoManager){
    int total;
    Cliente **clientes = daoManager.getClienteDAO()->list(total);

    std::cout << "--- CLIENTES ---" << std::endl;
    for (int i = 0; i < total; i++)
        std::cout << clientes[i]->getIDCliente() << " - " << clientes[i]->getPessoa()->getNome() << std::endl;
    std::cout << std::endl;
}

void listarImoveisDisponiveis(DAOManager &daoManager){
    int total;
    Imovel **imoveis = daoManager.getImovelDAO()->list(total);

    std::cout << "--- IMOVEIS DISPONIVEIS ---" << std::endl;
    for (int i = 0; i < total; i++)
        if (imoveis[i]->getSituacao() == "disponivel")
            std::cout << imoveis[i]->getIDImovel() << " - " << imoveis[i]->getTipo() << " - R$ " << imoveis[i]->getValor() << std::endl;
    std::cout << std::endl;
}

void listarContratos(DAOManager &daoManager){
    int total;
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

void selecionarClienteEImovel(DAOManager &daoManager, ContratoManager &contratoManager){
    std::cout << std::endl;
    try
    {
        listarClientes(daoManager);
        listarImoveisDisponiveis(daoManager);

        std::cout << "Digite o id do cliente: ";
        int idCliente = lerNumero<int>();
        std::cout << "Digite o id do imovel: ";
        int idImovel = lerNumero<int>();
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
        double valor = lerNumero<double>();
        std::cout << "Digite o prazo (em meses): ";
        int prazo = lerNumero<int>();
        std::cout << "Digite a data de inicio (dd/mm/aaaa): ";
        std::chrono::year_month_day dataInicio = lerData();
        std::cout << "Digite a garantia: ";
        std::string garantia = lerTexto();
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
        int idContrato = lerNumero<int>();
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
        int novoPrazo = lerNumero<int>();
        std::cout << "Digite o novo valor: ";
        double novoValor = lerNumero<double>();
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
        std::string motivo = lerTexto();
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
        std::chrono::year_month_day prazo = lerData();
        std::cout << "Digite a descricao da pendencia: ";
        std::string descricao = lerTexto();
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
        std::string forma = lerTexto();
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

int main(){
    std::cout << "Bem vindo ao Sistema da Imobiliaria Aatena" << std::endl;
    std::cout << std::endl;

    DAOManager daoManager;
    ContratoManager contratoManager(&daoManager);
    inserirDados(daoManager);

    int opcao = 0;
    do
    {
        std::cout << "--==Menu==--" << std::endl;
        std::cout << "1) Selecionar cliente e imovel" << std::endl;
        std::cout << "2) Informar condicoes do contrato" << std::endl;
        std::cout << "3) Selecionar contrato" << std::endl;
        std::cout << "4) Informar condicoes da renovacao" << std::endl;
        std::cout << "5) Informar motivo e confirmar cancelamento" << std::endl;
        std::cout << "6) Registrar pendencias e prazos" << std::endl;
        std::cout << "7) Atualizar situacao (aguardando assinatura)" << std::endl;
        std::cout << "8) Registrar data e forma de envio" << std::endl;
        std::cout << "9) Listar contratos" << std::endl;
        std::cout << std::endl;
        std::cout << "0) Sair" << std::endl;
        std::cout << std::endl;
        std::cout << "Opção: ";

        opcao = lerNumero<int>();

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
            break;
        default:
            std::cout << std::endl;
            std::cout << "Opção invalida" << std::endl;
            std::cout << std::endl;
            break;
        }
    } while (opcao != 0);
}
