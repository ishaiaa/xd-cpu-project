opcodes = {
    "nop": 0,
    "movri": 1,
    "movrr": 2,
    "movrpr": 3,
    "movipr": 4,
    "movrrp": 5,
    "movrip": 6,
    "jmpr": 7,
    "jmpi": 8,
    "jer": 9,
    "jei": 10,
    "jgr": 11,
    "jgi": 12,
    "jlr": 13,
    "jli": 14,
    "jzr": 15,
    "jzi": 16,
    "jner": 17, 
    "jnei": 18,
    "jngr": 19,
    "jngi": 20,
    "jnlr": 21,
    "jnli": 22,
    "jnzr": 23,
    "jnzi": 24,
    "add": 25,
    "sub": 26, 
    "mul": 27, 
    "div": 28, 
    "mod": 29,
    "inc": 30, 
    "dec": 31,
    "shl": 32, 
    "shr": 33, 
    "rl": 34,
    "rr": 35, 
    "and": 36, 
    "nand": 37,
    "or": 38,
    "nor": 39,
    "xor": 40,
    "xnor": 41,
    "not": 42, 
    "pop": 43,
    "pushr": 44,
    "pushrp": 45,
    "pushi": 46,
    "peek": 47,
    "callr": 48,
    "calli": 49,
    "ret": 50,
    "halt": 51,
    "in": 52, 
    "outrr": 53,
    "outrpr": 54,
    "outipr": 55, 
}

registers = {
    "xna": 0,
    "xnb": 1,
    "xnc": 2,
    "xnd": 3,
    "xne": 4,
    "xnf": 5,
    "xng": 6,
    "xnh": 7,
    "xxa": 8,
    "xxb": 9,
    "xxc": 10,
    "xxd": 11,
    "xxe": 12,
    "xxf": 13,
    "xxg": 14,
    "xxh": 15,
    "xaa": 16,
    "xab": 17,
    "xac": 18,
    "xad": 19,
    "xae": 20,
    "xaf": 21,
    "xag": 22,
    "xah": 23,
    "xer": 24,
    "xrr": 25,
    "xsp": 26,
    "xbp": 27,
    "xoa": 28,
    "xob": 29,
    "xoc": 30,
    "xod": 31
}

reg_invert = {}
opc_invert = {}

for key in registers.keys():
    reg_invert[registers[key]] = key

for key in opcodes.keys():
    opc_invert[opcodes[key]] = key

file = open("out.hex", "r").readlines()

for line in file:
    line = line.strip().rstrip()
    binString = f'{int(line,16):032b}'
    opcode = binString[0:6]
    regA = binString[6:11]
    regB = binString[11:16]
    imd = binString[16:32]

    # print(binString)
    # print(f'{opcode} {regA} {regB} {imd}')
    print(f'{opc_invert[int(opcode, 2)]} {reg_invert[int(regA, 2)]} {reg_invert[int(regB, 2)]} {imd}')
