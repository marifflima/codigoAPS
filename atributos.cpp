#pragma once
#include <chrono>
#include <vector>
#include <string>

#define UNSAVED_ID 0

#define MAX_CLIENTES 100
#define MAX_IMOVEIS 100
#define MAX_CONTRATOS 100
#define MAX_PENDENCIA 100
#define MAX_RENOVACAO 100
#define MAX_ADITIVO 100
#define MAX_VISITA 100
#define MAX_SOLICITACAO 100
#define MAX_DOCUMENTO 100
#define MAX_DIVULGACAO 100
#define MAX_GERENTES 100
#define MAX_COORDENADORES_LOCACAO 100
#define MAX_CORRETORES_IMOVEIS 100
#define MAX_PROPRIETARIOS 100

class Estado{
    std::string nome;
    std::string sigla;

    public:
    const std::string&getNome() const{return nome;}
    const std::string&getSigla() const{return sigla;}
    void setNome(const std::string& v){nome = v;}
    void setSigla(const std::string& v){sigla = v;}
};

class Municipio{
    std::string nome;
    Estado* estado = nullptr;

    public:
    const std::string&getNome() const{return nome;}
    Estado* getEstado() const{return estado;}
    void setNome(const std::string& v){nome = v;}
    void setEstado(Estado* v){estado = v;}
};

class TipoLogradouro{
    std::string nome;
    std::string apelido;

    public:
    const std::string&getNome() const{return nome;}
    const std::string&getApelido() const{return apelido;}
    void setNome(const std::string& v){nome = v;}
    void setApelido(const std::string& v){apelido = v;}
};

class Logradouro{
    std::string nome;
    TipoLogradouro* tipologradouro = nullptr;

    public:
    const std::string&getNome() const{return nome;}
    TipoLogradouro* getTipoLogradouro() const{return tipologradouro;}
    void setNome(const std::string& v){nome = v;}
    void setTipoLogradouro(TipoLogradouro* v){tipologradouro = v;}
};

class Endereco{
    int numero = 0;
    std::string complemento;
    std::string cep;
    Municipio* municipio = nullptr;
    Logradouro* logradouro = nullptr;

    public:
    int getNumero() const {return numero;}
    const std::string&getComplemento() const{return complemento;}
    const std::string&getCEP() const{return cep;}
    Municipio* getMunicipio() const{return municipio;}
    Logradouro* getLogradouro() const{return logradouro;}
    void setNumero(int v){numero = v;}
    void setComplemento(const std::string& v){complemento = v;}
    void setCEP(const std::string& v){cep = v;}
    void setMunicipio(Municipio* v){municipio = v;}
    void setLogradouro(Logradouro* v){logradouro = v;}
};

class Pessoa{
    protected:
    std::string nome;
    std::string telefone;
    std::string email;
    std::chrono::year_month_day dataNascimento;
    Endereco* endereco = nullptr;

    public:
    virtual ~Pessoa() = default;
    const std::string&getNome() const{return nome;}
    const std::string&getTelefone() const{return telefone;}
    const std::string&getEmail() const{return email;}
    std::chrono::year_month_day getDataNascimento() const{ return dataNascimento;}
    Endereco* getEndereco() const{return endereco;}
    void setNome(const std::string& v){nome = v;}
    void setTelefone(const std::string& v){telefone = v;}
    void setEmail(const std::string& v){email = v;}
    void setDataNascimento(std::chrono::year_month_day v) {dataNascimento = v;}
    void setEndereco(Endereco* v){endereco = v;}
};

class PessoaJuridica : public Pessoa{
    std::string cnpj;

    public:
    const std::string&getCNPJ() const{return cnpj;}
    void setCNPJ(const std::string& v){cnpj = v;}
};

class PessoaFisica : public Pessoa{
    protected:
    std::string cpf;
    std::string rg;

    public:
    const std::string&getCPF() const{return cpf;}
    const std::string&getRG() const{return rg;}
    void setCPF(const std::string& v){cpf = v;}
    void setRG(const std::string& v){rg = v;}
};

