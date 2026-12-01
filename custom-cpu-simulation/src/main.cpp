#include <fstream>
#include <vector>
#include <iostream>
#include <bitset>
#include <sstream>
#include <iomanip>
#include <regex>
#include <cstdlib>

// normal registers
#define XNA 0
#define XNB 1
#define XNC 2
#define XND 3
#define XNE 4
#define XNF 5
#define XNG 6
#define XNH 7

// extra registers
#define XXA 8
#define XXB 9
#define XXC 10
#define XXD 11
#define XXE 12
#define XXF 13
#define XXG 14
#define XXH 15

// address registers
#define XAA 16
#define XAB 17
#define XAC 18
#define XAD 19
#define XAE 20
#define XAF 21
#define XAG 22
#define XAH 23

// special registers
#define XER 24 // error register
#define XRR 25 // return register

#define XSP 26 // stack pointer
#define XBP 27 // base pointer

// A and B registers are used for logic and arithmetic operations
#define XOA 28
#define XOB 29
// C and D are additional temporary registers you can use when performing
// operations
#define XOC 30
#define XOD 31

std::vector<unsigned int> ram(16777216);
unsigned int registers[32];
unsigned int programCounter;
bool preventPCINCR;
std::string std_out;

unsigned int rotl(unsigned int x, unsigned int n)
{
  return (x << n) | (x >> (32 - n));
}

unsigned int rotr(unsigned int x, unsigned int n)
{
  return (x >> n) | (x << (32 - n));
}

void handleInput(unsigned int addr, unsigned int &value)
{
  // TODO: Implement actual input xD
  value = 0;
  // std::cout << "Fetching input data from address [" << addr << "] (Value: ["
  //           << value << "])" << std::endl;
}

void handleOutput(unsigned int addr, unsigned int value)
{
  // TODO: Implement actual input xD
  // std::cout << "Pushing data (Value: [" << value << "]) to output at address
  // ["
  //           << addr << "]" << std::endl;

  if (addr == 0)
  {
    std_out += char(value);
  }
}

std::string toHexString(int value, int width = 4)
{
  std::ostringstream oss;
  oss << std::hex << std::uppercase;

  if (width > 0)
  {
    oss << std::setw(width) << std::setfill('0');
  }

  oss << value;
  return oss.str();
}

std::string toBinaryString(unsigned short us, unsigned int ui)
{
  std::bitset<16> us_bits(us);
  std::bitset<32> ui_bits(ui);
  return us_bits.to_string() + " " + ui_bits.to_string();
}

std::string fileToBinary(const std::string &filename)
{
  std::ifstream file(filename, std::ios::binary);
  if (!file)
  {
    throw std::runtime_error("Cannot open file: " + filename);
  }

  std::ostringstream binaryStream;
  char byte;
  int byteCount = 0;

  while (file.get(byte))
  {
    binaryStream << std::bitset<8>(static_cast<unsigned char>(byte));
    byteCount++;

    // Insert a space every 6 bytes (48 bits)
    if (byteCount % 6 == 0)
    {
      binaryStream << " ";
    }
  }

  return binaryStream.str();
}
// 000000 NOP
void nop(int regA, int regB, unsigned int immediate) { return; }

// MOV: (move values)
// 000001 MOV <to reg> <from immediate>
void mov_to_reg_from_immediate(int regA, int regB, unsigned int immediate)
{
  registers[regA] = immediate;
}

// 000010 MOV <to reg> <from reg>
void mov_to_reg_from_reg(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[regB];
}

// 000011 MOV [<to reg pointer + offset>] <from reg>
void mov_to_regptr_from_reg(int regA, int regB, unsigned int immediate)
{
  unsigned int msb = (immediate & 2147483648) >> 31;
  unsigned int offset = immediate & 214783647;

  if (msb)
  {
    ram[registers[regA] - offset] = registers[regB];
  }
  else
  {
    ram[registers[regA] + offset] = registers[regB];
  }
}

// 000100 MOV [<to immediate pointer>] <from reg>
void mov_to_iptr_from_reg(int regA, int regB, unsigned int immediate)
{
  ram[immediate] = registers[regB];
}

// 000101 MOV <to reg> [<from reg pointer + offset>]
void mov_to_reg_from_regptr(int regA, int regB, unsigned int immediate)
{
  unsigned int msb = (immediate & 2147483648) >> 31;
  unsigned int offset = immediate & 214783647;

  if (msb)
  {
    registers[regA] = ram[registers[regB] - offset];
  }
  else
  {
    registers[regA] = ram[registers[regB] + offset];
  }
}

