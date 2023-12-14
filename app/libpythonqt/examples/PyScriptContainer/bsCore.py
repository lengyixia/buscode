import sys

print("kkkk")
# import datetime
from PythonQt import QtCore
from PythonQt import bscore
from PythonQt.bscore import BsMessage

def hlist_to_str(l):
    return " ".join("0x{:02x}".format(num & 2**8-1) for num in l)

def time_str():
    return 0
#     return datetime.datetime.now().strftime("[%Y-%m-%d:%H:%M:%S.%f")[:-3]+'] '
    #dt1=datetime.datetime.strptime(datetime.datetime.now(), '%Y-%m-%dT%H:%M:%S.%fZ')+datetime.timedelta(days=1)
    #return dt1.strftime('%Y-%m-%d %H:%M:%S.%f')[:-3]+'Z'
    
def msg_data(msg):
    b = msg.data()
    l = []
    for i in range (0, b.size()):
        l.append(b.at(i) & 2**8-1)
    return l
    
def bs_tx(l):
    s = ''.join([chr(x) for x in l])
    bscore.rawSend(s)

#def on_frameRx(msg):
#    bscore.log("rx a message")
#    b = msg.data()
#    l = []
#    sz = b.size()
#    print(sz)
#    for i in range (0, sz):
#       l.append(b.at(i))
#    print (" ".join("0x{:02x}".format(num & 2**8-1) for num in l))
#bscore.connect('frameReceived(QVariant)', on_frameRx)    
        
#s = "This is a string"
#l = ['\x01', '\x00', '\x02']
#s = "".join(l)
#r = bscore.byteArrayPy2Cpp(s);
##print(r)

#r = bscore.byteArrayCpp2Py()
#print (dir(r))
#sz = r.size()
#print ("sz = %d" % sz);
#l = []
#for i in range (0, sz):
#   l.append(r.at(i))
#print (l)

#l = bscore.listCpp2Py()
#print(l)

#l = bscore.customTypeVariantListCpp2Py()
#print(l)
#dir(l)
#for v in l:
#   d = v.data()
#   print(d.at(0))

def on_messageReceived(msg):
    bscore.log("rx a message")
    l = msg_data(msg)
    print(time_str() + "rx:" + hlist_to_str(l))

    rx_tx_dict = {
        (0x50, 0x00, 0x5d, 0x11, 0x22):[0x50, 0x00, 0x7d, 0x11, 0x22],
        (0x50, 0x00, 0x5d, 0x33, 0x44):[0x50, 0x00, 0x7d, 0x33, 0x44],
        # periodic message
        (0xa0, 0x81, 0x80, 0x00, 0x70):[0xa0, 0x81, 0x80, 0x00, 0x01, 0x03, 0xe8, 0x05, 0xe0, 0x11, 0x22, 0x00, 0x00, 0x00, 0x00],
    }
    
#    txBytes = rx_tx_dict.get(tuple(l))
#    if txBytes:
#        print("tx:" + hlist_to_str(txBytes))
    for (key, value) in rx_tx_dict.items():
#        print("key.len = %d, l.len = %d"%(len(key), len(l)))
#        print(key, tuple(l[0:len(key)]))
        if len(key) <= len(l) and key == tuple(l[0:len(key)]):
            bs_tx(value)
            print(time_str() + "tx:" + hlist_to_str(value))

def on_start():
    bscore.log("script start")

def on_key(key):
    bscore.log("key event")
    if key == 0x30:
        bscore.log("press 0")

