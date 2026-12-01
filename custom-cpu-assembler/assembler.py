#!/usr/bin/python3

import sys

argvs = sys.argv

inputFile = "code.xdcpu"
outputFile = "code.hex"

print(argvs)

if len(argvs) == 2:
    inputFile = argvs[1]
if len(argvs) == 3:
    inputFile = argvs[1]
    outputFile = argvs[2]


file = open(inputFile , "r").readlines()

print(file)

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

def isNumber(param: str):
    if "0x" in param:
        return True
    if "0b" in param:
        return True
    if param.isnumeric():
        return True
    return False

def toNumeric(param: str):
    if "0x" in param:
        return int(param[2:], 16)
    if "0b" in param:
        return int(param[2:], 2)
    if param.isnumeric():
        return int(param)
    return False

def detectType(param: str):
    if param in registers.keys():
        return 'r'
    if param[0] == "[" and param[len(param)-1] == "]":
        inside = param[1:len(param)-1]
        offset = inside.split("-")
        if(len(offset) == 2):
            inside = offset[0].strip()
        
        offset = inside.split("+")
        if(len(offset) == 2):
            inside = offset[0].strip()
       
        if inside in registers.keys():
            return 'rp'
        if isNumber(inside):
            return 'ip'
        else:
            raise ValueError(f'Unknown value "{inside}"')
    if isNumber(param):
        return 'i'
    raise ValueError(f'Unknown value "{param}"')


def stripLabels(file):
    labels = {}
    output = []

    address = 0

    for line in file:
        line = line.rstrip().strip()
        if line[::-1][0] == ":":
            labels[line[:len(line)-1]] = address
            continue

        output.append(line.lower())
        address+=1


    return [output, labels]


def replaceLabels(file, labels, variables):
    output = []

    keywords = labels | variables

    keysCon = keywords.keys()
    keysCon = sorted(keysCon, key=len, reverse=True)

    print(variables)
    for line in file:
        for key in keysCon:
            line = line.replace(key, str(keywords[key]))
        output.append(line)

    return output

def hasOffset(instruction):
    if "-" in instruction:
        return True
    if "+" in instruction:
        return True
    return False

def handleOffset(instr):
    bracketIndex = instr.find("]")

    signIndex = instr.find("+")
    if signIndex != -1:
        value = instr[signIndex+1:bracketIndex]
        return value
    
    signIndex = instr.find("-")
    if signIndex != -1:
        value = instr[signIndex+1:bracketIndex]
        return value

def processParameters(p):
    params = p.split(", ")
    regA = "00000"
    regB = "00000"
    immediate = "00000000000000000000000000000000"

    if len(params) == 1:
        for reg in registers.keys():
            if reg in params[0]:
                regA = format(registers[reg], '05b')
                break

        if hasOffset(params[0]):
            val = handleOffset(params[0])
            if toNumeric(val) < 0:
                immediate = "1" + format(toNumeric(val), '031b')
            else:
                immediate = "0" + format(toNumeric(val), '031b')

        if isNumber(params[0]):
            immediate = format(toNumeric(params[0]), '032b')
            
    if len(params) == 2:
        usedRegA = False
        for reg in registers.keys():
            if reg in params[0]:
                regA = format(registers[reg], '05b')
                usedRegA = True
                break
        for reg in registers.keys():
            if reg in params[1]:
                if (not usedRegA):
                    regA = format(registers[reg], '05b')
                regB = format(registers[reg], '05b')
                break

        if hasOffset(params[0]):
            val = handleOffset(params[0])
            if toNumeric(val) < 0:
                immediate = "1" + format(toNumeric(val), '031b')
            else:
                immediate = "0" + format(toNumeric(val), '031b')

        elif hasOffset(params[1]):
            val = handleOffset(params[1])
            if toNumeric(val) < 0:
                immediate = "1" + format(toNumeric(val), '031b')
            else:
                immediate = "0" + format(toNumeric(val), '031b')
        
        if isNumber(params[0]):
            immediate = format(toNumeric(params[0]), '032b')
        elif isNumber(params[0][1:len(params[0])-1]):
            immediate = format(toNumeric(params[0][1:len(params[0])-1]), '032b')
            print(immediate)

        if isNumber(params[1]):
            immediate = format(toNumeric(params[1]), '032b')
        elif isNumber(params[1][1:len(params[1])-1]):
            immediate = format(toNumeric(params[1][1:len(params[1])-1]), '032b')

    return regA + regB + immediate