// 000110 MOV <to reg> [<from immediate pointer>]
void mov_to_reg_from_iptr(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ram[immediate];
}

// JMP: (values have to be in xoa and xob registers)
// 000111 JMP <to reg>
void jmp_to_reg(int regA, int regB, unsigned int immediate)
{
  programCounter = registers[regA];
  preventPCINCR = true;
}

// 001000 JMP <to immediate>
void jmp_to_immediate(int regA, int regB, unsigned int immediate)
{
  programCounter = immediate;
  preventPCINCR = true;
}
// 001001 JE <to reg>
void je_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] == registers[XOB])
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}
// 001010 JE <to immediate>
void je_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] == registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 001011 JG <to reg>
void jg_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] > registers[XOB])
  {

    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 001100 JG <to immediate>
void jg_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] > registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 001101 JL <to reg>
void jl_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] < registers[XOB])
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 001110 JL <to immediate>
void jl_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] < registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 001111 JZ <to reg> (only uses xoa)
void jz_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] == 0)
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 010000 JZ <to immediate> (only uses xoa)
void jz_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] == 0)
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 010001 JNE <to reg>
void jne_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] != registers[XOB])
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 010010 JNE <to immediate>
void jne_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] != registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 010011 JNG <to reg>
void jng_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] <= registers[XOB])
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 010100 JNG <to immediate>
void jng_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] <= registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 010101 JNL <to reg>
void jnl_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] >= registers[XOB])
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 010110 JNL <to immediate>
void jnl_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] >= registers[XOB])
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// 010111 JNZ <to reg> (only uses xoa)
void jnz_to_reg(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] != 0)
  {
    programCounter = registers[regA];
    preventPCINCR = true;
  }
}

// 011000 JNZ <to immediate> (only uses xoa)
void jnz_to_immediate(int regA, int regB, unsigned int immediate)
{
  if (registers[XOA] != 0)
  {
    programCounter = immediate;
    preventPCINCR = true;
  }
}

// MATH: (values have to be in xoa and xob registers)
// 011001 ADD <reg to save>
void add(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] + registers[XOB];
}

// 011010 SUB <reg to save>
void sub(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] - registers[XOB];
}

// 011011 MUL <reg to save>
void mul(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] * registers[XOB];
}

// 011100 DIV <reg to save>
void div(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] / registers[XOB];
}

// 011101 MOD <reg to save>
void mod(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] % registers[XOB];
}

// *!THOSE TAKE REGISTERS ADDRESSES, NOT THE XOA AND XOB
// 011110 INC <reg to increment>
void inc(int regA, int regB, unsigned int immediate) { registers[regA] += 1; }

// 011111 DEC <reg to decrement>
void dec(int regA, int regB, unsigned int immediate) { registers[regA] -= 1; }

// SHIFTING: (values have to be in xoa and xob registers)
// 100000 SHL <reg to save>
void shl(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] << registers[XOB];
}

// 100001 SHR <reg to save>
void shr(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] >> registers[XOB];
}

// 100010 RL <reg to save>
void rl(int regA, int regB, unsigned int immediate)
{
  registers[regA] = rotl(registers[XOA], registers[XOB]);
}

// 100011 RR <reg to save>
void rr(int regA, int regB, unsigned int immediate)
{
  registers[regA] = rotr(registers[XOA], registers[XOB]);
}

// LOGIC: (values have to be in xoa and xob registers)
// 100100 AND <reg to save>
void bitwise_and(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] & registers[XOB];
}
// 100101 NAND <reg to save>
void bitwise_nand(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ~(registers[XOA] & registers[XOB]);
}

// 100110 OR <reg to save>
void bitwise_or(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] | registers[XOB];
}

// 100111 NOR <reg to save>
void bitwise_nor(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ~(registers[XOA] | registers[XOB]);
}

// 101000 XOR <reg to save>
void bitwise_xor(int regA, int regB, unsigned int immediate)
{
  registers[regA] = registers[XOA] ^ registers[XOB];
}

// 101001 XNOR <reg to save>
void bitwise_xnor(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ~(registers[XOA] ^ registers[XOB]);
}

// 101010 NOT <reg to save>
void bitwise_not(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ~registers[XOA];
}

// STACK:
// 101011 POP <reg ro save>
void pop_to_reg(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ram[registers[XSP]];
  registers[XSP] += 1;
}

