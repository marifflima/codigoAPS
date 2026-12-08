#pragma once
#include "DAOs.cpp"

class DAOManager
{
    ImovelDAO *imovelDAO = new ImovelDAO();
    ClienteDAO *clienteDAO = new ClienteDAO();
    ContratoDAO *contratoDAO = new ContratoDAO();
    PendenciaDAO *pendenciaDAO = new PendenciaDAO();
    RenovacaoDAO *renovacaoDAO = new RenovacaoDAO();
    AditivoDAO *aditivoDAO = new AditivoDAO();
    VisitaDAO *visitaDAO = new VisitaDAO();
    SolicitacaoDAO *solicitacaoDAO = new SolicitacaoDAO();
    DocumentoDAO *documentoDAO = new DocumentoDAO();
    DivulgacaoDAO *divulgacaoDAO = new DivulgacaoDAO();

public:
    ~DAOManager()
    {
        delete imovelDAO;
        delete clienteDAO;
        delete contratoDAO;
        delete pendenciaDAO;
        delete renovacaoDAO;
        delete aditivoDAO;
        delete visitaDAO;
        delete solicitacaoDAO;
        delete documentoDAO;
        delete divulgacaoDAO;
    }

    ImovelDAO *getImovelDAO() const { return imovelDAO; }
    ClienteDAO *getClienteDAO() const { return clienteDAO; }
    ContratoDAO *getContratoDAO() const { return contratoDAO; }
    PendenciaDAO *getPendenciaDAO() const { return pendenciaDAO; }
    RenovacaoDAO *getRenovacaoDAO() const { return renovacaoDAO; }
    AditivoDAO *getAditivoDAO() const { return aditivoDAO; }
    VisitaDAO *getVisitaDAO() const { return visitaDAO; }
    SolicitacaoDAO *getSolicitacaoDAO() const { return solicitacaoDAO; }
    DocumentoDAO *getDocumentoDAO() const { return documentoDAO; }
    DivulgacaoDAO *getDivulgacaoDAO() const { return divulgacaoDAO; }
};

class VisitaManager
{
    DAOManager *daoManager;
    Visita *visitaAtual = nullptr;

public:
    VisitaManager(DAOManager *d) : daoManager(d) {}

    bool selecionarVisita(int idVisita)
    {
        visitaAtual = daoManager->getVisitaDAO()->retrieve(idVisita);
        return visitaAtual != nullptr;
    }

    bool confirmarAgendamento()
    {
        if (visitaAtual == nullptr)
            return false;
        visitaAtual->setSituacao("Agendada");
        return daoManager->getVisitaDAO()->update(visitaAtual);
    }

    bool confirmarInicioApresentacao()
    {
        if (visitaAtual == nullptr)
            return false;
        visitaAtual->setDataHoraInicio(std::chrono::system_clock::now());
        visitaAtual->setSituacao("Em andamento");
        return daoManager->getVisitaDAO()->update(visitaAtual);
    }

    bool informarResultadosObservacoes(const std::string &resultado, const std::string &observacoes)
    {
        if (visitaAtual == nullptr)
            return false;
        visitaAtual->setResultado(resultado);
        visitaAtual->setObservacoes(observacoes);
        visitaAtual->setSituacao("Concluida");
        return daoManager->getVisitaDAO()->update(visitaAtual);
    }
};

//---------------------------------------------------------------------------//

class ValidarDocumentos
{
public:
    bool validarArquivos(const std::string &documentoCPFouCNPJ, const std::string &documentoIdentificacaoRG)
    {
        return !documentoCPFouCNPJ.empty() && !documentoIdentificacaoRG.empty();
    }
};

class SolicitacaoManager
{
    DAOManager *daoManager;
    Solicitacao *solicitacaoAtual = nullptr;

    bool criarDocumento(const std::string &nome, const std::string &arquivo)
    {
        if (arquivo.empty())
            return false;
        Documento *d = daoManager->getDocumentoDAO()->create();
        d->setNome(nome);
        d->setArquivo(arquivo);
        d->setSolicitacao(solicitacaoAtual);
        return daoManager->getDocumentoDAO()->update(d);
    }

public:
    SolicitacaoManager(DAOManager *d) : daoManager(d) {}

