import sys
from PySide6.QtWidgets import QApplication, QMessageBox,QPushButton,QWidget, QVBoxLayout
from PySide6.QtNetwork import QTcpSocket
from PySide6.QtCore import QObject, Signal, Slot
import ctypes

from EcuSimulation import EcuSimulation

def doip_callback(request_data, data_len):
    print("Callback triggered!")
    print("Request data:", ctypes.string_at(request_data, data_len))
    print("Data length:", data_len)

if __name__ == "__main__":
    app = QApplication(sys.argv)


    EcuSimulation.load_dll(r".\libEcuSimulation.dll")
    ret = EcuSimulation.ecu_init()
    print("ecu_init:", ret)

    ret = EcuSimulation.set_tcp_request_callback(doip_callback)
    print("set_request_callback:", ret)

    ret = EcuSimulation.set_tcp_bind("192.168.99.100", 8888)
    print("set_ecu_ip_and_port:", ret)

    main_window = QWidget()
    main_window.setWindowTitle("ECU Simulation Client")
    layout = QVBoxLayout(main_window)
    button=QPushButton("Connect to Host")
    button.clicked.connect(lambda: EcuSimulation.connect_to_host("127.0.0.1", 13400))
    layout.addWidget(button)
    button1=QPushButton("Send Response")
    button1.clicked.connect(lambda: EcuSimulation.send_response("RESPONSE_DATA"))
    layout.addWidget(button1)
    main_window.setLayout(layout)
    main_window.resize(400, 300)
    main_window.show()

    sys.exit(app.exec())