// 101100 PUSH <reg to fetch>
void push_from_reg(int regA, int regB, unsigned int immediate)
{
  registers[XSP] -= 1;
  ram[registers[XSP]] = registers[regA];
}
// 101101 PUSH [<reg pointer + offset>]
void push_from_regptr(int regA, int regB, unsigned int immediate)
{
  unsigned int msb = (immediate & 2147483648) >> 31;
  unsigned int offset = immediate & 214783647;

  registers[XSP] -= 1;

  if (msb)
  {
    ram[registers[XSP]] = ram[registers[regA] - offset];
  }
  else
  {
    ram[registers[XSP]] = ram[registers[regA] + offset];
  }
}

// 101110 PUSH <immediate>
void push_from_immediate(int regA, int regB, unsigned int immediate)
{
  registers[XSP] -= 1;
  ram[registers[XSP]] = immediate;
}

// 101111 PEEK <to reg>
void peek_to_reg(int regA, int regB, unsigned int immediate)
{
  registers[regA] = ram[registers[XSP]];
}

// 110000 CALL <from reg>
void call_from_reg(int regA, int regB, unsigned int immediate)
{
  registers[XSP] -= 1;
  ram[registers[XSP]] = programCounter + 1;
  programCounter = registers[regA];
  preventPCINCR = true;
}
// 110001 CALL <from immediate>
void call_from_immediate(int regA, int regB, unsigned int immediate)
{
  registers[XSP] -= 1;
  ram[registers[XSP]] = programCounter + 1;
  programCounter = immediate;
  preventPCINCR = true;
}

// 110010 RET
void ret(int regA, int regB, unsigned int immediate)
{
  programCounter = ram[registers[XSP]];
  registers[XSP] -= 1;
  preventPCINCR = true;
}

// EXTRA:
// 110011 HALT
void halt(int regA, int regB, unsigned int immediate)
{
  std::cin.get();
  return;
}
// IMPORTANT: IO (needs to be adjusted in assembler)
// 110100 IN <from reg ptr> <to reg> (reads from input at given address and
// saves to reg)
void in_from_regptr_to_reg(int regA, int regB, unsigned int immediate)
{
  handleInput(registers[regA], registers[regB]);
}
// 110101 OUT <from reg> <to reg ptr> (reads from reg and forwards to output
void out_from_reg_to_regptr(int regA, int regB, unsigned int immediate)
{
  handleOutput(registers[regB], registers[regA]);
}

// at given address 110110 OUT [<from reg pointer+offset>] <to reg ptr> (reads
// from ram on reg+offset address and forwards to output at given address)
void out_from_regptr_to_regptr(int regA, int regB, unsigned int immediate)
{
  unsigned int msb = (immediate & 2147483648) >> 31;
  unsigned int offset = immediate & 214783647;

  if (msb)
  {
    handleOutput(registers[regB], ram[registers[regA] - offset]);
  }
  else
  {
    handleOutput(registers[regB], ram[registers[regA] + offset]);
  }
}

// 110111 OUT [<from immediate pointer>] [<to reg ptr>] (reads from ram at
void out_from_immediate_to_regptr(int regA, int regB, unsigned int immediate)
{
  handleOutput(registers[regB], ram[immediate]);
}

// immediate address and forwads to given IO address)

std::string getReg(int i)
{
  std::string regs[] = {"xna", "xnb", "xnc", "xnd", "xne", "xnf", "xng", "xnh",
                        "xxa", "xxb", "xxc", "xxd", "xxe", "xxf", "xxg", "xxh",
                        "xaa", "xab", "xac", "xad", "xae", "xaf", "xag", "xah",
                        "xer", "xrr", "xsp", "xbp", "xoa", "xob", "xoc", "xod"};

  return regs[i];
}