def firstRead(f):
    sections = {}
    currSection = ""
    for line in f:
        line = line.rstrip().strip().split(";", 1)[0]
        if len(line) == 0:
            continue
        if line[0] == '#':
            currSection = line[1:].lower()
            sections[currSection] = []
        else:
            sections[currSection].append(line.lower())

    return [sections["data"], sections["code"]]



def initVariables(data):
    address = 0
    variables = {}
    insertCode = []

    insertCode.append("init:")
    insertCode.append("nop")
    insertCode.append("mov xsp, 0xffff")
    insertCode.append("mov xbp, 0xffff")

    for line in data:
        line = line.split(" ", 2)

        if len(line) != 3:
            raise SyntaxError("Variable definition follows this sytnax: <variable_name> <type (db/dw)> <value>")
        
        variables[line[0]] = address
        
        if line[1] == "db":
            val = line[2]
            if val == '$':
                insertCode.append(f"mov xah, {address}")
                insertCode.append(f"mov [{address}], xah")
                address += 1
            elif val[0] == "'" and val[2] == "'":
                insertCode.append(f"mov xah, {ord(val[1])}")
                insertCode.append(f"mov [{address}], xah")
                address += 1
            else:
                insertCode.append(f"mov xah, {val}")
                insertCode.append(f"mov [{address}], xah")
                address += 1
        if line[1] == "dw":
            val = line[2]
            if val[0] == '"' and val[::-1][0] == '"':
                for char in val[1:len(val)-1]:
                    insertCode.append(f"mov xah, {ord(char)}")
                    insertCode.append(f"mov [{address}], xah")
                    address += 1

    insertCode.append(f"mov xah, 0")
    print(insertCode)
    return [insertCode, variables]

data, code = firstRead(file)
icode, variables = initVariables(data)
connectedCode = icode + code
program, labels = stripLabels(connectedCode)
#print(variables)

program = replaceLabels(program, labels, variables)

#print(*program, sep="\n")

hexcode = ""

for index, instr in enumerate(program):
    separation = instr.split(" ",1)
    parameters = separation[1].split(", ") if len(separation) > 1 else []

    if separation[0] == "mov":
        if len(parameters) != 2:
            raise SyntaxError("MOV operation takes two parameters!")
        separation[0] = (f'{separation[0]}{detectType(parameters[0])}{detectType(parameters[1])}')
    
    if separation[0] == "call":
        if len(parameters) != 1:
            raise SyntaxError("CALL operation takes one parameter!")
        separation[0] = (f'{separation[0]}{detectType(parameters[0])}')

    if separation[0] == "push":
        if len(parameters) != 1:
            raise SyntaxError("PUSH operation takes one parameter!")
        separation[0] = (f'{separation[0]}{detectType(parameters[0])}')

    if separation[0] == "out":
        if len(parameters) != 2:
            raise SyntaxError("OUT requires two parameters!")
        separation[0] = (f'{separation[0]}{detectType(parameters[0])}{detectType(parameters[1])}')

    if separation[0][0] == "j":
        if len(parameters) != 1:
            raise SyntaxError("JUMP operations take one parameter!")
        separation[0] = (f'{separation[0]}{detectType(parameters[0])}')


    print(f'{separation[0]} {parameters}')
    bytecode = f'{int(opcodes[separation[0]]):06b}{processParameters(separation[1] if len(separation) > 1 else "")}'
    print(f'{index+1} {bytecode}')
    hexcode += f'{int(bytecode,2):012x}'
    print(f'{int(bytecode,2):012x}')
    print("-----")

print(hexcode)

outputfile = open(outputFile, "wb")
outputfile.write(bytes.fromhex(hexcode.rstrip()))