    bool iniciarSolicitacao()
    {
        solicitacaoAtual = daoManager->getSolicitacaoDAO()->create();
        solicitacaoAtual->setSituacao("Iniciada");
        solicitacaoAtual->setData(std::chrono::year_month_day{
            std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())});
        return daoManager->getSolicitacaoDAO()->update(solicitacaoAtual);
    }

    bool selecionarSolicitacao(int idSolicitacao)
    {
        solicitacaoAtual = daoManager->getSolicitacaoDAO()->retrieve(idSolicitacao);
        return solicitacaoAtual != nullptr;
    }

    bool fornecerDocumentos(const std::string &cpfOuCnpj, const std::string &rg, const std::string &certidao, const std::string &comprovanteResidencia, const std::string &comprovanteRenda)
    {
        if (solicitacaoAtual == nullptr)
            return false;
        return criarDocumento("CPF/CNPJ", cpfOuCnpj) && criarDocumento("RG", rg) && criarDocumento("Certidao", certidao) && criarDocumento("Comprovante de residencia", comprovanteResidencia) && criarDocumento("Comprovante de renda", comprovanteRenda);
    }

    bool registrarDocumentacaoEVincularClienteAoImovel()
    {
        if (solicitacaoAtual == nullptr)
            return false;
        solicitacaoAtual->setSituacao("Documentacao registrada");
        return daoManager->getSolicitacaoDAO()->update(solicitacaoAtual);
    }

    bool alterarStatusDaSolicitacao(const std::string &status)
    {
        if (solicitacaoAtual == nullptr)
            return false;
        solicitacaoAtual->setSituacao(status);
        return daoManager->getSolicitacaoDAO()->update(solicitacaoAtual);
    }
};

class DocumentoManager
{
    DAOManager *daoManager;
    ValidarDocumentos validarDocumentos;
    std::vector<Documento *> documentosAtuais;

public:
    DocumentoManager(DAOManager *d) : daoManager(d) {}

    bool enviarDocumentos(const std::string &documentoCPFouCNPJ, const std::string &documentoIdentificacaoRG)
    {
        if (!validarDocumentos.validarArquivos(documentoCPFouCNPJ, documentoIdentificacaoRG))
            return false;

        documentosAtuais.clear();

        Documento *d1 = daoManager->getDocumentoDAO()->create();
        d1->setNome("CPF/CNPJ");
        d1->setArquivo(documentoCPFouCNPJ);

        Documento *d2 = daoManager->getDocumentoDAO()->create();
        d2->setNome("RG");
        d2->setArquivo(documentoIdentificacaoRG);

        documentosAtuais.push_back(d1);
        documentosAtuais.push_back(d2);
        return true;
    }

    bool confirmarEnvio()
    {
        if (documentosAtuais.empty())
            return false;
        for (Documento *d : documentosAtuais)
            if (!daoManager->getDocumentoDAO()->update(d))
                return false;
        documentosAtuais.clear();
        return true;
    }
};

class ContratoManager
{
    DAOManager *daoManager;
    Contrato *contratoAtual = nullptr;

public:
    ContratoManager(DAOManager *d) : daoManager(d) {}

    void selecionarClienteEImovel(int idCliente, int idImovel)
    {
        Cliente *cliente = daoManager->getClienteDAO()->retrieve(idCliente);
        if (cliente == nullptr)
            throw "Cliente inexistente";

        Imovel *imovel = daoManager->getImovelDAO()->retrieve(idImovel);
        if (imovel == nullptr)
            throw "Imovel inexistente";
        if (imovel->getSituacao() != "disponivel")
            throw "Imovel indisponivel";

        Contrato *contrato = daoManager->getContratoDAO()->create();
        contrato->setCliente(cliente);
        contrato->setImovel(imovel);
        contrato->setSituacao(SituacaoContrato::EmElaboracao);
        if (!daoManager->getContratoDAO()->update(contrato))
        {
            delete contrato;
            throw "Nao foi possivel criar o contrato";
        }
        contratoAtual = contrato;
    }

