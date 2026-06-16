#include <iostream>
#include <vector>
#include <string>
#include <sstream>
#include <iomanip>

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