class Gerente : public PessoaFisica{
    int idGerente = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string ctps;
    std::string pispasepnit;

    public:
    int getIDGerente() const{return idGerente;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    void setIDGerente(int v){idGerente = v;}
    void setEstadoCivil(const std::string& v){estadoCivil = v;}
    void setFormacao(const std::string& v){formacao = v;}
    void setRegistroProfissional(const std::string& v){registroProfissional = v;}
    void setCTPS(const std::string& v){ctps = v;}
    void setPISPASEPNIT(const std::string& v){pispasepnit = v;}
};

class CoordenadorLocacao : public PessoaFisica{
    int idCoordenadorLocacao = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string ctps;
    std::string pispasepnit;

    public:
    int getIDCoordenadorLocacao() const{return idCoordenadorLocacao;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    void setIDCoordenadorLocacao(int v){idCoordenadorLocacao = v;}
    void setEstadoCivil(const std::string& v){estadoCivil = v;}
    void setFormacao(const std::string& v){formacao = v;}
    void setRegistroProfissional(const std::string& v){registroProfissional = v;}
    void setCTPS(const std::string& v){ctps = v;}
    void setPISPASEPNIT(const std::string& v){pispasepnit = v;}
};

class CorretorImoveis : public PessoaFisica{
    int idCorretorImoveis = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string ctps;
    std::string pispasepnit;
    std::string inscricaoCRECI;

    public:
    int getIDCorretorImoveis() const{return idCorretorImoveis;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    const std::string&getInscricaoCreci() const{return inscricaoCRECI;}
    void setIDCorretorImoveis(int v){idCorretorImoveis = v;}
    void setEstadoCivil(const std::string& v){estadoCivil = v;}
    void setFormacao(const std::string& v){formacao = v;}
    void setRegistroProfissional(const std::string& v){registroProfissional = v;}
    void setCTPS(const std::string& v){ctps = v;}
    void setPISPASEPNIT(const std::string& v){pispasepnit = v;}
    void setInscricaoCreci(const std::string& v){inscricaoCRECI = v;}
};

class Cliente{
    int idCliente = UNSAVED_ID;
    Pessoa* pessoa = nullptr;

    public:
    int getIDCliente() const{return idCliente;}
    Pessoa* getPessoa() const{return pessoa;}
    void setIDCliente(int v){idCliente = v;}
    void setPessoa(Pessoa* v){pessoa = v;}
};

class Proprietario{
    int idProprietario = UNSAVED_ID;
    Pessoa* pessoa = nullptr;

    public:
    int getIDProprietario() const{return idProprietario;}
    Pessoa* getPessoa() const{return pessoa;}
    void setIDProprietario(int v){idProprietario = v;}
    void setPessoa(Pessoa* v){pessoa = v;}
};

class Imovel{
    int idImovel = UNSAVED_ID;
    std::string tipo;
    double areaImovel = 0;
    double areaConstruida = 0;
    int quartos = 0;
    int banheiros = 0;
    int vagasGaragem = 0;
    double valor = 0;
    std::string matricula;
    std::string cartorio;
    std::string conservacao;
    std::string situacao;
    Proprietario* proprietario = nullptr;
    Endereco* endereco = nullptr;

    public:
    int getIDImovel() const{return idImovel;}
    const std::string&getTipo() const{return tipo;}
    double getAreaImovel() const{return areaImovel;}
    double getAreaConstruida() const{return areaConstruida;}
    int getQuartos() const{return quartos;}
    int getBanheiros() const{return banheiros;}
    int getVagasGaragem() const{return vagasGaragem;}
    double getValor() const{return valor;}
    const std::string&getMatricula() const{return matricula;}
    const std::string&getCartorio() const{return cartorio;}
    const std::string&getConservacao() const{return conservacao;}
    const std::string&getSituacao() const{return situacao;}
    Proprietario* getProprietario() const{return proprietario;}
    Endereco* getEndereco() const{return endereco;}
    void setIDImovel(int v){idImovel = v;}
    void setTipo(const std::string& v){tipo = v;}
    void setAreaImovel(double v){areaImovel = v;}
    void setAreaConstruida(double v){areaConstruida = v;}
    void setQuartos(int v){quartos = v;}
    void setBanheiros(int v){banheiros = v;}
    void setVagasGaragem(int v){vagasGaragem = v;}
    void setValor(double v){valor = v;}
    void setMatricula(const std::string& v){matricula = v;}
    void setCartorio(const std::string& v){cartorio = v;}
    void setConservacao(const std::string& v){conservacao = v;}
    void setSituacao(const std::string& v){situacao = v;}
    void setProprietario(Proprietario* v){proprietario = v;}
    void setEndereco(Endereco* v){endereco = v;}
};

class TipoDocumento{
    std::string nome;

