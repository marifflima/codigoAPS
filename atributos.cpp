#include <chrono>
#include <vector>
#include <string>

#define UNSAVED_ID 0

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
    Estado* estado;

    public:
    const std::string&getNome() const{return nome;}
    Estado* getEstado() const{return estado;}
    void setNome(const std:;string& v){nome = v;}
    void setEndereco(Estado* v){estado = v;}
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
    TipoLogradouro* tipologradouro;

    public:
    const std::string&getNome() const{return nome;}
    TipoLogradouro* getTipoLogradouro() const{return tipologradouro;}
    void setNome(const std::string& v){nome = v;}
    void setTipoLogradouro(TipoLogradouro* v){tipologradouro = v;}
};

class Endereco{
    int numero;
    std::string complemento;
    std::string cep;
    Municipio* municipio;
    Logradouro* logradouro;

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
    Endereco* endereco;
    
    public:
    const std::string&getNome() const{return nome;}
    const std::string&getTelefone() const{return telefone;}
    const std::string&getEmail() const{return email}
    std::chrono::year_month_day getDataNascimento() const{ return dataNascimento}
    Endereco* getEndereco() const{return endereco;};
    void setNome(const std::string& v){nome = v;}
    void setTelefone(const std::string& v){telefone = v;}
    void setEmail(const std::string& v){email = v;}~
    void setDataNascimento(std::chrono::year_month_day v) {dataNascimento = v;}
    void setEndereco(Endereco* v){endereco = v}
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
    void setCPF(const std:;string& v){cpf = v;}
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
    int getIDGrente() const{return idGerente;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    void setNome(int v){idGerente = v;}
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
    int getIDCoordenadorLocacao() const{return idCoorndenadorLocacao;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    void setNome(int v){idCoordenadorLocacao = v;}
    void setEstadoCivil(const std::string& v){estadoCivil = v;}
    void setFormacao(const std::string& v){formacao = v;}
    void setRegistroProfissional(const std::string& v){registroProfissional = v;}
    void setCTPS(const std::string& v){ctps = v;}
    void setPISPASEPNIT(const std::string& v){pispasepnit = v;} 
};

class CoordenadorImoveis : public PessoaFisica{
    int idCoordenadorImoveis = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string ctps;
    std::string pispasepnit;
    std::string inscricaoCRECI;

    public:
    int getIDCoordenadorImoveis() const{return idCoorndenadorImoveis;}
    const std::string&getEstadoCivil() const{return estadoCivil;}
    const std::string&getFormacao() const{return formacao;}
    const std::string&getRegistroProfissional() const{return registroProfissional;}
    const std::string&getCTPS() const{return ctps;}
    const std::string&getPISPASEPNIT() const{return pispasepnit;}
    const syd::string&getInscricaoCreci() const{return inscricaoCRECI;}
    void setNome(int v){idCoordenadorImoveis = v;}
    void setEstadoCivil(const std::string& v){estadoCivil = v;}
    void setFormacao(const std::string& v){formacao = v;}
    void setRegistroProfissional(const std::string& v){registroProfissional = v;}
    void setCTPS(const std::string& v){ctps = v;}
    void setPISPASEPNIT(const std::string& v){pispasepnit = v;} 
    void setInscricaoCreci(const std::string& v){inscricaoCRECI = v;}
};

class Cliente{
    int idCliente = UNSAVED_ID;
    Pessoa* pessoa;

    public:
    int getidCliente() const;
    void setidCliente(int v);
};

class Proprietario{
    int idProprietario = UNSAVED_ID;
    Pessoa* pessoa;
};

class Imovel{
    int idImovel = UNSAVED_ID;
    std::string tipo;
    double areaImovel;
    double areaConstruida;
    int quartos;
    int banheiros;
    int vagasGaragem;
    double valor;
    std::string matricula;
    std::string cartorio;
    std::string conservacao;
    std::string situacao;
    Proprietario* proprietario;
    Endereco* endereco;
};

class TipoDocumento{
    std::string nome;
};

class Solicitacao{
    int idSolicitacao = UNSAVED_ID;
    std::string situacao;
    std::chrono::year_month_day data;
};

class Documento{
    int idDocumento = UNSAVED_ID;
    std::string nome;
    std::string arquivo;
    std::chrono::year_month_day dataEmissao;
    std::chrono::year_month_day dataValidade;
    Pessoa* pessoa;
    TipoDocumento* tipodocumento;
    Solicitacao* solicitacao;
    Imovel* imovel;
};

class Divulgacao{
    std::chrono::year_month_day dataDivulgacao;
    std::string situacao;
    Imovel* imovel;

    public:
    Divulgacao(Imovel* imovel, std::chrono::year_month_day data, std::string canal);
};

class Visita{
    int idVisita = UNSAVED_ID;
    std::chrono::year_month_day data;
    std::string horario;
    std::chrono::system_clock::time_point dataHoraInicio;
    std::string situacao;
    std::string resultado;
    std::string observacoes;
    Cliente* cliente;
    CoordenadorImoveis* coordenadorimoveis;
    Imovel* imovel;
};

class TipoContrato{
    std::string nome;
};


class Contrato{
    int idContrato = UNSAVED_ID;
    std::chrono::year_month_day dataElaboracao;
    std::chrono::year_month_day inicioVigencia;
    std::chrono::year_month_day fimVigencia;
    double valor;
    int prazo;
    std::string garantia;
    SituacaoContrato situacao;
    std::string motivoCancelamento;
    std::chrono::year_month_day dataEnvio;
    std::chrono::year_month_day dataCancelamento;
    std::string formaEnvio;
    Imovel* imovel;
    std::vector<Pendencia> pendencia;
    TipoContrato* tipocontrato;
    std::vector<Renovacao> renovacao;
    std::vector<Aditivo> aditivo;
    Cliente* cliente;
};

class Pendencia{
    std::string descricaoPendencia;
    std::chrono::year_month_day prazo;
};

class Aditivo{
    std::chrono::year_month_day data;
    int clausula;
    std::string situacao;
    std::string justificativa;
    std::string alteracao;
    
    public:
    
    Aditivo(Contrato* contrato);
};

class Renovacao{
    int novoPrazo;
    double novoValor;
    std::chrono::year_month_day data;
    
    public:
    Renovacao(Contrato* contrato, int novoPrazo, double novoValor);
};

enum class SituacaoContrato{
    EmElaboracao,
    Elaborado,
    AguardandoAssinatura,
    Vigente,
    Cancelado
};