    void informarCondicoes(double valor, int prazo, const std::chrono::year_month_day &dataInicio, const std::string &garantia)
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (contratoAtual->getSituacao() != SituacaoContrato::EmElaboracao)
            throw "O contrato precisa estar em elaboracao";
        if (valor <= 0)
            throw "Valor invalido";
        if (prazo <= 0)
            throw "Prazo invalido";
        if (!dataInicio.ok())
            throw "Data invalida";

        Imovel *imovel = contratoAtual->getImovel();
        if (imovel == nullptr)
            throw "Contrato sem imovel";

        contratoAtual->setValor(valor);
        contratoAtual->setPrazo(prazo);
        contratoAtual->setInicioVigencia(dataInicio);
        contratoAtual->setGarantia(garantia);
        contratoAtual->setSituacao(SituacaoContrato::Elaborado);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";

        imovel->setSituacao("locado");
        if (!daoManager->getImovelDAO()->update(imovel))
            throw "Nao foi possivel atualizar o imovel";
    }

    void selecionarContrato(int idContrato)
    {
        Contrato *contrato = daoManager->getContratoDAO()->retrieve(idContrato);
        if (contrato == nullptr)
            throw "Contrato inexistente";
        contratoAtual = contrato;
    }

    void informarCondicoesRenovacao(int novoPrazo, double novoValor)
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (contratoAtual->getSituacao() == SituacaoContrato::Cancelado)
            throw "Contrato cancelado nao pode ser renovado";
        if (novoPrazo <= 0)
            throw "Prazo invalido";
        if (novoValor <= 0)
            throw "Valor invalido";

        contratoAtual->setPrazo(novoPrazo);
        contratoAtual->setValor(novoValor);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";
    }

    void informarMotivoEConfirmar(const std::string &motivo)
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (contratoAtual->getSituacao() == SituacaoContrato::Cancelado)
            throw "Contrato ja cancelado";
        if (motivo.empty())
            throw "Motivo vazio";

        contratoAtual->setMotivoCancelamento(motivo);
        contratoAtual->setSituacao(SituacaoContrato::Cancelado);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";

        Imovel *imovel = contratoAtual->getImovel();
        if (imovel != nullptr)
        {
            imovel->setSituacao("disponivel");
            if (!daoManager->getImovelDAO()->update(imovel))
                throw "Nao foi possivel atualizar o imovel";
        }
    }

    void registrarPendenciasEPrazos(const std::string &descricao, const std::chrono::year_month_day &prazo)
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (descricao.empty())
            throw "Descricao vazia";
        if (!prazo.ok())
            throw "Data invalida";

        Pendencia *pendencia = daoManager->getPendenciaDAO()->create();
        pendencia->setDescricaoPendencia(descricao);
        pendencia->setPrazo(prazo);
        if (!daoManager->getPendenciaDAO()->update(pendencia))
        {
            delete pendencia;
            throw "Nao foi possivel salvar a pendencia";
        }

        auto lista = contratoAtual->getPendencia();
        lista.push_back(*pendencia);
        contratoAtual->setPendencia(lista);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";
    }

    void atualizarSituacao()
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (contratoAtual->getSituacao() != SituacaoContrato::Elaborado)
            throw "O contrato precisa estar elaborado";

        contratoAtual->setSituacao(SituacaoContrato::AguardandoAssinatura);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";
    }

    void registrarDataEFormaEnvio(const std::chrono::year_month_day &data, const std::string &formaEnvio)
    {
        if (contratoAtual == nullptr)
            throw "Nenhum contrato selecionado";
        if (contratoAtual->getSituacao() != SituacaoContrato::AguardandoAssinatura)
            throw "O contrato precisa estar aguardando assinatura";
        if (!data.ok())
            throw "Data invalida";
        if (formaEnvio.empty())
            throw "Forma de envio vazia";

        contratoAtual->setDataEnvio(data);
        contratoAtual->setFormaEnvio(formaEnvio);
        if (!daoManager->getContratoDAO()->update(contratoAtual))
            throw "Nao foi possivel salvar o contrato";
    }
};