    public:
    const std::string&getNome() const{return nome;}
    void setNome(const std::string& v){nome = v;}
};

class Solicitacao{
    int idSolicitacao = UNSAVED_ID;
    std::string situacao;
    std::chrono::year_month_day data;

    public:
    int getIDSolicitacao() const{return idSolicitacao;}
    const std::string&getSituacao() const{return situacao;}
    const std::chrono::year_month_day&getData() const{return data;}
    void setIDSolicitacao(int v){idSolicitacao = v;}
    void setSituacao(const std::string& v){situacao = v;}
    void setData(const std::chrono::year_month_day& v){data = v;}
};

class Documento{
    int idDocumento = UNSAVED_ID;
    std::string nome;
    std::string arquivo;
    std::chrono::year_month_day dataEmissao;
    std::chrono::year_month_day dataValidade;
    Pessoa* pessoa = nullptr;
    TipoDocumento* tipodocumento = nullptr;
    Solicitacao* solicitacao = nullptr;
    Imovel* imovel = nullptr;

    public:
    int getIDDocumento() const{return idDocumento;}
    const std::string&getNome() const{return nome;}
    const std::string&getArquivo() const{return arquivo;}
    const std::chrono::year_month_day&getDataEmissao() const{return dataEmissao;}
    const std::chrono::year_month_day&getDataValidade() const{return dataValidade;}
    Pessoa* getPessoa() const{return pessoa;}
    TipoDocumento* getTipoDocumento() const{return tipodocumento;}
    Solicitacao* getSolicitacao() const{return solicitacao;}
    Imovel* getImovel() const{return imovel;}
    void setIDDocumento(int v){idDocumento = v;}
    void setNome(const std::string& v){nome = v;}
    void setArquivo(const std::string& v){arquivo = v;}
    void setDataEmissao(const std::chrono::year_month_day& v){dataEmissao = v;}
    void setDataValidade(const std::chrono::year_month_day& v){dataValidade = v;}
    void setPessoa(Pessoa* v){pessoa = v;}
    void setTipoDocumento(TipoDocumento* v){tipodocumento = v;}
    void setSolicitacao(Solicitacao* v){solicitacao = v;}
    void setImovel(Imovel* v){imovel = v;}
};

class Divulgacao{
    int idDivulgacao = UNSAVED_ID;
    std::chrono::year_month_day dataDivulgacao;
    std::string canal;
    std::string situacao;
    Imovel* imovel = nullptr;

    public:
    Divulgacao() = default;
    Divulgacao(Imovel* imovel, std::chrono::year_month_day data, std::string canal)
        : dataDivulgacao(data), canal(canal), imovel(imovel) {}
    int getIDDivulgacao() const{return idDivulgacao;}
    const std::chrono::year_month_day&getDataDivulgacao() const{return dataDivulgacao;}
    const std::string&getCanal() const{return canal;}
    const std::string&getSituacao() const{return situacao;}
    Imovel* getImovel() const{return imovel;}
    void setIDDivulgacao(int v){idDivulgacao = v;}
    void setCanal(const std::string& v){canal = v;}
    void setDataDivulgacao(const std::chrono::year_month_day& v){dataDivulgacao = v;}
    void setSituacao(const std::string& v){situacao = v;}
    void setImovel(Imovel* v){imovel = v;}
};

class Visita{
    int idVisita = UNSAVED_ID;
    std::chrono::year_month_day data;
    std::string horario;
    std::chrono::system_clock::time_point dataHoraInicio;
    std::string situacao;
    std::string resultado;
    std::string observacoes;
    Cliente* cliente = nullptr;
    CorretorImoveis* corretorimoveis = nullptr;
    Imovel* imovel = nullptr;

