#include <iostream>
#include <cstdint>
#include <vector>
#include <memory>
struct ProcesserEilement;
struct MicroProcesserElement;
struct Memroy;
struct ComputerSystem;

struct ProcesserEilement {
	typedef std::int16_t Word;
	Word No = 0;//number of processer element, for example, 0 for ALU, 1 for control unit, 2 for register file, 3 for memory management unit, 4 for input/output controller, etc.
	Word ATX;
	Word BTX;//pointer of address include.
	Word CTX;//pointer of stack include.
	//void (*Instruction)(ProcesserEilement& PE,Memory& Commands) = nullptr;
	enum { Load, Store, Init, Add = 0x10, Sub, Mul, Div, Mod, And = 0x20, Or, Xor, Nand, Nor, Not, equal, eq = 0x30, neq, gt, lt, same, AX = 0x40, BX, CX };//label use for jamp by microproseser element, 
	auto Instruction = [&](ComputerSystem& CS)->void {

		for (std::size_t i = 0; i < CS.MPE.SeqMemory.size(); ++i) {
			//	std::cout << CS.MPE.SeqMemory[i] << std::endl;
			switch (CS.MPE.SeqMemory[i]) {

			case Init:
			{
				CS.PE[this->No].ATX = 0;
				CS.PE[this->No].BTX = 0;
				CS.PE[this->No].CTX = 0;
				break;
			}
			case Load:
			{
				auto Address = CS.MPE.SeqMemory[++i];
				auto Value = CS.MEM.MainMemory[Address];
				CS.PE[this->No].CTX = Value;
				break;
			}
			case Store:
			{
				auto Address = CS.MPE.SeqMemory[++i];
				CS.PE[this->No].CTX = CS.MEM.MainMemory[Address];
				CS.MEM.MainMemory[Address] = CS.PE[this->No].CTX;
				break;
			}
			case Add:
			{
				//auto Address = CS.MPE.SeqMemory[++i];
				//auto Value = CS.MEM.MainMemory[Address];
				CS.PE[this->No].CTX = CS.PE[this->No].ATX + CS.PE[this->No].BTX;
				break;
			}
			case Sub:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX - CS.PE[this->No].BTX;
				break;
			}
			case Mul:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX * CS.PE[this->No].BTX;
				break;
			}
			case Div:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX / CS.PE[this->No].BTX;
				break;
			}
			case Mod:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX % CS.PE[this->No].BTX;
				break;
			}
			case And:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX & CS.PE[this->No].BTX;
				break;
			}
			case Or:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX | CS.PE[this->No].BTX;
				break;
			}
			case Xor:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].ATX ^ CS.PE[this->No].BTX;
				break;
			}
			case Nand:
			{
				CS.PE[this->No].CTX = ~(CS.PE[this->No].ATX & CS.PE[this->No].BTX);
				break;
			}
			case Nor:
			{
				CS.PE[this->No].CTX = ~(CS.PE[this->No].ATX | CS.PE[this->No].BTX);
				break;
			}
			case Not:
			{
				CS.PE[this->No].CTX = ~CS.PE[this->No].ATX;
				break;
			}
			case equal:
			{
				CS.PE[this->No].CTX = ~(CS.PE[this->No].ATX ^ CS.PE[this->No].BTX);
				break;
			}
			case eq:
			{
				CS.PE[this->No].CTX = (CS.PE[this->No].ATX == CS.PE[this->No].BTX) ? 1 : 0;
				break;
			}
			case neq:
			{
				CS.PE[this->No].CTX = (CS.PE[this->No].ATX != CS.PE[this->No].BTX) ? 1 : 0;
				break;
			}
			case gt:
			{
				CS.PE[this->No].CTX = (CS.PE[this->No].ATX > CS.PE[this->No].BTX) ? 1 : 0;
				break;
			}
			case lt:
			{
				CS.PE[this->No].CTX = (CS.PE[this->No].ATX < CS.PE[this->No].BTX) ? 1 : 0;
				break;
			}
			case same:
			{
				CS.PE[this->No].CTX = (CS.PE[this->No].ATX == CS.PE[this->No].BTX) ? 1 : 0;
				break;
			}

			case AX:
			{
				CS.PE[this->No].ATX = CS.PE[this->No].CTX;
				break;
			}
			case BX:
			{
				CS.PE[this->No].BTX = CS.PE[this->No].CTX;
				break;
			}
			case CX:
			{
				CS.PE[this->No].CTX = CS.PE[this->No].CTX;
				break;
			}

			default:
				break;
		}
		return;
	}

		
};



#define interface struct


struct MicroProcesserElement {//like a riskc-v soft peu. 
	typedef std::int16_t Word;
	std::vector<Word> SeqMemory;
	std::intmax_t PC = 0;

	enum {Jamp, Label,Forward,Back,Do,Value,Address,Send,Get,Read,Write,it,that,};

	template<typename T=Word>
	interface IReadeableT
	{
		virtual T Read() = NULL;
	};

	template<typename T = Word>
	interface IWriteableT
	{
		virtual void Write(const T&) = NULL;
	};

	interface IInterfaceBus:public IReadeableT<Word>,IWriteableT<Word>{};

	typedef std::shared_ptr<IInterfaceBus> IInterfaceBusPtr;
	std::vector<IInterfaceBusPtr> InterfaceBus;
	auto Execute = [&](ComputerSystem& CS)->void {
		for (std::size_t i = 0; i < SeqMemory.size(); ++i) {
			switch (SeqMemory[i]) {
			case Jamp:
			{
				auto LabelNo = SeqMemory[++i];
				for (std::size_t j = 0; j < SeqMemory.size(); ++j) {
					if (SeqMemory[j] == Label && SeqMemory[j + 1] == LabelNo) {
						i = j;
						break;
					}
				}
				break;
			}
			case Do://this is buged?? who fix it.
			{
				auto Value = SeqMemory[++i];
				auto That = SeqMemory[++i];
				for (std::size_t j = 0; j < Value; ++j) {
					CS.PE[That].Instruction(CS);
				}
				break;
			}
			case Send:
			{
				auto InterfaceNo = SeqMemory[++i];
				auto Value = SeqMemory[++i];
				InterfaceBus[InterfaceNo]->Write(Value);
				break;
			}
			case Get:
			{
				auto InterfaceNo = SeqMemory[++i];
				auto Value = InterfaceBus[InterfaceNo]->Read();
				CS.PE[0].CTX = Value;//default send to ALU
				break;
			}
			default:
				break;
			}
		}
		return;
		};



struct Memory{
	typedef std::int16_t Word;
	std::vector<Word> MainMemory;
};

struct ComputerSystem {
	std::vector< ProcesserEilement> PE;
	MicroProcesserElement MPE;
	Memory MEM;
};

