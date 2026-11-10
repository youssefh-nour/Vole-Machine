#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>

#include "Memory.h"
#include "Registers.h"
#include "ALU.h"
#include "instruction.h"
#include "CPU.h"
#include "voleMachine.h"

using namespace std;

int main() {
    Memory memory;
    CPU cpu;

    memory.clear();
    cpu.get_registers().clear();

    int choice;
    while (true) {
        cout << "\n===============================" << endl;
        cout << "       Vole Machine Menu       " << endl;
        cout << "===============================" << endl;
        cout << "1. Load program from file" << endl;
        cout << "2. Run program (Full execution)" << endl;
        cout << "3. Step-by-step execution" << endl;
        cout << "4. Display machine status (Registers & Memory)" << endl;
        cout << "5. Reset machine" << endl;
        cout << "6. Exit" << endl;
        cout << "Enter your choice: ";
        string line;
        getline(cin >> ws, line);
        try {
            choice = stoi(line);
        } catch (...) {
            choice = -1;
        }

        if (choice == 1) {
            string filename;
            cout << "Enter program file name (e.g., program.txt): ";
            getline(cin >> ws, filename);
            ifstream file(filename);
            if (!file.is_open()) {
                cout << "Error: Could not open file!" << endl;
                continue;
            }
            memory.clear();
            cpu.get_registers().clear();
            cpu.set_pc(0);
            cpu.set_halted(false);

            int addr = 0;
            string fileline;
            while (getline(file, fileline) && addr < 254) {
                // remove Windows \r if present
                if (!fileline.empty() && fileline.back() == '\r') {
                    fileline.pop_back();
                }
                // skip empty lines or whole-line comments
                if (fileline.empty() || fileline[0] == ';') {
                    continue;
                }
                // extract the first token (instruction) on the line
                string token = fileline.substr(0, fileline.find(' '));
                if (token.length() == 4) {
                    bool valid = true;
                    for (char c : token) {
                        if (!isxdigit(c)) {
                            valid = false;
                            break;
                        }
                    }
                    if (!valid) continue;

                    unsigned int val1 = stoul(token.substr(0, 2), nullptr, 16);
                    unsigned int val2 = stoul(token.substr(2, 2), nullptr, 16);
                    memory.set_celladdress(addr++, (unsigned char)val1);
                    memory.set_celladdress(addr++, (unsigned char)val2);
                }
            }
            file.close();
            cout << "Program loaded successfully into memory." << endl;
        }
        else if (choice == 2) {
            cpu.set_halted(false);
            while (!cpu.is_halted()) {
                Instruction* instr = cpu.decode(memory);
                if (instr == nullptr) {
                    cpu.set_halted(true);
                    delete instr;
                    break;
                }
                cpu.execute(instr, memory);
                delete instr;
            }
            cout << "Program execution completed or halted." << endl;
        }
        else if (choice == 3) {
            if (cpu.is_halted()) {
                cout << "CPU is already halted." << endl;
            } else {
                Instruction* instr = cpu.decode(memory);
                if (instr == nullptr) {
                    cout << "Halted or invalid instruction encountered." << endl;
                    cpu.set_halted(true);
                } else {
                    cpu.execute(instr, memory);
                    delete instr;
                    cout << "Step executed successfully. Current Program Counter (PC): " << cpu.get_pc() << endl;
                }
            }
        }
        else if (choice == 4) {
            // --- Registers ---
            cout << "\n--- Registers ---" << endl;
            for (int i = 0; i < 16; i++) {
                cout << "R" << hex << uppercase << i << ":"
                     << setw(2) << setfill('0') << (int)cpu.get_registers().get_register(i) << "  ";
                if ((i + 1) % 4 == 0) cout << endl;
            }
            cout << dec;
            cout << "PC: " << hex << uppercase << setw(2) << setfill('0') << cpu.get_pc() << dec << endl;
            cout << "Halted: " << (cpu.is_halted() ? "Yes" : "No") << endl;

            // --- Memory Matrix 16x16 ---
            cout << "\n--- Memory (16x16) ---" << endl;
            cout << "     ";
            for (int col = 0; col < 16; col++) {
                cout << " " << hex << uppercase << col << " ";
            }
            cout << endl;
            for (int row = 0; row < 16; row++) {
                cout << hex << uppercase << setw(2) << setfill('0') << (row * 16) << ":  ";
                for (int col = 0; col < 16; col++) {
                    unsigned char val = memory.get_celladdress(row * 16 + col);
                    cout << setw(2) << setfill('0') << (int)val << " ";
                }
                cout << endl;
            }
            cout << dec;
        }
        else if (choice == 5) {
            memory.clear();
            cpu.get_registers().clear();
            cpu.set_pc(0);
            cpu.set_halted(false);
            cout << "Machine has been reset successfully." << endl;
        }
        else if (choice == 6) {
            cout << "Exiting program. Goodbye!" << endl;
            break;
        }
        else {
            cout << "Invalid choice! Please select a valid option from 1 to 6." << endl;
        }
    }
    return 0;
}