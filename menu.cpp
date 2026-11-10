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
        cin >> choice;

        if (choice == 1) {
            string filename;
            cout << "Enter program file name (e.g., program.txt): ";
            cin >> filename;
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
            string hex_val;
            while (file >> hex_val && addr < 255) {
                if (!hex_val.empty() && hex_val.back() == ';') {
                    hex_val.pop_back();
                }

                if (hex_val.length() == 4) {
                    string byte1_str = hex_val.substr(0, 2);
                    string byte2_str = hex_val.substr(2, 2);

                    unsigned int val1, val2;
                    stringstream ss1, ss2;
                    ss1 << hex << byte1_str;
                    ss1 >> val1;
                    ss2 << hex << byte2_str;
                    ss2 >> val2;

                    memory.set_celladdress(addr++, (unsigned char)val1);
                    memory.set_celladdress(addr++, (unsigned char)val2);
                } else if (hex_val.length() == 2) {
                    unsigned int val;
                    stringstream ss;
                    ss << hex << hex_val;
                    ss >> val;
                    memory.set_celladdress(addr++, (unsigned char)val);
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
            cout << "\n--- Registers Status ---" << endl;
            for (int i = 0; i < 16; i++) {
                cout << "R" << hex << uppercase << i << ": 0x"
                     << setw(2) << setfill('0') << (int)cpu.get_registers().get_register(i) << " ";
                if ((i + 1) % 4 == 0) cout << endl;
            }
            cout << dec;
            cout << "Program Counter (PC): " << cpu.get_pc() << endl;
            cout << "Halted Status: " << (cpu.is_halted() ? "True" : "False") << endl;

            cout << "\n--- Memory Status (Non-zero cells) ---" << endl;
            bool any_memory = false;
            for (int i = 0; i < 256; i++) {
                unsigned char val = memory.get_celladdress(i);
                if (val != 0) {
                    cout << "[" << hex << uppercase << setw(2) << setfill('0') << i << "]: 0x"
                         << setw(2) << setfill('0') << (int)val << "  ";
                    any_memory = true;
                }
            }
            if (!any_memory) cout << "Memory is empty.";
            cout << endl << dec;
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