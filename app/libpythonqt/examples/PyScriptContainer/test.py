import keyword

print(keyword.kwlist)
print(keyword.iskeyword("as"))

def add(a : int, b : int):
    return a + b

def customFuc(msg):
    pass

def customFuc2(msg):
    pass

class start:
    fuc = None
    

    def __init__(self) -> None:
        self.fuc = add

class message:
    fucs = {}

    def __init__(self):
        self.fucs["0x11"] = customFuc
        self.fucs["0x12"] = customFuc2

class on:
    _start = start()
    _message = message()

obj = on()
print(obj._start.fuc(1, 2))
print(obj._message.fucs["0x112"](1, 2))
print(obj._message.fucs[""]())

def ssss():
    pass

bscore.register("message", "messageName", "ssss")
    



