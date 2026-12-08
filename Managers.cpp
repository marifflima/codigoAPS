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
    GerenteDAO *gerenteDAO = new GerenteDAO();
    CoordenadorLocacaoDAO *coordenadorLocacaoDAO = new CoordenadorLocacaoDAO();
    CorretorImoveisDAO *corretorImoveisDAO = new CorretorImoveisDAO();
    ProprietarioDAO *proprietarioDAO = new ProprietarioDAO();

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
        delete gerenteDAO;
        delete coordenadorLocacaoDAO;
        delete corretorImoveisDAO;
        delete proprietarioDAO;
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
    GerenteDAO *getGerenteDAO() const { return gerenteDAO; }
    CoordenadorLocacaoDAO *getCoordenadorLocacaoDAO() const { return coordenadorLocacaoDAO; }
    CorretorImoveisDAO *getCorretorImoveisDAO() const { return corretorImoveisDAO; }
    ProprietarioDAO *getProprietarioDAO() const { return proprietarioDAO; }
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
        if (!daoManager->getDocumentoDAO()->update(d))
        {
            delete d;
            return false;
        }
        return true;
    }

public:
    SolicitacaoManager(DAOManager *d) : daoManager(d) {}

    bool iniciarSolicitacao()
    {
        Solicitacao *s = daoManager->getSolicitacaoDAO()->create();
        s->setSituacao("Iniciada");
        s->setData(std::chrono::year_month_day{
            std::chrono::floor<std::chrono::days>(std::chrono::system_clock::now())});
        if (!daoManager->getSolicitacaoDAO()->update(s))
        {
            delete s;
            return false;
        }
        solicitacaoAtual = s;
        return true;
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

    void limparDocumentosPendentes()
    {
        for (Documento *d : documentosAtuais)
            delete d;
        documentosAtuais.clear();
    }

public:
    DocumentoManager(DAOManager *d) : daoManager(d) {}

    ~DocumentoManager()
    {
        limparDocumentosPendentes();
    }

    bool enviarDocumentos(const std::string &documentoCPFouCNPJ, const std::string &documentoIdentificacaoRG)
    {
        if (!validarDocumentos.validarArquivos(documentoCPFouCNPJ, documentoIdentificacaoRG))
            return false;

        limparDocumentosPendentes();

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
        for (size_t i = 0; i < documentosAtuais.size(); i++)
        {
            if (!daoManager->getDocumentoDAO()->update(documentosAtuais[i]))
            {
                for (size_t j = i; j < documentosAtuais.size(); j++)
                    delete documentosAtuais[j];
                documentosAtuais.clear();
                return false;
            }
        }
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

struct DadosEndereco
{
    std::string tipoLogradouroNome;
    std::string tipoLogradouroApelido;
    std::string logradouroNome;
    int numero = 0;
    std::string complemento;
    std::string cep;
    std::string municipioNome;
    std::string estadoNome;
    std::string estadoSigla;
};

inline Endereco *criarEndereco(const DadosEndereco &dados)
{
    TipoLogradouro *tipo = new TipoLogradouro();
    tipo->setNome(dados.tipoLogradouroNome);
    tipo->setApelido(dados.tipoLogradouroApelido);

    Logradouro *logradouro = new Logradouro();
    logradouro->setNome(dados.logradouroNome);
    logradouro->setTipoLogradouro(tipo);

    Estado *estado = new Estado();
    estado->setNome(dados.estadoNome);
    estado->setSigla(dados.estadoSigla);

    Municipio *municipio = new Municipio();
    municipio->setNome(dados.municipioNome);
    municipio->setEstado(estado);

    Endereco *endereco = new Endereco();
    endereco->setNumero(dados.numero);
    endereco->setComplemento(dados.complemento);
    endereco->setCEP(dados.cep);
    endereco->setLogradouro(logradouro);
    endereco->setMunicipio(municipio);
    return endereco;
}

class ClienteManager
{
    DAOManager *daoManager;

public:
    ClienteManager(DAOManager *d) : daoManager(d) {}

    Cliente *cadastrarClientePF(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const DadosEndereco &dadosEndereco)
    {
        if (nome.empty())
            throw "Nome obrigatorio";
        if (cpf.empty())
            throw "CPF obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";

        PessoaFisica *pf = new PessoaFisica();
        pf->setNome(nome);
        pf->setTelefone(telefone);
        pf->setEmail(email);
        pf->setDataNascimento(dataNascimento);
        pf->setCPF(cpf);
        pf->setRG(rg);
        pf->setEndereco(criarEndereco(dadosEndereco));

        Cliente *cliente = daoManager->getClienteDAO()->create();
        cliente->setPessoa(pf);
        if (!daoManager->getClienteDAO()->update(cliente))
        {
            destruirPessoa(pf);
            delete cliente;
            throw "Nao foi possivel cadastrar o cliente";
        }
        return cliente;
    }

    Cliente *cadastrarClientePJ(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cnpj,
        const DadosEndereco &dadosEndereco)
    {
        if (nome.empty())
            throw "Nome obrigatorio";
        if (cnpj.empty())
            throw "CNPJ obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";

        PessoaJuridica *pj = new PessoaJuridica();
        pj->setNome(nome);
        pj->setTelefone(telefone);
        pj->setEmail(email);
        pj->setDataNascimento(dataNascimento);
        pj->setCNPJ(cnpj);
        pj->setEndereco(criarEndereco(dadosEndereco));

        Cliente *cliente = daoManager->getClienteDAO()->create();
        cliente->setPessoa(pj);
        if (!daoManager->getClienteDAO()->update(cliente))
        {
            destruirPessoa(pj);
            delete cliente;
            throw "Nao foi possivel cadastrar o cliente";
        }
        return cliente;
    }

    Cliente *consultarCliente(int id)
    {
        Cliente *cliente = daoManager->getClienteDAO()->retrieve(id);
        if (cliente == nullptr)
            throw "Cliente inexistente";
        return cliente;
    }

    Cliente **listarClientes(int &total)
    {
        return daoManager->getClienteDAO()->list(total);
    }

    void alterarCliente(
        int id,
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &doc1,
        const std::string &doc2,
        const DadosEndereco &dadosEndereco)
    {
        Cliente *cliente = consultarCliente(id);
        Pessoa *pessoa = cliente->getPessoa();
        if (pessoa == nullptr)
            throw "Cliente sem dados pessoais";
        if (nome.empty())
            throw "Nome obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";

        if (PessoaFisica *pf = dynamic_cast<PessoaFisica *>(pessoa))
        {
            if (doc1.empty())
                throw "CPF obrigatorio";
            pf->setCPF(doc1);
            pf->setRG(doc2);
        }
        else if (PessoaJuridica *pj = dynamic_cast<PessoaJuridica *>(pessoa))
        {
            if (doc1.empty())
                throw "CNPJ obrigatorio";
            pj->setCNPJ(doc1);
        }

        pessoa->setNome(nome);
        pessoa->setTelefone(telefone);
        pessoa->setEmail(email);
        pessoa->setDataNascimento(dataNascimento);
        destruirEndereco(pessoa->getEndereco());
        pessoa->setEndereco(criarEndereco(dadosEndereco));

        if (!daoManager->getClienteDAO()->update(cliente))
            throw "Nao foi possivel atualizar o cliente";
    }

    void excluirCliente(int id)
    {
        Cliente *cliente = consultarCliente(id);

        if (!daoManager->getContratoDAO()->list(cliente).empty())
            throw "Nao e possivel excluir cliente vinculado a um contrato";

        int totalVisitas = 0;
        Visita **visitas = daoManager->getVisitaDAO()->list(totalVisitas);
        for (int i = 0; i < totalVisitas; i++)
            if (visitas[i]->getCliente() == cliente)
                throw "Nao e possivel excluir cliente vinculado a uma visita";

        int totalDocs = 0;
        Documento **docs = daoManager->getDocumentoDAO()->list(totalDocs);
        for (int i = 0; i < totalDocs; i++)
            if (cliente->getPessoa() != nullptr && docs[i]->getPessoa() == cliente->getPessoa())
                throw "Nao e possivel excluir cliente vinculado a um documento";

        if (!daoManager->getClienteDAO()->remove(cliente))
            throw "Nao foi possivel excluir o cliente";
    }
};

class FuncionarioManager
{
    DAOManager *daoManager;

    static void validarDadosBase(
        const std::string &nome,
        const std::string &cpf,
        const std::chrono::year_month_day &dataNascimento)
    {
        if (nome.empty())
            throw "Nome obrigatorio";
        if (cpf.empty())
            throw "CPF obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";
    }

    static void preencherPessoaFisica(
        PessoaFisica *pf,
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const DadosEndereco &dadosEndereco)
    {
        pf->setNome(nome);
        pf->setTelefone(telefone);
        pf->setEmail(email);
        pf->setDataNascimento(dataNascimento);
        pf->setCPF(cpf);
        pf->setRG(rg);
        destruirEndereco(pf->getEndereco());
        pf->setEndereco(criarEndereco(dadosEndereco));
    }

public:
    FuncionarioManager(DAOManager *d) : daoManager(d) {}

    Gerente *cadastrarGerente(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const DadosEndereco &dadosEndereco)
    {
        validarDadosBase(nome, cpf, dataNascimento);

        Gerente *g = daoManager->getGerenteDAO()->create();
        preencherPessoaFisica(g, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        g->setEstadoCivil(estadoCivil);
        g->setFormacao(formacao);
        g->setRegistroProfissional(registroProfissional);
        g->setCTPS(ctps);
        g->setPISPASEPNIT(pispasepnit);

        if (!daoManager->getGerenteDAO()->update(g))
        {
            destruirEndereco(g->getEndereco());
            delete g;
            throw "Nao foi possivel cadastrar o gerente";
        }
        return g;
    }

    Gerente *consultarGerente(int id)
    {
        Gerente *g = daoManager->getGerenteDAO()->retrieve(id);
        if (g == nullptr)
            throw "Gerente inexistente";
        return g;
    }

    Gerente **listarGerentes(int &total)
    {
        return daoManager->getGerenteDAO()->list(total);
    }

    void alterarGerente(
        int id,
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const DadosEndereco &dadosEndereco)
    {
        Gerente *g = consultarGerente(id);
        validarDadosBase(nome, cpf, dataNascimento);

        preencherPessoaFisica(g, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        g->setEstadoCivil(estadoCivil);
        g->setFormacao(formacao);
        g->setRegistroProfissional(registroProfissional);
        g->setCTPS(ctps);
        g->setPISPASEPNIT(pispasepnit);

        if (!daoManager->getGerenteDAO()->update(g))
            throw "Nao foi possivel atualizar o gerente";
    }

    void excluirGerente(int id)
    {
        Gerente *g = consultarGerente(id);
        if (!daoManager->getGerenteDAO()->remove(g))
            throw "Nao foi possivel excluir o gerente";
    }

    CoordenadorLocacao *cadastrarCoordenadorLocacao(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const DadosEndereco &dadosEndereco)
    {
        validarDadosBase(nome, cpf, dataNascimento);

        CoordenadorLocacao *c = daoManager->getCoordenadorLocacaoDAO()->create();
        preencherPessoaFisica(c, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        c->setEstadoCivil(estadoCivil);
        c->setFormacao(formacao);
        c->setRegistroProfissional(registroProfissional);
        c->setCTPS(ctps);
        c->setPISPASEPNIT(pispasepnit);

        if (!daoManager->getCoordenadorLocacaoDAO()->update(c))
        {
            destruirEndereco(c->getEndereco());
            delete c;
            throw "Nao foi possivel cadastrar o coordenador de locacao";
        }
        return c;
    }

    CoordenadorLocacao *consultarCoordenadorLocacao(int id)
    {
        CoordenadorLocacao *c = daoManager->getCoordenadorLocacaoDAO()->retrieve(id);
        if (c == nullptr)
            throw "Coordenador de locacao inexistente";
        return c;
    }

    CoordenadorLocacao **listarCoordenadoresLocacao(int &total)
    {
        return daoManager->getCoordenadorLocacaoDAO()->list(total);
    }

    void alterarCoordenadorLocacao(
        int id,
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const DadosEndereco &dadosEndereco)
    {
        CoordenadorLocacao *c = consultarCoordenadorLocacao(id);
        validarDadosBase(nome, cpf, dataNascimento);

        preencherPessoaFisica(c, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        c->setEstadoCivil(estadoCivil);
        c->setFormacao(formacao);
        c->setRegistroProfissional(registroProfissional);
        c->setCTPS(ctps);
        c->setPISPASEPNIT(pispasepnit);

        if (!daoManager->getCoordenadorLocacaoDAO()->update(c))
            throw "Nao foi possivel atualizar o coordenador de locacao";
    }

    void excluirCoordenadorLocacao(int id)
    {
        CoordenadorLocacao *c = consultarCoordenadorLocacao(id);
        if (!daoManager->getCoordenadorLocacaoDAO()->remove(c))
            throw "Nao foi possivel excluir o coordenador de locacao";
    }

    CorretorImoveis *cadastrarCorretorImoveis(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const std::string &inscricaoCreci,
        const DadosEndereco &dadosEndereco)
    {
        validarDadosBase(nome, cpf, dataNascimento);
        if (inscricaoCreci.empty())
            throw "Inscricao CRECI obrigatoria para corretor";

        CorretorImoveis *c = daoManager->getCorretorImoveisDAO()->create();
        preencherPessoaFisica(c, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        c->setEstadoCivil(estadoCivil);
        c->setFormacao(formacao);
        c->setRegistroProfissional(registroProfissional);
        c->setCTPS(ctps);
        c->setPISPASEPNIT(pispasepnit);
        c->setInscricaoCreci(inscricaoCreci);

        if (!daoManager->getCorretorImoveisDAO()->update(c))
        {
            destruirEndereco(c->getEndereco());
            delete c;
            throw "Nao foi possivel cadastrar o corretor de imoveis";
        }
        return c;
    }

    CorretorImoveis *consultarCorretorImoveis(int id)
    {
        CorretorImoveis *c = daoManager->getCorretorImoveisDAO()->retrieve(id);
        if (c == nullptr)
            throw "Corretor de imoveis inexistente";
        return c;
    }

    CorretorImoveis **listarCorretoresImoveis(int &total)
    {
        return daoManager->getCorretorImoveisDAO()->list(total);
    }

    void alterarCorretorImoveis(
        int id,
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const std::string &estadoCivil,
        const std::string &formacao,
        const std::string &registroProfissional,
        const std::string &ctps,
        const std::string &pispasepnit,
        const std::string &inscricaoCreci,
        const DadosEndereco &dadosEndereco)
    {
        CorretorImoveis *c = consultarCorretorImoveis(id);
        validarDadosBase(nome, cpf, dataNascimento);
        if (inscricaoCreci.empty())
            throw "Inscricao CRECI obrigatoria para corretor";

        preencherPessoaFisica(c, nome, telefone, email, dataNascimento, cpf, rg, dadosEndereco);
        c->setEstadoCivil(estadoCivil);
        c->setFormacao(formacao);
        c->setRegistroProfissional(registroProfissional);
        c->setCTPS(ctps);
        c->setPISPASEPNIT(pispasepnit);
        c->setInscricaoCreci(inscricaoCreci);

        if (!daoManager->getCorretorImoveisDAO()->update(c))
            throw "Nao foi possivel atualizar o corretor de imoveis";
    }

    void excluirCorretorImoveis(int id)
    {
        CorretorImoveis *c = consultarCorretorImoveis(id);

        int totalVisitas = 0;
        Visita **visitas = daoManager->getVisitaDAO()->list(totalVisitas);
        for (int i = 0; i < totalVisitas; i++)
            if (visitas[i]->getCorretorImoveis() == c)
                throw "Nao e possivel excluir corretor vinculado a uma visita";

        if (!daoManager->getCorretorImoveisDAO()->remove(c))
            throw "Nao foi possivel excluir o corretor de imoveis";
    }
};

class ImovelManager
{
    DAOManager *daoManager;

public:
    ImovelManager(DAOManager *d) : daoManager(d) {}

    Proprietario *cadastrarProprietarioPF(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cpf,
        const std::string &rg,
        const DadosEndereco &dadosEndereco)
    {
        if (nome.empty())
            throw "Nome do proprietario obrigatorio";
        if (cpf.empty())
            throw "CPF do proprietario obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";

        PessoaFisica *pf = new PessoaFisica();
        pf->setNome(nome);
        pf->setTelefone(telefone);
        pf->setEmail(email);
        pf->setDataNascimento(dataNascimento);
        pf->setCPF(cpf);
        pf->setRG(rg);
        pf->setEndereco(criarEndereco(dadosEndereco));

        Proprietario *prop = daoManager->getProprietarioDAO()->create();
        prop->setPessoa(pf);
        if (!daoManager->getProprietarioDAO()->update(prop))
        {
            destruirPessoa(pf);
            delete prop;
            throw "Nao foi possivel cadastrar o proprietario";
        }
        return prop;
    }

    Proprietario *cadastrarProprietarioPJ(
        const std::string &nome,
        const std::string &telefone,
        const std::string &email,
        const std::chrono::year_month_day &dataNascimento,
        const std::string &cnpj,
        const DadosEndereco &dadosEndereco)
    {
        if (nome.empty())
            throw "Nome do proprietario obrigatorio";
        if (cnpj.empty())
            throw "CNPJ do proprietario obrigatorio";
        if (dataNascimento != std::chrono::year_month_day{} && !dataNascimento.ok())
            throw "Data de nascimento invalida";

        PessoaJuridica *pj = new PessoaJuridica();
        pj->setNome(nome);
        pj->setTelefone(telefone);
        pj->setEmail(email);
        pj->setDataNascimento(dataNascimento);
        pj->setCNPJ(cnpj);
        pj->setEndereco(criarEndereco(dadosEndereco));

        Proprietario *prop = daoManager->getProprietarioDAO()->create();
        prop->setPessoa(pj);
        if (!daoManager->getProprietarioDAO()->update(prop))
        {
            destruirPessoa(pj);
            delete prop;
            throw "Nao foi possivel cadastrar o proprietario";
        }
        return prop;
    }

    Proprietario *consultarProprietario(int id)
    {
        Proprietario *p = daoManager->getProprietarioDAO()->retrieve(id);
        if (p == nullptr)
            throw "Proprietario inexistente";
        return p;
    }

    Proprietario **listarProprietarios(int &total)
    {
        return daoManager->getProprietarioDAO()->list(total);
    }

    Imovel *cadastrarImovel(
        const std::string &tipo,
        double areaImovel,
        double areaConstruida,
        int quartos,
        int banheiros,
        int vagasGaragem,
        double valor,
        const std::string &matricula,
        const std::string &cartorio,
        const std::string &conservacao,
        const std::string &situacao,
        int idProprietario,
        const DadosEndereco &dadosEndereco)
    {
        if (tipo.empty())
            throw "Tipo do imovel obrigatorio";
        if (valor <= 0)
            throw "Valor invalido";
        if (areaImovel < 0 || areaConstruida < 0 || quartos < 0 || banheiros < 0 || vagasGaragem < 0)
            throw "Medidas e quantidades nao podem ser negativas";

        Proprietario *proprietario = nullptr;
        if (idProprietario > 0)
            proprietario = consultarProprietario(idProprietario);

        Imovel *imovel = daoManager->getImovelDAO()->create();
        imovel->setTipo(tipo);
        imovel->setAreaImovel(areaImovel);
        imovel->setAreaConstruida(areaConstruida);
        imovel->setQuartos(quartos);
        imovel->setBanheiros(banheiros);
        imovel->setVagasGaragem(vagasGaragem);
        imovel->setValor(valor);
        imovel->setMatricula(matricula);
        imovel->setCartorio(cartorio);
        imovel->setConservacao(conservacao);
        imovel->setSituacao(situacao.empty() ? "disponivel" : situacao);
        imovel->setProprietario(proprietario);
        imovel->setEndereco(criarEndereco(dadosEndereco));

        if (!daoManager->getImovelDAO()->update(imovel))
        {
            destruirEndereco(imovel->getEndereco());
            delete imovel;
            throw "Nao foi possivel cadastrar o imovel";
        }
        return imovel;
    }

    Imovel *consultarImovel(int id)
    {
        Imovel *imovel = daoManager->getImovelDAO()->retrieve(id);
        if (imovel == nullptr)
            throw "Imovel inexistente";
        return imovel;
    }

    Imovel **listarImoveis(int &total)
    {
        return daoManager->getImovelDAO()->list(total);
    }

    void alterarImovel(
        int id,
        const std::string &tipo,
        double areaImovel,
        double areaConstruida,
        int quartos,
        int banheiros,
        int vagasGaragem,
        double valor,
        const std::string &matricula,
        const std::string &cartorio,
        const std::string &conservacao,
        const std::string &situacao,
        int idProprietario,
        const DadosEndereco &dadosEndereco)
    {
        Imovel *imovel = consultarImovel(id);
        if (tipo.empty())
            throw "Tipo do imovel obrigatorio";
        if (valor <= 0)
            throw "Valor invalido";
        if (areaImovel < 0 || areaConstruida < 0 || quartos < 0 || banheiros < 0 || vagasGaragem < 0)
            throw "Medidas e quantidades nao podem ser negativas";

        Proprietario *proprietario = imovel->getProprietario();
        if (idProprietario > 0)
            proprietario = consultarProprietario(idProprietario);

        imovel->setTipo(tipo);
        imovel->setAreaImovel(areaImovel);
        imovel->setAreaConstruida(areaConstruida);
        imovel->setQuartos(quartos);
        imovel->setBanheiros(banheiros);
        imovel->setVagasGaragem(vagasGaragem);
        imovel->setValor(valor);
        imovel->setMatricula(matricula);
        imovel->setCartorio(cartorio);
        imovel->setConservacao(conservacao);
        imovel->setSituacao(situacao.empty() ? imovel->getSituacao() : situacao);
        imovel->setProprietario(proprietario);
        destruirEndereco(imovel->getEndereco());
        imovel->setEndereco(criarEndereco(dadosEndereco));

        if (!daoManager->getImovelDAO()->update(imovel))
            throw "Nao foi possivel atualizar o imovel";
    }

    void excluirImovel(int id)
    {
        Imovel *imovel = consultarImovel(id);

        int totalContratos = 0;
        Contrato **contratos = daoManager->getContratoDAO()->list(totalContratos);
        for (int i = 0; i < totalContratos; i++)
            if (contratos[i]->getImovel() == imovel)
                throw "Nao e possivel excluir imovel vinculado a um contrato";

        int totalVisitas = 0;
        Visita **visitas = daoManager->getVisitaDAO()->list(totalVisitas);
        for (int i = 0; i < totalVisitas; i++)
            if (visitas[i]->getImovel() == imovel)
                throw "Nao e possivel excluir imovel vinculado a uma visita";

        int totalDocs = 0;
        Documento **docs = daoManager->getDocumentoDAO()->list(totalDocs);
        for (int i = 0; i < totalDocs; i++)
            if (docs[i]->getImovel() == imovel)
                throw "Nao e possivel excluir imovel vinculado a um documento";

        int totalDivs = 0;
        Divulgacao **divs = daoManager->getDivulgacaoDAO()->list(totalDivs);
        for (int i = 0; i < totalDivs; i++)
            if (divs[i]->getImovel() == imovel)
                throw "Nao e possivel excluir imovel vinculado a uma divulgacao";

        if (!daoManager->getImovelDAO()->remove(imovel))
            throw "Nao foi possivel excluir o imovel";
    }
};