    public:
    int getIDVisita() const{return idVisita;}
    const std::chrono::year_month_day&getData() const{return data;}
    const std::string&getHorario() const{return horario;}
    const std::chrono::system_clock::time_point&getDataHoraInicio() const{return dataHoraInicio;}
    const std::string&getSituacao() const{return situacao;}
    const std::string&getResultado() const{return resultado;}
    const std::string&getObservacoes() const{return observacoes;}
    Cliente* getCliente() const{return cliente;}
    CorretorImoveis* getCorretorImoveis() const{return corretorimoveis;}
    Imovel* getImovel() const{return imovel;}
    void setIDVisita(int v){idVisita = v;}
    void setData(const std::chrono::year_month_day& v){data = v;}
    void setHorario(const std::string& v){horario = v;}
    void setDataHoraInicio(const std::chrono::system_clock::time_point& v){dataHoraInicio = v;}
    void setSituacao(const std::string& v){situacao = v;}
    void setResultado(const std::string& v){resultado = v;}
    void setObservacoes(const std::string& v){observacoes = v;}
    void setCliente(Cliente* v){cliente = v;}
    void setCorretorImoveis(CorretorImoveis* v){corretorimoveis = v;}
    void setImovel(Imovel* v){imovel = v;}
};

class TipoContrato{
    std::string nome;

    public:
    const std::string&getNome() const{return nome;}
    void setNome(const std::string& v){nome = v;}
};

class Contrato;

enum class SituacaoContrato{
    EmElaboracao,
    Elaborado,
    AguardandoAssinatura,
    Vigente,
    Cancelado
};

class Pendencia{
    int IdPendencia = UNSAVED_ID;
    std::string descricaoPendencia;
    std::chrono::year_month_day prazo;

    public:
    int getIDPendencia() const{return IdPendencia;}
    const std::string&getDescricaoPendencia() const{return descricaoPendencia;}
    const std::chrono::year_month_day&getPrazo() const{return prazo;}
    void setIDPendencia(int v){IdPendencia = v;}
    void setDescricaoPendencia(const std::string& v){descricaoPendencia = v;}
    void setPrazo(const std::chrono::year_month_day& v){prazo = v;}
};

class Aditivo{
    int idAditivo = UNSAVED_ID;
    std::chrono::year_month_day data;
    int clausula = 0;
    std::string situacao;
    std::string justificativa;
    std::string alteracao;

    public:
    Aditivo() = default;
    Aditivo(Contrato* contrato){}
    int getIDAditivo() const{return idAditivo;}
    const std::chrono::year_month_day&getData() const{return data;}
    int getClausula() const{return clausula;}
    const std::string&getSituacao() const{return situacao;}
    const std::string&getJustificativa() const{return justificativa;}
    const std::string&getAlteracao() const{return alteracao;}
    void setData(const std::chrono::year_month_day& v){data = v;}
    void setIDAditivo(int v){idAditivo = v;}
    void setClausula(int v){clausula = v;}
    void setSituacao(const std::string& v){situacao = v;}
    void setJustificativa(const std::string& v){justificativa = v;}
    void setAlteracao(const std::string& v){alteracao = v;}
};

class Renovacao{
    int idRenovacao = UNSAVED_ID;
    int novoPrazo = 0;
    double novoValor = 0;
    std::chrono::year_month_day data;