std::string format(const std::string &pattern,
                   const std::vector<std::string> &args)
{
  std::regex re(R"(\{(\d+)\})");
  std::string result;
  std::sregex_iterator currentMatch(pattern.begin(), pattern.end(), re);
  std::sregex_iterator lastMatch;

  size_t lastPos = 0;
  while (currentMatch != lastMatch)
  {
    std::smatch match = *currentMatch;
    result.append(pattern, lastPos, match.position() - lastPos);

    size_t index = std::stoul(match[1].str());
    if (index < args.size())
    {
      result.append(args[index]);
    }
    else
    {
      result.append(
          match[0]
              .str()); // Leave placeholder unchanged if index is out of bounds
    }

    lastPos = match.position() + match.length();
    ++currentMatch;
  }
  result.append(pattern, lastPos, std::string::npos);
  return result;
}
bool fetch_instruction(std::ifstream &file, unsigned int programCounter,
                       unsigned short &opcode, unsigned int &data)
{
  const std::streamoff instructionSize = 6;

  if (!file.is_open())
  {
    return false;
  }

  // Check bounds first
  file.seekg(0, std::ios::end);
  std::streamoff fileSize = file.tellg();
  if (programCounter * instructionSize + instructionSize > fileSize)
  {
    return false;
  }

  // Seek and read the bytes
  file.clear(); // Clear EOF/failure bits
  file.seekg(programCounter * instructionSize, std::ios::beg);
  if (!file)
  {
    return false;
  }

  // Read the 6 bytes: 2 bytes for opcode, 4 bytes for data
  char buffer[6];
  file.read(buffer, sizeof(buffer));

  if (file.gcount() != sizeof(buffer))
  {
    return false;
  }

  // Convert the buffer to the appropriate values
  opcode = (static_cast<unsigned char>(buffer[0]) << 8) |
           static_cast<unsigned char>(buffer[1]);
  data = (static_cast<unsigned char>(buffer[2]) << 24) |
         (static_cast<unsigned char>(buffer[3]) << 16) |
         (static_cast<unsigned char>(buffer[4]) << 8) |
         static_cast<unsigned char>(buffer[5]);

  return true;
}
using OpcodeDefs = void (*)(int, int, unsigned int);

std::string registerDebug(std::string name, int reg)
{
  return "[" + name + ": 0x" + toHexString(registers[reg], 8) + "]  ";
}

std::string instructionDecoders[] = {"NOP",
                                     "MOV {0}, {2}",
                                     "MOV {0}, {1}",
                                     "MOV [{0} + ofs], {1}",
                                     "MOV [{2}], {1}",
                                     "MOV {0}, [{1} + ofs]",
                                     "MOV {0}, [{2}]",
                                     "JMP {0}",
                                     "JMP {2}",
                                     "JE {0}",
                                     "JE {2}",
                                     "JG {0}",
                                     "JG {2}",
                                     "JL {0}",
                                     "JL {2}",
                                     "JZ {0}",
                                     "JZ {2}",
                                     "JNE {0}",
                                     "JNE {2}",
                                     "JNG {0}",
                                     "JNG {2}",
                                     "JNL {0}",
                                     "JNL {2}",
                                     "JNZ {0}",
                                     "JNZ {2}",
                                     "ADD {0}",
                                     "SUB {0}",
                                     "MUL {0}",
                                     "DIV {0}",
                                     "MOD {0}",
                                     "INC {0}",
                                     "DEC {0}",
                                     "SHL {0}",
                                     "SHR {0}",
                                     "RL {0}",
                                     "RR {0}",
                                     "AND {0}",
                                     "NAND {0}",
                                     "OR {0}",
                                     "NOR {0}",
                                     "XOR {0}",
                                     "XNOR {0}",
                                     "NOT {0}",
                                     "POP {0}",
                                     "PUSH {0}",
                                     "PUSH [{0} + ofs]",
                                     "PUSH {2}",
                                     "PEEK {0}",
                                     "CALL {0}",
                                     "CALL {2}",
                                     "RET",
                                     "HALT",
                                     "IN {0}, {1}",
                                     "OUT {0} {1}",
                                     "OUT [{0}] {1}",
                                     "OUT [{2}] {1}"};

