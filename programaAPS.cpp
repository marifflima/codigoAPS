#include <stdio.h>
#include <ctime>

#define UNSAVED_ID 0

class Pessoa{
    std::string nome;
    std::string telefone;
    std::string email;
    std::chrono::year_month_day dataNascimento;
    Endereco* endereco;
};

class PessoaJuridica{
    std::string CNPJ;
};

class PessoaFisica{
    std::string CPF;
    std::string RG;
};

class Gerente{
    int idGerente = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string CTPS;
    std::string PISPASEPNIT;
};

class CoordenadorLocacao{
    int idCoordenadorLocacao = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string CTPS;
    std::string PISPASEPNIT;
};

class CoordenadorImoveis{
    int idCorretorImoveis = UNSAVED_ID;
    std::string estadoCivil;
    std::string formacao;
    std::string registroProfissional;
    std::string CTPS;
    std::string PISPASEPNIT;
    std::string inscricaoCRECI;
};

class Cliente{
    int idCliente = UNSAVED_ID;
    Pessoa* pessoa;
    std::vector<Contrato> contrato;
};

class Proprietario{
    int idProprietario = UNSAVED_ID;
    Pessoa* pessoa;
}

class Endereco{
    int numero;
    std::string complemento;
    std::string CEP;
    Municipio* municipio;
    Logradouro* logradouro;
};

class Logradouro{
    std::string nome;
};

class TipoLogradouro{
    std::string nome;
    std::string apelido;
    std::vector<Logradouro> logradouro;
}

class Municipio{
    std::string nome;
    Estado* estado;
};

class Estado{
    std::string nome;
    std::string sigla;
};

class Imovel{
    int idImovel = UNSAVED_ID;
    std::string tipo;
    float areaImovel;
    float areConstruida;
    int quartos;
    int banheiros;
    int vagasGaragem;
    float valor;
    std::string matricula;
    std::string cartorio;
    std::string conservacao;
    std::string situacao;
    Documento* documento;
    Proprietario* proprietario;
};

class Documento{
    int idDocumento: UNSAVED_ID;
    std::string: nome;
    std::string: arquivo;
    std::chrono::year_month_day dataEmissao;
    std::chrono::year_month_day dataValidade;
    Pessoa* pessoa;
    std::vector<TipoDocumento> tipodocumento;
    std::vector<Solicitacao> solicitacao;
}

class tipoDocumento{
    std::string nome;
};

class Solicitacao{
    int idSolicitacao = UNSAVED_ID;
    std::string situacao;
    std::chrono::year_month_day data;
};

class Divulgacao{
    std::chrono::year_month_day dataDivulgacao;
    std::string situacao;
    Imovel* imovel;

    public:
    Divulgacao(Imovel imovel, date data, string canal);
};

class Visita{
    int idVisita = UNSAVED_ID;
    std::chrono::year_month_day data;
    std::string horario;
    std::chrono::year_month_day dataHoraInicio;
    std::string situacao;
    std::string resultado;
    std::string observacoes;
    Cliente* cliente;
    CoordenadorImoveis* coordenadorimoveis;
    Imovel* imovel;
}

enum class SituacaoContrato{
    EmElaboracao,
    Elaborado,
    AguardandoAssinatura,
    Vigente,
    Cancelado
};

class Contrato{
    int idContrato = UNSAVED_ID;
    std::chrono::year_month_day dataElaboracao;
    std::chrono::year_month_day inicioVigencia;
    std::chrono::year_month_day fimVigencia;
    float valor;
    int prazo;
    std::string garantia;
    situacao SituacaoContrato;
    std::string motivoCancelamento;
    std::chrono::year_month_day dataEnvio;
    std::chrono::year_month_day dataCancelamento;
    std::string formaEnvio;
}

class TipoContrato{
    std::string nome;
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

    Aditivo(Contrato contrato);
}

class Renovacao{
    int novoPrazo;
    float novoValor;
    std::chrono::year_month_day data;

    public:
    Renovacao(Contrato contrato, int novoPrazo, float novoValor);
};