    public:
    Renovacao() = default;
    Renovacao(Contrato* contrato, int novoPrazo, double novoValor)
        : novoPrazo(novoPrazo), novoValor(novoValor) {}
    int getIDRenovacao() const{return idRenovacao;}
    int getNovoPrazo() const{return novoPrazo;}
    double getNovoValor() const{return novoValor;}
    const std::chrono::year_month_day&getData() const{return data;}
    void setIDRenovacao(int v){idRenovacao = v;};
    void setNovoPrazo(int v){novoPrazo = v;}
    void setNovoValor(double v){novoValor = v;}
    void setData(const std::chrono::year_month_day& v){data = v;}
};

class Contrato{
    int idContrato = UNSAVED_ID;
    std::chrono::year_month_day dataElaboracao;
    std::chrono::year_month_day inicioVigencia;
    std::chrono::year_month_day fimVigencia;
    double valor = 0;
    int prazo = 0;
    std::string garantia;
    SituacaoContrato situacao = SituacaoContrato::EmElaboracao;
    std::string motivoCancelamento;
    std::chrono::year_month_day dataEnvio;
    std::chrono::year_month_day dataCancelamento;
    std::string formaEnvio;
    Imovel* imovel = nullptr;
    std::vector<Pendencia> pendencia;
    TipoContrato* tipocontrato = nullptr;
    std::vector<Renovacao> renovacao;
    std::vector<Aditivo> aditivo;
    Cliente* cliente = nullptr;

    public:
    int getIDContrato() const{return idContrato;}
    const std::chrono::year_month_day&getDataElaboracao() const{return dataElaboracao;}
    const std::chrono::year_month_day&getInicioVigencia() const{return inicioVigencia;}
    const std::chrono::year_month_day&getFimVigencia() const{return fimVigencia;}
    double getValor() const{return valor;}
    int getPrazo() const{return prazo;}
    const std::string&getGarantia() const{return garantia;}
    SituacaoContrato getSituacao() const{return situacao;}
    const std::string&getMotivoCancelamento() const{return motivoCancelamento;}
    const std::chrono::year_month_day&getDataEnvio() const{return dataEnvio;}
    const std::chrono::year_month_day&getDataCancelamento() const{return dataCancelamento;}
    const std::string&getFormaEnvio() const{return formaEnvio;}
    Imovel* getImovel() const{return imovel;}
    const std::vector<Pendencia>&getPendencia() const{return pendencia;}
    TipoContrato* getTipoContrato() const{return tipocontrato;}
    const std::vector<Renovacao>&getRenovacao() const{return renovacao;}
    const std::vector<Aditivo>&getAditivo() const{return aditivo;}
    Cliente* getCliente() const{return cliente;}

    void setIDContrato(int v){idContrato = v;}
    void setDataElaboracao(const std::chrono::year_month_day& v){dataElaboracao = v;}
    void setInicioVigencia(const std::chrono::year_month_day& v){inicioVigencia = v;}
    void setFimVigencia(const std::chrono::year_month_day& v){fimVigencia = v;}
    void setValor(double v){valor = v;}
    void setPrazo(int v){prazo = v;}
    void setGarantia(const std::string& v){garantia = v;}
    void setSituacao(SituacaoContrato v){situacao = v;}
    void setMotivoCancelamento(const std::string& v){motivoCancelamento = v;}
    void setDataEnvio(const std::chrono::year_month_day& v){dataEnvio = v;}
    void setDataCancelamento(const std::chrono::year_month_day& v){dataCancelamento = v;}
    void setFormaEnvio(const std::string& v){formaEnvio = v;}
    void setImovel(Imovel* v){imovel = v;}
    void setPendencia(const std::vector<Pendencia>& v){pendencia = v;}
    void setTipoContrato(TipoContrato* v){tipocontrato = v;}
    void setRenovacao(const std::vector<Renovacao>& v){renovacao = v;}
    void setAditivo(const std::vector<Aditivo>& v){aditivo = v;}
    void setCliente(Cliente* v){cliente = v;}
};

inline void destruirEndereco(Endereco* e){
    if(e == nullptr) return;
    if(e->getMunicipio() != nullptr){
        delete e->getMunicipio()->getEstado();
        delete e->getMunicipio();
    }
    if(e->getLogradouro() != nullptr){
        delete e->getLogradouro()->getTipoLogradouro();
        delete e->getLogradouro();
    }
    delete e;
}

inline void destruirPessoa(Pessoa* p){
    if(p == nullptr) return;
    destruirEndereco(p->getEndereco());
    delete p;
}