void printDebug(unsigned short operators, unsigned int immediate,
                double iterations)
{
  toBinaryString(operators, immediate);

  int opcode = (operators & 0b11111100'00000000) >> 10;
  int regA = (operators & 0b00000011'11100000) >> 5;
  int regB = operators & 0b00000000'00011111;

  std::vector<std::string> replacements = {getReg(regA), getReg(regB),
                                           std::to_string(immediate)};

  std::cout << "|--------------------------------------------------------------"
               "-------------"
            << std::endl;
  std::cout << "|-[OPCODE: " << std::to_string(opcode)
            << "]--[regA: " << std::to_string(regA)
            << "]--[regB: " << std::to_string(regB) << "]" << std::endl;
  std::cout << "|-[" << format(instructionDecoders[opcode], replacements) << "]"
            << std::endl;
  std::cout << "|-[CLK: " << iterations << "]---[PC: " << programCounter
            << "]---[" << toBinaryString(operators, immediate) << "]"
            << std::endl;
  std::cout << "|-" << registerDebug("XNA", XNA) << registerDebug("XNB", XNB)
            << registerDebug("XNC", XNC) << registerDebug("XND", XND)
            << std::endl;
  std::cout << "|-" << registerDebug("XNE", XNE) << registerDebug("XNF", XNF)
            << registerDebug("XNG", XNG) << registerDebug("XNH", XNH)
            << std::endl;
  std::cout << "|-" << registerDebug("XXA", XXA) << registerDebug("XXB", XXB)
            << registerDebug("XXC", XXC) << registerDebug("XXD", XXD)
            << std::endl;
  std::cout << "|-" << registerDebug("XXE", XXE) << registerDebug("XXF", XXF)
            << registerDebug("XXG", XXG) << registerDebug("XXH", XXH)
            << std::endl;
  std::cout << "|-" << registerDebug("XAA", XAA) << registerDebug("XAB", XAB)
            << registerDebug("XAC", XAC) << registerDebug("XAD", XAD)
            << std::endl;
  std::cout << "|-" << registerDebug("XAE", XAE) << registerDebug("XAF", XAF)
            << registerDebug("XAG", XAG) << registerDebug("XAH", XAH)
            << std::endl;
  std::cout << "|-" << registerDebug("XER", XER) << registerDebug("XRR", XRR)
            << registerDebug("XSP", XSP) << registerDebug("XBP", XBP)
            << std::endl;
  std::cout << "|-" << registerDebug("XOA", XOA) << registerDebug("XOB", XOB)
            << registerDebug("XOC", XOC) << registerDebug("XOD", XOD)
            << std::endl;
  std::cout << "|--------------------------------------------------------------"
               "-------------"
            << std::endl;
}

int main()
{
  OpcodeDefs opcodes[] = {nop,
                          mov_to_reg_from_immediate,
                          mov_to_reg_from_reg,
                          mov_to_regptr_from_reg,
                          mov_to_iptr_from_reg,
                          mov_to_reg_from_regptr,
                          mov_to_reg_from_iptr,
                          jmp_to_reg,
                          jmp_to_immediate,
                          je_to_reg,
                          je_to_immediate,
                          jg_to_reg,
                          jg_to_immediate,
                          jl_to_reg,
                          jl_to_immediate,
                          jz_to_reg,
                          jz_to_immediate,
                          jne_to_reg,
                          jne_to_immediate,
                          jng_to_reg,
                          jng_to_immediate,
                          jnl_to_reg,
                          jnl_to_immediate,
                          jnz_to_reg,
                          jnz_to_immediate,
                          add,
                          sub,
                          mul,
                          div,
                          mod,
                          inc,
                          dec,
                          shl,
                          shr,
                          rl,
                          rr,
                          bitwise_and,
                          bitwise_nand,
                          bitwise_or,
                          bitwise_nor,
                          bitwise_xor,
                          bitwise_xnor,
                          bitwise_not,
                          pop_to_reg,
                          push_from_reg,
                          push_from_regptr,
                          push_from_immediate,
                          peek_to_reg,
                          call_from_reg,
                          call_from_immediate,
                          ret,
                          halt,
                          in_from_regptr_to_reg,
                          out_from_reg_to_regptr,
                          out_from_regptr_to_regptr,
                          out_from_immediate_to_regptr};
  preventPCINCR = false;
  programCounter = 0;
  for (int i = 0; i < 32; i++)
  {
    registers[i] = 0;
  }

  std::ifstream file("../fib.out", std::ios::binary);
  if (!file)
  {
    std::cerr << "Failed to open file\n";
    return 1;
  }

  unsigned short operators;
  unsigned int immediate;

  std::cout << fileToBinary("../fib.out") << "\n ------------ \n";

  double iteration = 0;

  system("clear");

  while (fetch_instruction(file, programCounter, operators, immediate))
  {

    int opcode = (operators & 0b11111100'00000000) >> 10;
    int regA = (operators & 0b00000011'11100000) >> 5;
    int regB = operators & 0b00000000'00011111;

    opcodes[opcode](regA, regB, immediate);

    std::cout << "\033[H";
    printDebug(operators, immediate, iteration);
    std::cout << std_out << std::endl;
    if (!preventPCINCR)
    {
      programCounter++;
    }
    preventPCINCR = false;
    iteration++;
  }

  file.close();
  return 0;
}
