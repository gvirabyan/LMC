#include <iostream>
#include <vector>

class CPU;
class Memory;

class Instruction {
public:
    virtual void Execute(CPU* cpu) = 0;
    virtual ~Instruction() = default;
};

class Memory {
private:
    std::vector<int> data;
    std::vector<Instruction*> instructions;
public:
    Memory(int size) : data(size, 0), instructions(size, nullptr) {}
    ~Memory() {
		for(auto el : instructions) delete el; 
	}

    int ReadData(int addr) const {
		return (addr >= 0 && addr < data.size()) ? data[addr] : 0; 
	}
    void WriteData(int addr, int val) {
		if(addr >= 0 && addr < data.size()) data[addr] = val; 
	}
    Instruction* ReadInstruction(int addr) const {
		return (addr >= 0 && addr < instructions.size()) ? instructions[addr] : nullptr; 
	}

    std::vector<Instruction*>& GetInstructions() {
		return instructions; 
	}
};

class CPU {
public:
    int pc = 0;
    int ac = 0;
    bool Halted = false;
private:
    Memory* memory;
public:
    CPU(Memory* mem) : memory(mem) {}

    Memory* GetMemory() const {
        return memory;
    }
    void SetHalted() { Halted = true; }

    void Run() {
        while(!Halted) {
            Instruction* instr = memory->ReadInstruction(pc);
            if(!instr) return;
            instr->Execute(this);
            pc++;
        }
    }
};

class LDA : public Instruction {
private:
    int operand;
public:
    LDA(int op) : operand(op) {}
    void Execute(CPU* cpu) override {
        cpu->ac = cpu->GetMemory()->ReadData(operand);
        std::cout << "Executed LDA\n";
    }
};

class SUB : public Instruction {
private:
    int operand;
public:
    SUB(int op) : operand(op) {}
    void Execute(CPU* cpu) override {
        cpu->ac -= cpu->GetMemory()->ReadData(operand);
        std::cout << "Executed SUB\n";
    }
};

class STA : public Instruction {
private:
    int operand;
public:
    STA(int op) : operand(op) {}
    void Execute(CPU* cpu) override {
        cpu->GetMemory()->WriteData(operand, cpu->ac);
        std::cout << "Executed STA\n";
    }
};

class BRZ : public Instruction {
private:
    int operand;
public:
    BRZ(int op) : operand(op) {}
    void Execute(CPU* cpu) override {
        if(cpu->ac == 0) cpu->pc = operand - 1;
        std::cout << "Executed BRZ\n";
    }
};

class BRA : public Instruction {
private:
    int operand;
public:
    BRA(int op) : operand(op) {}
    void Execute(CPU* cpu) override {
        cpu->pc = operand - 1;
        std::cout << "Executed BRA\n";
    }
};

class HLT : public Instruction {
public:
    void Execute(CPU* cpu) override {
        cpu->SetHalted();
        std::cout << "Executed HLT\n";
    }
};

int main() {
    Memory myMemory(256);
    myMemory.WriteData(80, 5000);
    myMemory.WriteData(10, 10);

    auto& instr = myMemory.GetInstructions();
    instr[0] = new LDA(80);
    instr[1] = new SUB(10);
    instr[2] = new STA(80);
    instr[3] = new BRZ(5);
    instr[4] = new BRA(0);
    instr[5] = new HLT();

    CPU myCPU(&myMemory);
    myCPU.Run();

    return 0;
}
