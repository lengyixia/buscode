import sys
import os
from pathlib import Path
current_dir = os.path.dirname(os.path.abspath(__file__))
current_dir_path = Path(current_dir)
module_dir = current_dir_path.parent.parent.parent
print(str(module_dir))
sys.path.append(str(module_dir))
sys.path.append(str(module_dir) + '/SDK')

from SDK.PythonLib.Debus_A2B import *

Debus_Global.LibInitAndStartDebusManager()

chn_list = []
ret = Debus_A2B.get_a2b_chns(chn_list)
print('get_a2b_chns', ret)