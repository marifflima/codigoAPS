#pragma once
#include <string>
#include <vector>
#include "atributos.cpp"

class ClienteDAO{
    Cliente* dataBase[MAX_CLIENTES];
    int clientes_Count = 0;
    int proximoID =  1;

    public:
    ~ClienteDAO(){
        for(int i = 0; i<clientes_Count; i++){
            destruirPessoa(dataBase[i]->getPessoa());
            delete dataBase[i];
        }
    }

    Cliente* create(){
        return new Cliente();
    }

    Cliente* retrieve(int id){
        for(int i = 0; i <clientes_Count; i++){
            if(dataBase[i]->getIDCliente() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Cliente* cliente){
        if(cliente == nullptr) return false;

        if(cliente->getIDCliente() == UNSAVED_ID){
            if(clientes_Count >= MAX_CLIENTES) return false;
            cliente->setIDCliente(proximoID++);
            dataBase[clientes_Count++] = cliente;
            return true;
        }

        Cliente* clienteDB = retrieve(cliente->getIDCliente());
        if(clienteDB == nullptr) return false;
        if(clienteDB != cliente) *clienteDB = *cliente;
        return true;
    }

    bool remove(Cliente* cliente){
        if(cliente == nullptr) return false;

        for(int i = 0; i < clientes_Count; i++){
            if(dataBase[i]->getIDCliente() == cliente->getIDCliente()){
                Cliente* removido = dataBase[i];
                for(int j = i; j < clientes_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                clientes_Count--;
                destruirPessoa(removido->getPessoa());
                delete removido;
                return true;
            }
        }
        return false;
    }

    Cliente** list(int& count){
        count = clientes_Count;
        return dataBase;
    }

};

class ImovelDAO{
    Imovel* dataBase[MAX_IMOVEIS];
    int imoveis_Count = 0;
    int proximoID =  1;

    public:
    ~ImovelDAO(){
        for(int i = 0; i<imoveis_Count; i++){
            destruirEndereco(dataBase[i]->getEndereco());
            delete dataBase[i];
        }
    }

    Imovel* create(){
        return new Imovel();
    }

    Imovel* retrieve(int id){
        for(int i = 0; i <imoveis_Count; i++){
            if(dataBase[i]->getIDImovel() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Imovel* imovel){
        if(imovel == nullptr) return false;

        if(imovel->getIDImovel() == UNSAVED_ID){
            if(imoveis_Count >= MAX_IMOVEIS) return false;
            imovel->setIDImovel(proximoID++);
            dataBase[imoveis_Count++] = imovel;
            return true;
        }

        Imovel* imovelDB = retrieve(imovel->getIDImovel());
        if(imovelDB == nullptr) return false;
        if(imovelDB != imovel) *imovelDB = *imovel;
        return true;
    }

    bool remove(Imovel* imovel){
        if(imovel == nullptr) return false;

        for(int i = 0; i < imoveis_Count; i++){
            if(dataBase[i]->getIDImovel() == imovel->getIDImovel()){
                Imovel* removido = dataBase[i];
                for(int j = i; j < imoveis_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                imoveis_Count--;
                destruirEndereco(removido->getEndereco());
                delete removido;
                return true;
            }
        }
        return false;
    }

    Imovel** list(int& count){
        count = imoveis_Count;
        return dataBase;
    }

    std::vector<Imovel*> list(const std::string& tipo){
    std::vector<Imovel*> resultado;
    for(int i = 0; i < imoveis_Count; i++){
        if(dataBase[i]->getTipo() == tipo)
            resultado.push_back(dataBase[i]);
        }
    return resultado;
    }

};

class ContratoDAO{
    Contrato* dataBase[MAX_CONTRATOS];
    int contrato_Count = 0;
    int proximoID =  1;

    public:
    ~ContratoDAO(){
        for(int i = 0; i<contrato_Count; i++)
        delete dataBase[i];
    }

    Contrato* create(){
        return new Contrato();
    }

    Contrato* retrieve(int id){
        for(int i = 0; i <contrato_Count; i++){
            if(dataBase[i]->getIDContrato() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Contrato* contrato){
        if(contrato == nullptr) return false;

        if(contrato->getIDContrato() == UNSAVED_ID){
            if(contrato_Count >= MAX_CONTRATOS) return false;
            contrato->setIDContrato(proximoID++);
            dataBase[contrato_Count++] = contrato;
            return true;
        }

        Contrato* contratoDB = retrieve(contrato->getIDContrato());
        if(contratoDB == nullptr) return false;
        if(contratoDB != contrato) *contratoDB = *contrato;
        return true;
    }

    bool remove(Contrato* contrato){
        if(contrato == nullptr) return false;

        for(int i = 0; i < contrato_Count; i++){
            if(dataBase[i]->getIDContrato() == contrato->getIDContrato()){
                Contrato* removido = dataBase[i];
                for(int j = i; j < contrato_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                contrato_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Contrato** list(int& count){
        count = contrato_Count;
        return dataBase;
    }

    std::vector<Contrato*> list(Cliente* cliente){
    std::vector<Contrato*> resultado;
    for(int i = 0; i < contrato_Count; i++){
        if(dataBase[i]->getCliente() == cliente)
            resultado.push_back(dataBase[i]);
        }
    return resultado;
    }

};

class PendenciaDAO{
    Pendencia* dataBase[MAX_PENDENCIA];
    int pendencia_Count = 0;
    int proximoID =  1;

    public:
    ~PendenciaDAO(){
        for(int i = 0; i < pendencia_Count; i++)
        delete dataBase[i];
    }

    Pendencia* create(){
        return new Pendencia();
    }

    Pendencia* retrieve(int id){
        for(int i = 0; i < pendencia_Count; i++){
            if(dataBase[i]->getIDPendencia() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Pendencia* pendencia){
        if(pendencia == nullptr) return false;

        if(pendencia->getIDPendencia() == UNSAVED_ID){
            if(pendencia_Count >= MAX_PENDENCIA) return false;
            pendencia->setIDPendencia(proximoID++);
            dataBase[pendencia_Count++] = pendencia;
            return true;
        }

        Pendencia* pendenciaDB = retrieve(pendencia->getIDPendencia());
        if(pendenciaDB == nullptr) return false;
        if(pendenciaDB != pendencia) *pendenciaDB = *pendencia;
        return true;
    }

    bool remove(Pendencia* pendencia){
        if(pendencia == nullptr) return false;

        for(int i = 0; i < pendencia_Count; i++){
            if(dataBase[i]->getIDPendencia() == pendencia->getIDPendencia()){
                Pendencia* removido = dataBase[i];
                for(int j = i; j < pendencia_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                pendencia_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Pendencia** list(int& count){
        count = pendencia_Count;
        return dataBase;
    }

};

class RenovacaoDAO{
    Renovacao* dataBase[MAX_RENOVACAO];
    int renovacao_Count = 0;
    int proximoID =  1;

    public:
    ~RenovacaoDAO(){
        for(int i = 0; i<renovacao_Count; i++)
        delete dataBase[i];
    }

    Renovacao* create(){
        return new Renovacao();
    }

    Renovacao* retrieve(int id){
        for(int i = 0; i <renovacao_Count; i++){
            if(dataBase[i]->getIDRenovacao() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Renovacao* renovacao){
        if(renovacao == nullptr) return false;

        if(renovacao->getIDRenovacao() == UNSAVED_ID){
            if(renovacao_Count >= MAX_RENOVACAO) return false;
            renovacao->setIDRenovacao(proximoID++);
            dataBase[renovacao_Count++] = renovacao;
            return true;
        }

        Renovacao* renovacaoDB = retrieve(renovacao->getIDRenovacao());
        if(renovacaoDB == nullptr) return false;
        if(renovacaoDB != renovacao) *renovacaoDB = *renovacao;
        return true;
    }

    bool remove(Renovacao* renovacao){
        if(renovacao == nullptr) return false;

        for(int i = 0; i < renovacao_Count; i++){
            if(dataBase[i]->getIDRenovacao() == renovacao->getIDRenovacao()){
                Renovacao* removido = dataBase[i];
                for(int j = i; j < renovacao_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                renovacao_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Renovacao** list(int& count){
        count = renovacao_Count;
        return dataBase;
    }

};

class AditivoDAO{
    Aditivo* dataBase[MAX_ADITIVO];
    int aditivo_Count = 0;
    int proximoID =  1;

    public:
    ~AditivoDAO(){
        for(int i = 0; i < aditivo_Count; i++)
        delete dataBase[i];
    }

    Aditivo* create(){
        return new Aditivo();
    }

    Aditivo* retrieve(int id){
        for(int i = 0; i < aditivo_Count; i++){
            if(dataBase[i]->getIDAditivo() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Aditivo* aditivo){
        if(aditivo == nullptr) return false;

        if(aditivo->getIDAditivo() == UNSAVED_ID){
            if(aditivo_Count >= MAX_ADITIVO) return false;
            aditivo->setIDAditivo(proximoID++);
            dataBase[aditivo_Count++] = aditivo;
            return true;
        }

        Aditivo* aditivoDB = retrieve(aditivo->getIDAditivo());
        if(aditivoDB == nullptr) return false;
        if(aditivoDB != aditivo) *aditivoDB = *aditivo;
        return true;
    }

    bool remove(Aditivo* aditivo){
        if(aditivo == nullptr) return false;

        for(int i = 0; i < aditivo_Count; i++){
            if(dataBase[i]->getIDAditivo() == aditivo->getIDAditivo()){
                Aditivo* removido = dataBase[i];
                for(int j = i; j < aditivo_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                aditivo_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Aditivo** list(int& count){
        count = aditivo_Count;
        return dataBase;
    }

};

class VisitaDAO{
    Visita* dataBase[MAX_VISITA];
    int visita_Count = 0;
    int proximoID =  1;

    public:
    ~VisitaDAO(){
        for(int i = 0; i < visita_Count; i++)
        delete dataBase[i];
    }

    Visita* create(){
        return new Visita();
    }

    Visita* retrieve(int id){
        for(int i = 0; i < visita_Count; i++){
            if(dataBase[i]->getIDVisita() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Visita* visita){
        if(visita == nullptr) return false;

        if(visita->getIDVisita() == UNSAVED_ID){
            if(visita_Count >= MAX_VISITA) return false;
            visita->setIDVisita(proximoID++);
            dataBase[visita_Count++] = visita;
            return true;
        }

        Visita* visitaDB = retrieve(visita->getIDVisita());
        if(visitaDB == nullptr) return false;
        if(visitaDB != visita) *visitaDB = *visita;
        return true;
    }

    bool remove(Visita* visita){
        if(visita == nullptr) return false;

        for(int i = 0; i < visita_Count; i++){
            if(dataBase[i]->getIDVisita() == visita->getIDVisita()){
                Visita* removido = dataBase[i];
                for(int j = i; j < visita_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                visita_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Visita** list(int& count){
        count = visita_Count;
        return dataBase;
    }

};

class SolicitacaoDAO{
    Solicitacao* dataBase[MAX_SOLICITACAO];
    int solicitacao_Count = 0;
    int proximoID =  1;

    public:
    ~SolicitacaoDAO(){
        for(int i = 0; i<solicitacao_Count; i++)
        delete dataBase[i];
    }

    Solicitacao* create(){
        return new Solicitacao();
    }

    Solicitacao* retrieve(int id){
        for(int i = 0; i < solicitacao_Count; i++){
            if(dataBase[i]->getIDSolicitacao() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Solicitacao* solicitacao){
        if(solicitacao == nullptr) return false;

        if(solicitacao->getIDSolicitacao() == UNSAVED_ID){
            if(solicitacao_Count >= MAX_SOLICITACAO) return false;
            solicitacao->setIDSolicitacao(proximoID++);
            dataBase[solicitacao_Count++] = solicitacao;
            return true;
        }

        Solicitacao* solicitacaoDB = retrieve(solicitacao->getIDSolicitacao());
        if(solicitacaoDB == nullptr) return false;
        if(solicitacaoDB != solicitacao) *solicitacaoDB = *solicitacao;
        return true;
    }

    bool remove(Solicitacao* solicitacao){
        if(solicitacao == nullptr) return false;

        for(int i = 0; i < solicitacao_Count; i++){
            if(dataBase[i]->getIDSolicitacao() == solicitacao->getIDSolicitacao()){
                Solicitacao* removido = dataBase[i];
                for(int j = i; j < solicitacao_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                solicitacao_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Solicitacao** list(int& count){
        count = solicitacao_Count;
        return dataBase;
    }

};


class DocumentoDAO{
    Documento* dataBase[MAX_DOCUMENTO];
    int documento_Count = 0;
    int proximoID =  1;

    public:
    ~DocumentoDAO(){
        for(int i = 0; i<documento_Count; i++)
        delete dataBase[i];
    }

    Documento* create(){
        return new Documento();
    }

    Documento* retrieve(int id){
        for(int i = 0; i <documento_Count; i++){
            if(dataBase[i]->getIDDocumento() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Documento* documento){
        if(documento == nullptr) return false;

        if(documento->getIDDocumento() == UNSAVED_ID){
            if(documento_Count >= MAX_DOCUMENTO) return false;
            documento->setIDDocumento(proximoID++);
            dataBase[documento_Count++] = documento;
            return true;
        }

        Documento* documentoDB = retrieve(documento->getIDDocumento());
        if(documentoDB == nullptr) return false;
        if(documentoDB != documento) *documentoDB = *documento;
        return true;
    }

    bool remove(Documento* documento){
        if(documento == nullptr) return false;

        for(int i = 0; i < documento_Count; i++){
            if(dataBase[i]->getIDDocumento() == documento->getIDDocumento()){
                Documento* removido = dataBase[i];
                for(int j = i; j < documento_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                documento_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Documento** list(int& count){
        count = documento_Count;
        return dataBase;
    }

};

class DivulgacaoDAO{
    Divulgacao* dataBase[MAX_DIVULGACAO];
    int divulgacao_Count = 0;
    int proximoID =  1;

    public:
    ~DivulgacaoDAO(){
        for(int i = 0; i<divulgacao_Count; i++)
        delete dataBase[i];
    }

    Divulgacao* create(){
        return new Divulgacao();
    }

    Divulgacao* retrieve(int id){
        for(int i = 0; i < divulgacao_Count; i++){
            if(dataBase[i]->getIDDivulgacao() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Divulgacao* divulgacao){
        if(divulgacao == nullptr) return false;

        if(divulgacao->getIDDivulgacao() == UNSAVED_ID){
            if(divulgacao_Count >= MAX_DIVULGACAO) return false;
            divulgacao->setIDDivulgacao(proximoID++);
            dataBase[divulgacao_Count++] = divulgacao;
            return true;
        }

        Divulgacao* divulgacaoDB = retrieve(divulgacao->getIDDivulgacao());
        if(divulgacaoDB == nullptr) return false;
        if(divulgacaoDB != divulgacao) *divulgacaoDB = *divulgacao;
        return true;
    }

    bool remove(Divulgacao* divulgacao){
        if(divulgacao == nullptr) return false;

        for(int i = 0; i < divulgacao_Count; i++){
            if(dataBase[i]->getIDDivulgacao() == divulgacao->getIDDivulgacao()){
                Divulgacao* removido = dataBase[i];
                for(int j = i; j < divulgacao_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                divulgacao_Count--;
                delete removido;
                return true;
            }
        }
        return false;
    }

    Divulgacao** list(int& count){
        count = divulgacao_Count;
        return dataBase;
    }
};

class GerenteDAO{
    Gerente* dataBase[MAX_GERENTES];
    int gerentes_Count = 0;
    int proximoID = 1;

    public:
    ~GerenteDAO(){
        for(int i = 0; i < gerentes_Count; i++){
            destruirEndereco(dataBase[i]->getEndereco());
            delete dataBase[i];
        }
    }

    Gerente* create(){
        return new Gerente();
    }

    Gerente* retrieve(int id){
        for(int i = 0; i < gerentes_Count; i++){
            if(dataBase[i]->getIDGerente() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Gerente* gerente){
        if(gerente == nullptr) return false;

        if(gerente->getIDGerente() == UNSAVED_ID){
            if(gerentes_Count >= MAX_GERENTES) return false;
            gerente->setIDGerente(proximoID++);
            dataBase[gerentes_Count++] = gerente;
            return true;
        }

        Gerente* gerenteDB = retrieve(gerente->getIDGerente());
        if(gerenteDB == nullptr) return false;
        if(gerenteDB != gerente) *gerenteDB = *gerente;
        return true;
    }

    bool remove(Gerente* gerente){
        if(gerente == nullptr) return false;

        for(int i = 0; i < gerentes_Count; i++){
            if(dataBase[i]->getIDGerente() == gerente->getIDGerente()){
                Gerente* removido = dataBase[i];
                for(int j = i; j < gerentes_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                gerentes_Count--;
                destruirEndereco(removido->getEndereco());
                delete removido;
                return true;
            }
        }
        return false;
    }

    Gerente** list(int& count){
        count = gerentes_Count;
        return dataBase;
    }
};

class CoordenadorLocacaoDAO{
    CoordenadorLocacao* dataBase[MAX_COORDENADORES_LOCACAO];
    int coordenadores_Count = 0;
    int proximoID = 1;

    public:
    ~CoordenadorLocacaoDAO(){
        for(int i = 0; i < coordenadores_Count; i++){
            destruirEndereco(dataBase[i]->getEndereco());
            delete dataBase[i];
        }
    }

    CoordenadorLocacao* create(){
        return new CoordenadorLocacao();
    }

    CoordenadorLocacao* retrieve(int id){
        for(int i = 0; i < coordenadores_Count; i++){
            if(dataBase[i]->getIDCoordenadorLocacao() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(CoordenadorLocacao* coord){
        if(coord == nullptr) return false;

        if(coord->getIDCoordenadorLocacao() == UNSAVED_ID){
            if(coordenadores_Count >= MAX_COORDENADORES_LOCACAO) return false;
            coord->setIDCoordenadorLocacao(proximoID++);
            dataBase[coordenadores_Count++] = coord;
            return true;
        }

        CoordenadorLocacao* coordDB = retrieve(coord->getIDCoordenadorLocacao());
        if(coordDB == nullptr) return false;
        if(coordDB != coord) *coordDB = *coord;
        return true;
    }

    bool remove(CoordenadorLocacao* coord){
        if(coord == nullptr) return false;

        for(int i = 0; i < coordenadores_Count; i++){
            if(dataBase[i]->getIDCoordenadorLocacao() == coord->getIDCoordenadorLocacao()){
                CoordenadorLocacao* removido = dataBase[i];
                for(int j = i; j < coordenadores_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                coordenadores_Count--;
                destruirEndereco(removido->getEndereco());
                delete removido;
                return true;
            }
        }
        return false;
    }

    CoordenadorLocacao** list(int& count){
        count = coordenadores_Count;
        return dataBase;
    }
};

class CorretorImoveisDAO{
    CorretorImoveis* dataBase[MAX_CORRETORES_IMOVEIS];
    int corretores_Count = 0;
    int proximoID = 1;

    public:
    ~CorretorImoveisDAO(){
        for(int i = 0; i < corretores_Count; i++){
            destruirEndereco(dataBase[i]->getEndereco());
            delete dataBase[i];
        }
    }

    CorretorImoveis* create(){
        return new CorretorImoveis();
    }

    CorretorImoveis* retrieve(int id){
        for(int i = 0; i < corretores_Count; i++){
            if(dataBase[i]->getIDCorretorImoveis() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(CorretorImoveis* corretor){
        if(corretor == nullptr) return false;

        if(corretor->getIDCorretorImoveis() == UNSAVED_ID){
            if(corretores_Count >= MAX_CORRETORES_IMOVEIS) return false;
            corretor->setIDCorretorImoveis(proximoID++);
            dataBase[corretores_Count++] = corretor;
            return true;
        }

        CorretorImoveis* corretorDB = retrieve(corretor->getIDCorretorImoveis());
        if(corretorDB == nullptr) return false;
        if(corretorDB != corretor) *corretorDB = *corretor;
        return true;
    }

    bool remove(CorretorImoveis* corretor){
        if(corretor == nullptr) return false;

        for(int i = 0; i < corretores_Count; i++){
            if(dataBase[i]->getIDCorretorImoveis() == corretor->getIDCorretorImoveis()){
                CorretorImoveis* removido = dataBase[i];
                for(int j = i; j < corretores_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                corretores_Count--;
                destruirEndereco(removido->getEndereco());
                delete removido;
                return true;
            }
        }
        return false;
    }

    CorretorImoveis** list(int& count){
        count = corretores_Count;
        return dataBase;
    }
};

class ProprietarioDAO{
    Proprietario* dataBase[MAX_PROPRIETARIOS];
    int proprietarios_Count = 0;
    int proximoID = 1;

    public:
    ~ProprietarioDAO(){
        for(int i = 0; i < proprietarios_Count; i++){
            destruirPessoa(dataBase[i]->getPessoa());
            delete dataBase[i];
        }
    }

    Proprietario* create(){
        return new Proprietario();
    }

    Proprietario* retrieve(int id){
        for(int i = 0; i < proprietarios_Count; i++){
            if(dataBase[i]->getIDProprietario() == id)
                return dataBase[i];
        }
        return nullptr;
    }

    bool update(Proprietario* proprietario){
        if(proprietario == nullptr) return false;

        if(proprietario->getIDProprietario() == UNSAVED_ID){
            if(proprietarios_Count >= MAX_PROPRIETARIOS) return false;
            proprietario->setIDProprietario(proximoID++);
            dataBase[proprietarios_Count++] = proprietario;
            return true;
        }

        Proprietario* proprietarioDB = retrieve(proprietario->getIDProprietario());
        if(proprietarioDB == nullptr) return false;
        if(proprietarioDB != proprietario) *proprietarioDB = *proprietario;
        return true;
    }

    bool remove(Proprietario* proprietario){
        if(proprietario == nullptr) return false;

        for(int i = 0; i < proprietarios_Count; i++){
            if(dataBase[i]->getIDProprietario() == proprietario->getIDProprietario()){
                Proprietario* removido = dataBase[i];
                for(int j = i; j < proprietarios_Count - 1; j++)
                    dataBase[j] = dataBase[j + 1];
                proprietarios_Count--;
                destruirPessoa(removido->getPessoa());
                delete removido;
                return true;
            }
        }
        return false;
    }

    Proprietario** list(int& count){
        count = proprietarios_Count;
        return dataBase;
    }
};