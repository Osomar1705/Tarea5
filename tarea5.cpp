#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>
#include <map>

using namespace std;

string calcularHashSimple(const string& input) {
    unsigned long hash = 5381;
    for (char c : input) {
        hash = ((hash << 5) + hash) + c; 
    }
    stringstream ss;
    ss << hex << setfill('0') << setw(16) << hash;
    return ss.str();
}

class Voto {
public:
    string idVotante;
    string opcionElegida;

    Voto(string id, string opcion) : idVotante(id), opcionElegida(opcion) {}

    string toString() const {
        return idVotante + ":" + opcionElegida;
    }
};

class Block {
public:
    int index;
    string previous_hash;
    vector<Voto> votos;
    int nonce;
    string current_hash;

    Block(int idx, string prev_hash, vector<Voto> vts)
        : index(idx), previous_hash(prev_hash), votos(vts), nonce(0) {
        current_hash = generarHash();
    }

    string generarHash() const {
        stringstream ss;
        ss << index << previous_hash << nonce;
        for (const auto& v : votos) {
            ss << v.toString();
        }
        return calcularHashSimple(ss.str());
    }

    void mineBlock(int dificultad) {
        string target(dificultad, '0'); 
        
        while (current_hash.substr(0, dificultad) != target) {
            nonce++;
            current_hash = generarHash();
        }
        cout << "Bloque minado! Hash: " << current_hash << " | Nonce: " << nonce << "\n";
    }
};

class Blockchain {
private:
    vector<Block> chain;

    Blockchain() {
        vector<Voto> votosGenesis = { Voto("000", "Inicio del Sistema") };
        Block genesisBlock(0, "0", votosGenesis);
        chain.push_back(genesisBlock);
    }

public:
    Blockchain(const Blockchain&) = delete;
    Blockchain& operator=(const Blockchain&) = delete;

    static Blockchain& getInstance() {
        static Blockchain instance;
        return instance;
    }

    void addBlock(Block newBlock) {
        newBlock.previous_hash = chain.back().current_hash;
        chain.push_back(newBlock);
    }

    Block getLastBlock() const {
        return chain.back();
    }

    bool isChainValid() const {
        for (size_t i = 1; i < chain.size(); i++) {
            const Block& currentBlock = chain[i];
            const Block& previousBlock = chain[i - 1];

            if (currentBlock.current_hash != currentBlock.generarHash()) {
                cout << "Error: Datos alterados en el bloque " << currentBlock.index << "\n";
                return false;
            }

            if (currentBlock.previous_hash != previousBlock.current_hash) {
                cout << "Error: Enlace roto entre bloques " << previousBlock.index << " y " << currentBlock.index << "\n";
                return false;
            }
        }
        return true;
    }
};

class MesaElectoralObserver {
public:
    virtual void update(Block nuevoBloque) = 0;
};

class MesaElectoral : public MesaElectoralObserver {
public:
    string nombre;
    vector<Block> cadena;

    MesaElectoral(string nom) : nombre(nom) {
        vector<Voto> votosGenesis = { Voto("000", "Inicio del Sistema") };
        Block genesisBlock(0, "0", votosGenesis);
        cadena.push_back(genesisBlock);
    }

    string ultimoHash() const {
        return cadena.back().current_hash;
    }

    Block crearYMinarBloque(vector<Voto> votos, int dificultad) {
        Block nuevo(cadena.size(), ultimoHash(), votos);
        cout << nombre << " esta minando un nuevo bloque...\n";
        nuevo.mineBlock(dificultad);
        return nuevo;
    }

    void update(Block nuevoBloque) override {
        if (nuevoBloque.current_hash != nuevoBloque.generarHash()) {
            cout << nombre << ": bloque rechazado (hash invalido)\n";
            return;
        }
        if (nuevoBloque.previous_hash != cadena.back().current_hash) {
            cout << nombre << ": bloque rechazado (no enlaza con mi cadena)\n";
            return;
        }
        cadena.push_back(nuevoBloque);
        cout << nombre << ": bloque " << nuevoBloque.index << " verificado y agregado. Bloques en mi copia: " << cadena.size() << "\n";
    }

    void mostrarConteo() const {
        map<string, int> conteo;
        for (size_t i = 1; i < cadena.size(); i++) {
            for (const Voto& v : cadena[i].votos) {
                conteo[v.opcionElegida]++;
            }
        }
        cout << nombre << " -> bloques: " << cadena.size();
        for (const auto& par : conteo) {
            cout << " | " << par.first << ": " << par.second;
        }
        cout << "\n";
    }
};

class CentroElectoralSubject {
private:
    vector<MesaElectoralObserver*> mesas;

public:
    void attach(MesaElectoralObserver* mesa) {
        mesas.push_back(mesa);
    }

    void notificarNuevoBloque(Block b) {
        cout << "\n[Red Electoral] Difundiendo el bloque " << b.index << " a todas las mesas...\n";
        for (MesaElectoralObserver* mesa : mesas) {
            mesa->update(b);
        }
    }
};

int main() {
    cout << "=== Simulacion de Red de Votacion Segura (Blockchain + Observer) ===\n\n";

    MesaElectoral mesaNorte("Mesa Norte");
    MesaElectoral mesaCentro("Mesa Centro");
    MesaElectoral mesaSur("Mesa Sur");

    CentroElectoralSubject redElectoral;
    redElectoral.attach(&mesaNorte);
    redElectoral.attach(&mesaCentro);
    redElectoral.attach(&mesaSur);

    int dificultad = 3;

    cout << "--- Ronda 1: Mesa Norte recibe votos y sella el bloque ---\n";
    vector<Voto> ronda1 = {
        Voto("V-001", "Candidato A"),
        Voto("V-002", "Candidato B"),
        Voto("V-003", "Candidato A")
    };
    Block bloque1 = mesaNorte.crearYMinarBloque(ronda1, dificultad);
    redElectoral.notificarNuevoBloque(bloque1);

    cout << "\n--- Ronda 2: Mesa Sur recibe votos y sella el bloque ---\n";
    vector<Voto> ronda2 = {
        Voto("V-004", "Candidato B"),
        Voto("V-005", "Candidato A")
    };
    Block bloque2 = mesaSur.crearYMinarBloque(ronda2, dificultad);
    redElectoral.notificarNuevoBloque(bloque2);

    cout << "\n=== Conteo final en cada mesa (todas deben coincidir) ===\n";
    mesaNorte.mostrarConteo();
    mesaCentro.mostrarConteo();
    mesaSur.mostrarConteo();

    return 0;
}